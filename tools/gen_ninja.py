r"""Writes the Ninja build file of targets.py, and runs it (the back end of build.cmd).

    python -I tools\gen_ninja.py [NAME=VALUE ...]
        writes <OUT>\build.ninja and <OUT>\compile_commands.json for that configuration:
        build\build.ninja, with FAST=1 build\fast\build.ninja (OPTIONS of targets.py)
    python -I tools\gen_ninja.py --build [NAME=VALUE ...] [target ...]
        what build.cmd runs: "clean" deletes the configuration's output folder; the build file
        is written when it is missing or was written with other options; then
        toolchain\ninja\ninja.exe -f <OUT>\build.ninja <targets> (default: all)

targets.py describes the build (see its header); this script only turns it into Ninja edges:
- one cl per object with /showIncludes and "deps = msvc": Ninja learns every header an object
  includes and rebuilds it when one changes. The source path stays relative to the repository
  root (cl puts it into __FILE__, the assert texts);
- the command line belongs to every edge, so a changed flag or define rebuilds what it changes;
- a lib / link with a long command line gets a response file; the manifest step (mt) runs in
  the link edge, after the link;
- every alias of targets.py becomes a phony edge, "all" the default; the build file writes
  itself again (with the same options) when targets.py or this script changes.
Ninja creates the folder of every output, so no folder appears in targets.py.
"""
import importlib.util
import json
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TARGETS = 'targets.py'
NINJA = os.path.join('toolchain', 'ninja', 'ninja.exe')
RSP_OVER = 7000   # command lines longer than this get a response file (cmd.exe takes 8191)


def fail(msg):
    sys.exit('gen_ninja: ' + msg)


def load_targets():
    spec = importlib.util.spec_from_file_location('targets', os.path.join(ROOT, TARGETS))
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


class Options:
    """The options of targets.py: attribute per name, None when not set."""
    def __init__(self, names, values):
        self.__dict__.update({n: values.get(n) for n in names})


def resolve_options(mod, macros):
    """Command line NAME=VALUE first, then the environment (toolchain\\local.cmd), then the
    defaults of targets.py. Returns (Options, the values that differ from the defaults)."""
    given = {}
    for name, value in macros:
        if name.upper() not in mod.OPTIONS:
            fail('unknown option %s (targets.py OPTIONS: %s)' % (name, ', '.join(mod.OPTIONS)))
        given[name.upper()] = value
    values = {}
    for name, default in mod.OPTIONS.items():
        if name in given:
            values[name] = given[name]
        elif name in os.environ:
            values[name] = os.environ[name]
        else:
            values[name] = default
    return Options(mod.OPTIONS, values), {n: v for n, v in values.items()
                                          if v != mod.OPTIONS[n]}


class Builder:
    """What targets.py calls: compilers, libraries, links, commands and aliases."""

    def __init__(self):
        self.safety = None
        self.out = None
        self.edges = {}      # output (lower case) -> edge dict
        self.order = []      # outputs in the order they were added
        self.aliases = {}    # name -> [targets]
        self.compiles = []   # (source, object, command without /showIncludes)

    def _add(self, output, edge):
        key = output.lower()
        old = self.edges.get(key)
        if old is not None:
            if old != edge:
                fail('%s is built two different ways:\n  %s\n  %s' % (output, old, edge))
            return False
        self.edges[key] = edge
        self.order.append(output)
        return True

    def compiler(self, flags, obj, folders=None):
        flags = list(flags)
        if self.safety:
            # Also covers the C-only dxguid edge. Keep the production CRT and STL ABI.
            flags = [f for f in flags if f not in ('/O2', '/W3', '/GS')]
            flags += ['/Od', '/RTC1', '/GS', '/W4', '/DSRO_MEMORY_CHECKS=1',
                      '/D_CRT_SECURE_CPP_OVERLOAD_STANDARD_NAMES=1']
            if self.safety == 'strict':
                flags += ['/we4172', '/we4700', '/we4715', '/we4789']

        def compile_(sources):
            objs = []
            for src in sources:
                folder, name = os.path.split(src)
                if folders is None:
                    odir = obj + '\\' + folder
                elif folder in folders:
                    odir = obj + ('\\' + folders[folder] if folders[folder] else '')
                else:
                    fail('%s: no object folder for the source folder %s' % (src, folder))
                if not os.path.isfile(os.path.join(ROOT, src)):
                    fail('%s does not exist' % src)
                out = odir + '\\' + os.path.splitext(name)[0] + '.obj'
                cmd = ' '.join(['cl'] + flags + ['/Fo%s\\' % odir, '/Fd%s\\' % odir])
                if self._add(out, {'kind': 'cc', 'out': out, 'ins': [src],
                                   'cmd': cmd + ' /showIncludes ' + src}):
                    self.compiles.append((src, out, cmd + ' ' + src))
                objs.append(out)
            return objs
        return compile_

    def _tool(self, output, tool, args, ins, post=(), fail_msg=None, desc=None):
        seen = set()
        for i in ins:
            if i.lower() in seen:
                fail('%s: %s is listed twice (a source in two lists, or twice in one)'
                     % (output, i))
            seen.add(i.lower())
        line = ' '.join(args)
        rsp = None
        if len(line) > RSP_OVER:
            rsp, line = line, '@%s.rsp' % output
        parts = ([('echo %s && exit 1' % fail_msg)] if fail_msg else []) + \
                ['%s %s' % (tool, line)] + list(post)
        cmd = ' && '.join(parts)
        if len(parts) > 1:
            cmd = 'cmd /c ' + cmd
        self._add(output, {'kind': 'run', 'out': output, 'ins': ins, 'cmd': cmd, 'rsp': rsp,
                           'desc': desc or tool.upper()})

    def lib(self, path, objs):
        self._tool(path, 'lib', ['/nologo', '/out:' + path] + objs, objs)

    def link(self, path, flags, inputs, manifest=None, deps=(), fail=None):
        post = ['mt /nologo /manifest %s.manifest /outputresource:%s;%d' % (path, path, manifest)
                ] if manifest else []
        ins = [i for i in inputs if i.lower() in self.edges] + list(deps)
        self._tool(path, 'link', list(flags) + ['/out:' + path] + list(inputs), ins, post,
                   fail_msg=fail)

    def command(self, output, inputs, cmd, desc):
        self._add(output, {'kind': 'run', 'out': output, 'ins': list(inputs), 'cmd': cmd,
                           'rsp': None, 'desc': desc})

    def alias(self, name, targets):
        self.aliases[name] = [targets] if isinstance(targets, str) else list(targets)


def describe(macros):
    mod = load_targets()
    opts, changed = resolve_options(mod, macros)
    b = Builder()
    b.safety = opts.SAFETY
    mod.describe(b, opts)
    if not b.out:
        fail('targets.py sets no b.out')
    for name, targets in b.aliases.items():
        for t in targets:
            if t not in b.aliases and t.lower() not in b.edges:
                fail('alias %s: %s is neither a target nor an alias' % (name, t))
    return b, changed


def ninja_path(s):
    return s.replace('$', '$$').replace(' ', '$ ').replace(':', '$:')


def ninja_value(s):
    return s.replace('$', '$$')


def config_key(changed):
    return json.loads(json.dumps(changed, sort_keys=True))


def generate(macros):
    b, changed = describe(macros)
    manifest = os.path.join(b.out, 'build.ninja')
    regen = ' '.join(subprocess.list2cmdline(['%s=%s' % (n, v)]) for n, v in macros)
    nj = ['# Written by tools\\gen_ninja.py from targets.py. Do not edit.',
          '# key: ' + json.dumps(config_key(changed), sort_keys=True),
          'ninja_required_version = 1.10',
          'msvc_deps_prefix = Note: including file:',
          'builddir = %s' % ninja_path(b.out),
          '',
          'rule cc', '  command = $cmd', '  deps = msvc', '  description = CC $in',
          'rule run', '  command = $cmd', '  description = $desc $out',
          'rule run_rsp', '  command = $cmd', '  rspfile = $out.rsp', '  rspfile_content = $rsp',
          '  description = $desc $out',
          'rule regen', '  command = python -I tools\\gen_ninja.py %s' % ninja_value(regen),
          '  generator = 1', '  description = REGEN $out',
          '',
          'build %s: regen %s tools\\gen_ninja.py' % (ninja_path(manifest), TARGETS),
          '']
    for out in b.order:
        e = b.edges[out.lower()]
        ins = ' '.join(ninja_path(b.edges[i.lower()]['out'] if i.lower() in b.edges else i)
                       for i in e['ins'])
        if e['kind'] == 'cc':
            nj += ['build %s: cc %s' % (ninja_path(out), ins), '  cmd = ' + ninja_value(e['cmd'])]
            continue
        rule = 'run_rsp' if e['rsp'] is not None else 'run'
        nj += ['build %s: %s %s' % (ninja_path(out), rule, ins),
               '  cmd = ' + ninja_value(e['cmd']), '  desc = ' + e['desc']]
        if e['rsp'] is not None:
            nj.append('  rsp = ' + ninja_value(e['rsp']))
    nj.append('')
    for name, targets in b.aliases.items():
        nj.append('build %s: phony %s' % (ninja_path(name), ' '.join(
            ninja_path(t if t in b.aliases else b.edges[t.lower()]['out']) for t in targets)))
    if 'all' in b.aliases:
        nj.append('default all')

    os.makedirs(os.path.join(ROOT, b.out), exist_ok=True)
    tmp = os.path.join(ROOT, manifest + '.tmp')
    with open(tmp, 'w', encoding='latin-1', newline='\n') as f:
        f.write('\n'.join(nj) + '\n')
    os.replace(tmp, os.path.join(ROOT, manifest))
    db = [{'directory': ROOT, 'file': src, 'output': obj, 'command': cmd}
          for src, obj, cmd in b.compiles]
    with open(os.path.join(ROOT, b.out, 'compile_commands.json'), 'w', encoding='latin-1') as f:
        json.dump(db, f, indent=1)
    n_cc = sum(1 for e in b.edges.values() if e['kind'] == 'cc')
    print('gen_ninja: wrote %s (%d compile edges, %d other edges, %d aliases)'
          % (manifest, n_cc, len(b.edges) - n_cc, len(b.aliases)))
    return b


def stored_key(path):
    try:
        with open(path, encoding='latin-1') as f:
            for line in f:
                if line.startswith('# key: '):
                    return json.loads(line[7:])
                if not line.startswith('#'):
                    break
    except OSError:
        pass
    return None


def split_args(args):
    macros, targets = [], []
    for a in args:
        m = re.match(r'^(\w+)=(.*)$', a, re.S)
        if m:
            macros.append((m.group(1), m.group(2)))
        else:
            targets.append(a)
    return macros, targets


SERVER_BINS = (
    'GatewayServer.exe', 'GatewayServer.pdb',
    'DownloadServer.exe', 'DownloadServer.pdb',
    'MachineManager.exe', 'MachineManager.pdb',
    'FarmManager.exe', 'FarmManager.pdb',
    'AgentServer.exe', 'AgentServer.pdb',
    'GlobalManager.exe', 'GlobalManager.pdb',
    'SR_ShardManager.exe', 'SR_ShardManager.pdb',
    'SR_GameServer.exe', 'SR_GameServer.pdb',
)
CERT_CPP_BINS = ('CertificationServer.exe', 'ServerFrameworkRes.dll')
CLIENT_BINS = (
    'sro_client.exe', 'sro_client.pdb',
    'Silkroad.exe', 'Silkroad.pdb',
    'GFXFileManager.dll', 'GFXFileManager.pdb',
)
SMC_BINS = (
    'smc.exe', 'smc.pdb',
    'CommonGuiControl.dll', 'CommonGuiControl.pdb',
)


def _copy_if_newer(src, dst):
    if not os.path.isfile(src):
        return
    if os.path.isfile(dst):
        s_st, d_st = os.stat(src), os.stat(dst)
        if s_st.st_size == d_st.st_size and int(s_st.st_mtime) == int(d_st.st_mtime):
            return
    shutil.copy2(src, dst)


def sync_binout(out_dir, cert_only=False):
    src_bin = os.path.join(ROOT, out_dir, 'bin')
    if not os.path.isdir(src_bin):
        return
    if all(os.path.isfile(os.path.join(src_bin, name)) for name in CERT_CPP_BINS):
        dst_cert = os.path.join(ROOT, 'BinOut', 'Cert_Bin')
        os.makedirs(dst_cert, exist_ok=True)
        for name in CERT_CPP_BINS + ('CertificationServer.pdb',):
            _copy_if_newer(os.path.join(src_bin, name), os.path.join(dst_cert, name))
    if cert_only:
        return
    for folder, names in (('Server_Bin', SERVER_BINS), ('Client_Bin', CLIENT_BINS), ('SMC_Bin', SMC_BINS)):
        dst_dir = os.path.join(ROOT, 'BinOut', folder)
        os.makedirs(dst_dir, exist_ok=True)
        for name in names:
            _copy_if_newer(os.path.join(src_bin, name), os.path.join(dst_dir, name))
    src_plugins = os.path.join(src_bin, 'SMPlugins')
    if os.path.isdir(src_plugins):
        dst_plugins = os.path.join(ROOT, 'BinOut', 'SMC_Bin', 'SMPlugins')
        os.makedirs(dst_plugins, exist_ok=True)
        for name in os.listdir(src_plugins):
            if name.lower().endswith(('.dll', '.pdb')):
                _copy_if_newer(os.path.join(src_plugins, name), os.path.join(dst_plugins, name))


def build(args):
    macros, targets = split_args(args)
    b, changed = describe(macros)
    if 'clean' in [t.lower() for t in targets]:
        path = os.path.join(ROOT, b.out)
        if os.path.isdir(path):
            print('build.cmd: deleting %s' % b.out)
            shutil.rmtree(path)
        targets = [t for t in targets if t.lower() != 'clean']
        if not targets:
            return 0
    if not os.path.isfile(os.path.join(ROOT, NINJA)):
        print('build.cmd: Ninja is missing (toolchain\\ninja\\ninja.exe). Run\n'
              '    powershell -ExecutionPolicy Bypass -File tools\\setup.ps1\n'
              'or only\n'
              '    powershell -ExecutionPolicy Bypass -File toolchain\\fetch_ninja.ps1')
        return 1
    manifest = os.path.join(b.out, 'build.ninja')
    if stored_key(os.path.join(ROOT, manifest)) != config_key(changed):
        generate(macros)
    rc = subprocess.call([os.path.join(ROOT, NINJA), '-f', manifest] + (targets or ['all']),
                         cwd=ROOT)
    if rc == 0 and not b.safety:
        sync_binout(b.out, cert_only=targets == ['cert'])
    return rc


def main():
    args = sys.argv[1:]
    if args[:1] == ['--build']:
        sys.exit(build(args[1:]))
    macros, targets = split_args(args)
    if targets:
        fail('unexpected arguments %s (NAME=VALUE options only; --build to build)' % targets)
    generate(macros)


if __name__ == '__main__':
    main()

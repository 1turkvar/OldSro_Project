"""Isolated VC8 owner tests and C++03 quality checks. Run via check_memory_safety.cmd."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import gen_ninja

REPORT = ROOT / "build" / "safety-reports"
FIXTURE = "tools/tests/safe_memory.cpp"
PROJECT = {"common", "jmx_commonservers", "jmx_library", "jmx_serverframework", "silkroadonline"}
ERRORS = ["/we4172", "/we4700", "/we4715", "/we4789"]


def require(condition, message):
    if not condition:
        raise RuntimeError(message)


def profile(mode):
    b, _ = gen_ninja.describe([("SAFETY", mode)])
    expected = "safety-strict" if mode == "strict" else "safety"
    require(Path(b.out) == Path("build") / expected, "profile directory mismatch")
    flags = {"/Od", "/RTC1", "/GS", "/W4", "/DSRO_MEMORY_CHECKS=1",
             "/D_CRT_SECURE_CPP_OVERLOAD_STANDARD_NAMES=1"}
    if mode == "strict":
        flags.update(ERRORS)
    for source, dest, command in b.compiles:
        options = set(command.split())
        require(flags <= options and not options.intersection({"/O2", "/GL", "/W3"}),
                "inconsistent options for " + source)
        require(Path(b.out) in Path(dest).parents, "unexpected output " + dest)
    require(len(b.compiles) > 0, "no compile commands")
    for edge in b.edges.values():
        require(Path(b.out) in Path(edge["out"]).parents, "foreign edge " + edge["out"])
    return b


def invoke(cmd, cwd, timeout):
    return subprocess.run(cmd, cwd=cwd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                          errors="replace", timeout=timeout)


def owner_tests(strict, report):
    # Use the same options as a production translation unit, without its module macros.
    base = strict.compiles[0][2].split()
    flags = [arg for arg in base if arg.startswith(("/we", "/D")) or
             arg in ("/Od", "/RTC1", "/MT", "/GS", "/W4", "/EHa", "/bigobj")]
    with tempfile.TemporaryDirectory(dir=REPORT) as tmp:
        cmd = ["cl", "/nologo", "/I" + str(ROOT)] + flags
        build = invoke(cmd + [str(ROOT / FIXTURE), "/Feowner.exe"], tmp, 90)
        require(build.returncode == 0, build.stdout)
        run = invoke([str(Path(tmp) / "owner.exe")], tmp, 15)
        require(run.returncode == 0, "owner test exit %d %s" % (run.returncode, run.stdout))
        report["owner_runtime"] = "passed"
        # Negative compilation checks only. Never run a program with invalid ownership.
        for name in ("ScopedPtr", "ScopedArray"):
            for op, expr in (("copy", "Holder b(a);"), ("assign", "Holder b; b = a;")):
                unit = Path(tmp) / "copy.cpp"
                unit.write_text('#include "Common/SafeMemory.h"\n'
                                'typedef %s<int> Holder;\nvoid check() { Holder a; %s }\n'
                                % (name, expr), encoding="ascii")
                neg = invoke(cmd + ["/c", str(unit)], tmp, 30)
                require(neg.returncode != 0 and "C2248" in neg.stdout, neg.stdout)
                report[name + "_" + op] = "rejected (C2248)"


def selected_units(b, selected, all_units):
    if not selected and not all_units:
        return [(FIXTURE, "fixture", "cl /I. /DNDEBUG /DSRO_MEMORY_CHECKS=1")]
    requested = {Path(s).as_posix().lower() for s in selected}
    found, units = set(), []
    for source, obj, command in b.compiles:
        p = Path(source)
        key = p.as_posix().lower()
        if not all_units and key not in requested:
            continue
        if p.parts[0].lower() not in PROJECT or p.suffix.lower() != ".cpp":
            continue
        if "thirdparty" in key.split("/") or not (ROOT / p).resolve().is_relative_to(ROOT):
            continue
        found.add(key)
        units.append((source, obj, command))
    require(not requested - found, "unavailable project units: " + str(sorted(requested - found)))
    require(units, "no selected C++ sources")
    return units


def arguments(command):
    # The generator emits unquoted /I and /D tokens, escaping literal quotes for cl.
    args = ["-target", "i686-pc-windows-msvc", "-std=c++98", "-fms-extensions",
            "-fms-compatibility", "-fms-compatibility-version=14.00", "-fexceptions",
            "-fcxx-exceptions", "-D_MT"]
    # VC8 PlatformSDK winnt.h declares LONG*, Clang's builtins require volatile LONG*.
    # Keep the SDK prototypes under analysis-only names, without patching the SDK.
    args += ["-D_interlockedbittestandset=vc8_interlockedbittestandset",
             "-D_interlockedbittestandreset=vc8_interlockedbittestandreset"]
    for arg in command.split():
        if arg.startswith(("/I", "/D", "/U")):
            args.append("-" + arg[1:].replace('\\"', '"'))
    for path in os.environ["INCLUDE"].split(os.pathsep):
        if path:
            args.extend(["-isystem", path])
    return args


def quality(opts, graph, report):
    units = selected_units(graph, opts.source, opts.all)
    report["planned"] = len(units)
    local = ROOT / "build/quality-tools/clang_tidy/data/bin/clang-tidy.exe"
    tidy = opts.tidy or shutil.which("clang-tidy") or str(local)
    cpp = opts.cppcheck or shutil.which("cppcheck")
    report["cppcheck"] = "not installed (optional)" if not cpp else cpp
    require(cpp or not opts.require_cppcheck, "required Cppcheck missing")
    for name, exe in (("clang-tidy", tidy), ("cppcheck", cpp)):
        if not exe:
            continue
        version = invoke([exe, "--version"], ROOT, 15)
        require(version.returncode == 0, version.stdout)
        report[name] = version.stdout.strip()
    config = "--config-file=" + str(ROOT / ".clang-tidy")
    verified = invoke([tidy, config, "--verify-config"], ROOT, 20)
    require(verified.returncode == 0, verified.stdout)
    logs = Path(tempfile.mkdtemp(dir=REPORT, prefix="run-"))
    # Positive control for the lint gate. Two includes are legal C++ and cause no UB.
    with tempfile.TemporaryDirectory(dir=logs) as tmp:
        control = Path(tmp) / "duplicate.cpp"
        control.write_text('#include "Common/SafeMemory.h"\n' * 2, encoding="ascii")
        probe = invoke([tidy, config, str(control), "--"] + arguments("cl /I."), ROOT, opts.timeout)
        require(probe.returncode and "readability-duplicate-include" in probe.stdout
                and "clang-diagnostic-error" not in probe.stdout, "lint control failed: " + probe.stdout)
        report["lint_control"] = "duplicate include rejected"
    for i, (source, obj, command) in enumerate(units):
        args = arguments(command)
        jobs = [("clang-tidy", [tidy, config, source, "--"] + args)]
        if cpp:
            # Check preprocessor configuration only, using Cppcheck's own option syntax.
            cppargs = [s for s in args if s.startswith(("-D", "-U", "-I"))
                       and not s.startswith("-D_interlockedbittest")]
            cppargs += ["-I" + p for p in os.environ["INCLUDE"].split(os.pathsep) if p]
            jobs.append(("cppcheck", [cpp, "--check-config", "--std=c++03", "--platform=win32A",
                                       "--template={file}:{line}:{severity}:{id}:{message}",
                                       "--error-exitcode=2"] + cppargs + [source]))
        for name, cmd in jobs:
            entry = {"file": source, "object": obj, "tool": name}
            report["results"].append(entry)
            try:
                result = invoke(cmd, ROOT, opts.timeout)
                log = logs / ("%s-%04d.log" % (name, i))
                log.write_text(result.stdout, encoding="utf8")
                entry.update(code=result.returncode, log=str(log.relative_to(REPORT)))
                if result.returncode or "error:" in result.stdout or "no checks enabled" in result.stdout.lower():
                    entry["status"] = "failed"
                elif name == "cppcheck" and "missingInclude" in result.stdout:
                    entry["status"] = "incomplete"
                else:
                    entry["status"] = "passed"
            except subprocess.TimeoutExpired:
                entry["status"] = "timeout"
    require(all(item["status"] == "passed" for item in report["results"]),
            "quality check incomplete, see individual logs")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--source", action="append", default=[], help="project .cpp path, repeatable")
    group.add_argument("--all", action="store_true", help="all project C++ command variants")
    group.add_argument("--vc8-only", action="store_true", help="explicitly skip external tools")
    parser.add_argument("--tidy")
    parser.add_argument("--cppcheck")
    parser.add_argument("--require-cppcheck", action="store_true")
    parser.add_argument("--build", action="append", default=[], metavar="TARGET",
                        help="build a SAFETY target before checking (repeatable)")
    parser.add_argument("--strict", action="store_true", help="use strict mode for --build")
    parser.add_argument("--timeout", type=int, default=90)
    opts = parser.parse_args()
    if opts.timeout < 1 or (opts.strict and not opts.build) or (
            opts.vc8_only and (opts.tidy or opts.cppcheck or opts.require_cppcheck)):
        parser.error("invalid timeout or conflicting tool selection")
    os.chdir(ROOT)
    REPORT.mkdir(parents=True, exist_ok=True)
    report = {"status": "failed", "results": []}
    try:
        require(os.environ.get("VC8") and os.environ.get("INCLUDE"), "run tools/check_memory_safety.cmd")
        normal, strict = profile("1"), profile("strict")
        report["graph_sizes"] = [len(normal.compiles), len(strict.compiles)]
        graph = strict if opts.strict else normal
        if opts.build:
            require(all(t in graph.aliases for t in opts.build), "unknown target alias")
            report["build"] = {"profile": graph.safety, "targets": opts.build}
            code = gen_ninja.build(["SAFETY=" + graph.safety] + opts.build)
            report["build"]["code"] = code
            require(code == 0, "profile build failed")
        owner_tests(strict, report)
        if not opts.vc8_only:
            quality(opts, graph, report)
        report["status"] = "vc8-only" if opts.vc8_only else "passed"
        return 0
    except (OSError, RuntimeError, subprocess.TimeoutExpired) as exc:
        report["error"] = str(exc)
        print(str(exc), file=sys.stderr)
        return 1
    finally:
        path = REPORT / ("vc8.json" if opts.vc8_only else
                         "quality.json" if opts.source or opts.all else "fixture.json")
        path.write_text(json.dumps(report, indent=2), encoding="utf8")
        print("%s: %s" % (path, report["status"]))


if __name__ == "__main__":
    sys.exit(main())

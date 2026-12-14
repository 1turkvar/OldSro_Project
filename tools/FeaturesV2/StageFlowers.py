"""Generate additive flower SQL and verify a staged Media.pk2. Run from repo root."""
from pathlib import Path
import re, shutil, subprocess, sys

base=Path(sys.argv[1]).resolve()
out=Path(sys.argv[2]).resolve()
sql=Path("SilkroadOnline/Server/ItemChest/Flowers.sql")
media=Path("BinOut/Client_Bin/Media.pk2").resolve()
staged=out/"Flowers.staged.pk2"
mapping={}
guards=[]
for table,field,old,new,count in [
    ("_RefObjCommon","ID",41800,44100,20),("_RefObjItem","ID",21333,21650,15),
    ("_RefObjChar","ID",18891,20800,5),("_RefSkill","ID",33788,33850,5),
    ("_RefSkillGroup","ID",1011,1050,5),("Tab_RefTactics","dwTacticsID",43861,46200,5)]:
    mapping.update({str(old+i):str(new+i) for i in range(count)})
    guards.append(f"IF EXISTS(SELECT 1 FROM dbo.{table} WITH(UPDLOCK,HOLDLOCK) WHERE {field} BETWEEN {new} AND {new+count-1}) THROW 51203,'{table} range occupied.',1;")
def remap(text):
    return re.sub(r'(?<![\w.])\d+(?![\w.])',lambda m:mapping.get(m[0],m[0]),text)
def one(name):
    files=list(base.rglob(name))
    if len(files)!=1: raise ValueError(name)
    return files[0]
source=one("INSTALL_FLOWERS_SRO_VT_SHARD.sql").read_text(encoding="utf-8-sig")
rows=[remap(x) for x in source.splitlines() if x.startswith(("INSERT INTO [dbo].","SET IDENTITY_INSERT [dbo]."))]
assert sum(x.startswith('INSERT') for x in rows)==55
sql.write_text('\n'.join(["SET NOCOUNT ON;","SET XACT_ABORT ON;","BEGIN TRANSACTION;",
    "IF EXISTS(SELECT 1 FROM dbo._RefObjCommon WHERE CodeName128 LIKE '%SUMMON[_]FLOWER[_]%') THROW 51204,'Flower codes already registered.',1;"]
    +guards+rows+["COMMIT TRANSACTION;",""]),encoding='utf-8-sig')
def skill_stream(data, direction):
    source = Path("SilkroadOnline/Client/client/Core/CGlobalDataManager.cpp").read_bytes()
    def table(name, size):
        block = source.split(name, 1)[1].split(b'{', 1)[1].split(b'}', 1)[0]
        values = bytes(int(v, 16) for v in re.findall(rb'0x[0-9A-Fa-f]+', block))
        if len(values) != size:
            raise ValueError(name)
        return values
    a = table(b's_abyStreamKeyA[167]', 167)
    b = table(b's_abyStreamKeyB[495]', 495)
    return bytes((v + direction * (a[i % 167] - b[i % 495])) & 255
                 for i, v in enumerate(data, 0x8C1F))

def stage_skill_enc():
    name = 'skilldata_35000enc'
    marker = '\r\n//encrypt'.encode('utf-16le')
    path = out/(name+'.new')
    run('read', name, path)
    original = path.read_bytes()
    plain = (out/'skilldata_35000.new').read_bytes()
    if not original.endswith(marker) or not plain.startswith(skill_stream(original[:-22], 1)):
        raise ValueError('SkillData_35000ENC differs from plaintext, check existing skills')
    data = skill_stream(plain, -1) + marker
    if not data.startswith(original[:-22]):
        raise ValueError('Existing skill data changed')
    path.write_bytes(data)
    run('write', name, path)
    check = out/(name+'.check')
    run('read', name, check)
    if check.read_bytes() != data or skill_stream(data[:-22], 1) != plain:
        raise ValueError('SkillData_35000ENC round trip failed')

def daily_flower_text(text):
    """Daily items have their own keys, but use the same flowers as ETC."""
    rows = {row.split('\t')[1]: row for row in text.splitlines()
            if row.startswith('1\tSN_ITEM_') and 'SUMMON_FLOWER_' in row}
    for number in range(1, 6):
        for suffix in ('', '_TT_DESC'):
            source = 'SN_ITEM_ETC_SUMMON_FLOWER_%02d%s' % (number, suffix)
            target = source.replace('_ETC_', '_DAILYLOGIN_')
            if target in rows:
                continue
            if source not in rows or not rows[source].split('\t')[8].strip():
                raise ValueError('Missing flower localization: ' + source)
            text = text.rstrip('\n') + '\n' + rows[source].replace(source, target, 1) + '\n'
    return text

def run(op,name,path):
    subprocess.run([str(out/"MediaFile.exe"),op,staged.name,"server_dep\\silkroad\\textdata\\"+name+".txt",str(path)],cwd=out,check=True)
def snippet(name):
    return remap(one(name+'.txt').read_text(encoding="utf16").strip('\r\n'))
shutil.copyfile(media,staged)
pending=[]
for name in ['itemdata_45000','characterdata_45000','skilldata_35000','effectsound','skilleffect','textdata_object','textdata_equip&skill']:
    file=out/(name+'.new')
    run('read',name,file)
    original=file.read_bytes()
    if name=='effectsound':
        data=original.rstrip(b'\r\n')+b'\r\n'+one('append_to_effectsound.txt').read_bytes().rstrip(b'\r\n')+b'\r\n'
    else:
        text=original.decode('utf16').replace('\r\n','\n')
        if name=='skilleffect':
            for i,section in enumerate(['characterInfo','skillaniset2','skilleffectset'],1):
                pos=text.index('#section\t'+section)
                pos=text.index('\n',pos)+1
                text=text[:pos]+snippet(f'skilleffect_{i}_section_{section}')+'\n'+text[pos:]
        else:
            extra=snippet('append_to_'+name+('_then_encrypt' if name.startswith('skilldata') else ''))
            ids={x.split('\t')[1] for x in text.splitlines() if '\t' in x}
            for row in extra.splitlines():
                if not row.strip(): continue
                key=row.split('\t')[1]
                if key in ids:
                    if name.startswith('textdata'): continue
                    raise ValueError('conflicting ID '+key)
                ids.add(key)
                text=text.rstrip('\n')+'\n'+row+'\n'
        if name=='textdata_object':
            text=daily_flower_text(text)
        data=text.replace('\n','\r\n').encode('utf16')
    if data!=original:
        file.write_bytes(data)
        run('write',name,file)
    pending.append((name,file))
stage_skill_enc()
for name,file in pending:
    check=out/(name+'.check')
    run('read',name,check)
    if check.read_bytes()!=file.read_bytes(): raise ValueError(name)
    print('Verified',name,file.stat().st_size)

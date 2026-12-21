"""Stage from the current Media.pk2 using the project's MediaFile utility."""
from pathlib import Path
import subprocess, sys, shutil, hashlib

work = Path("build/Wheel").resolve()
media = Path("BinOut/Client_Bin/Media.pk2")
package = Path(sys.argv[1])
staged = work/"Flowers.staged.pk2"  # filename allowed by MediaFile.cpp

def digest(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, "sha256").hexdigest()

def run(op, key, path):
    subprocess.run([work/"MediaFile.exe",op,staged.name,key,path],cwd=work,check=True)

def write(key, data):
    path = work/"input.bin"
    path.write_bytes(data)
    run("write",key,path)
    run("read",key,work/"check.bin")
    if (work/"check.bin").read_bytes()!=data:
        raise ValueError(key)

def load(name):
    key = "server_dep\\silkroad\\textdata\\"+name+".txt"
    path = work/(name+".orig")
    run("read",key,path)
    return path.read_bytes().decode("utf16")

base = digest(media)
shutil.copyfile(media,staged)
if digest(staged)!=base:
    raise ValueError("Media changed")
(work/"base.sha256").write_text(base)
items = load("itemdata_45000")
texts = load("textdata_object")
template = next(line.split("\t") for line in load("itemdata_10000").splitlines()
                if line.startswith("1\t6685\tITEM_ETC_ARCHEMY_MAGICSTONE_STR_07\t"))
if template[119]!="MATTR_STR" or template[124]!="50":
    raise ValueError("Template changed")
rows = subprocess.check_output(["sqlcmd","-S",".","-E","-b","-d","SRO_VT_SHARD","-W","-h","-1","-s","|","-Q",
    "SET NOCOUNT ON; SELECT ID,CodeName128,ObjName128,AssocFileIcon128 FROM dbo._RefObjCommon WHERE CodeName128 IN ('ITEM_ETC_WHEEL_FATE','ITEM_ETC_WHEEL_FORTUNE','ITEM_ETC_WHEEL_PEN') ORDER BY ID"]).decode("ascii").strip().splitlines()
if len(rows)!=3:
    raise ValueError(rows)
info = {"FATE":"Replaces all regular blue options. Protection counters are retained.",
        "FORTUNE":"Rerolls Wheel options while keeping the line count.",
        "PEN":"Rerolls one random Wheel value. The same value may occur."}

def append(text, prefix, line):
    matches = [v for v in text.splitlines() if v.startswith(prefix)]
    if matches and matches!=[line]:
        raise ValueError(prefix)
    return text if matches else text.rstrip("\r\n")+"\r\n"+line+"\r\n"

for record in rows:
    number,code,title,icon = record.split("|")
    row = template.copy()
    row[1:4] = number,code,title
    row[5],row[6],row[54],row[124] = "SN_"+code,"SN_"+code+"_TT_DESC",icon,"100"
    if any(x.split("\t")[2:3]==[code] and x.split("\t")[1]!=number for x in items.splitlines()):
        raise ValueError(code)
    items = append(items,"1\t"+number+"\t","\t".join(row))
    for key,value in ((row[5],title),(row[6],info[code.split("_")[-1]])):
        texts = append(texts,"1\t"+key+"\t","\t".join(["1",key]+[value]*13))
    data = next(package.rglob(icon.split("\\")[-1])).read_bytes()
    if not data.startswith(b'JMXVDDJ 1000'):
        raise ValueError(icon)
    write("icon\\"+icon,data)
    print(record)
for name,content in (("itemdata_45000",items),("textdata_object",texts)):
    write("server_dep\\silkroad\\textdata\\"+name+".txt",content.encode("utf16"))
print("Verified",digest(staged))

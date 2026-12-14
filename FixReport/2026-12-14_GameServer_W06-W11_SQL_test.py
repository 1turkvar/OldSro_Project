"""Compile production SQL generator, exercise it only on local #objects in tempdb."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
gs = root/'SilkroadOnline/Server/SR_GameServer'
cpp = r"""
#include <stdio.h>
#include "ResolveMaterialSQL.h"
using namespace MaterialSQL;
int main() {
    Change c[]={{13,101,0,4,0,0},{14,102,2,7,12,102},
                {18,103,0,8,0,0},{19,104,2,9,17,107},
                {15,201,1,0,13,103},{16,301,2,0,14,104},{17,301,9,6,15,105}};
    Plan p(c,c+7);
    Craft craft;
    craft.equipment=15;
    craft.durability=347;
    craft.plus=7;
    craft.magic=4;
    craft.options[13]=86;
    std::string sql;
    if (!Build(7,p,sql,&craft)) return 1;
    puts(sql.c_str());
    Change r[]={{14,102,2,0,12,102},{15,201,347,340,13,103},
                {16,301,2,1,14,104},{17,301,9,3,15,105},
                {19,104,2,1,17,107},{13,101,0,1,0,0}};
    Plan recipe(r,r+6);
    Craft compound;
    compound.options[13]=17;
    if (!Build(7,recipe,sql,&compound)) return 4;
    puts(sql.c_str());
    p.push_back(c[1]);
    if (Build(7,p,sql,&craft)) return 2;
    p.pop_back();p[0].slot=12;
    if (Build(7,p,sql,&craft)) return 3;
    return 0;
}
"""
with tempfile.TemporaryDirectory(dir=root/'build') as tmp:
    Path(tmp,'test.cpp').write_text(cpp,encoding='ascii')
    subprocess.run(['cl','/nologo','/MT','/W4','/EHa','/Od','/RTC1','/GS','/I'+str(gs),
                    'test.cpp'],cwd=tmp,check=True)
    batch=subprocess.check_output([str(Path(tmp,'test.exe'))],cwd=tmp,text=True).strip()

for name in ('_Inventory','_Items','_STRG_ADD_EXPENDABLE_NoTX','_STRG_DEL_ITEM_NoTX'):
    batch=batch.replace('dbo.'+name,'#'+name)
if 'dbo.' in batch or 'USE ' in batch.upper():
    raise RuntimeError('Unexpected persistent SQL reference')

batch,compound=batch.splitlines()
setup=r"""
SET NOCOUNT ON;
CREATE TABLE #_Inventory(CharID int,Slot int,ItemID bigint, PRIMARY KEY(CharID,Slot));
CREATE TABLE #_Items(ID64 bigint PRIMARY KEY,RefItemID int,Data int,Serial64 bigint,OptLevel int DEFAULT 0,MagParamNum int DEFAULT 0);
CREATE TABLE #flags(f int);
INSERT #flags VALUES(0);
GO
CREATE PROCEDURE #_STRG_ADD_EXPENDABLE_NoTX @id bigint OUTPUT,@sn bigint OUTPUT,
    @op int,@actor int,@slot int,@ref int,@qty int AS
BEGIN
    SET @id=67+@slot; SET @sn=167+@slot;
    INSERT #_Items(ID64,RefItemID,Data,Serial64) VALUES(@id,@ref,@qty,@sn);
    UPDATE #_Inventory SET ItemID=@id WHERE CharID=@actor AND Slot=@slot;
    IF (SELECT f FROM #flags)=6 SET @id=-1;
END
GO
CREATE PROCEDURE #_STRG_DEL_ITEM_NoTX @pc int,@actor int,@slot int AS
BEGIN
    DELETE FROM #_Items WHERE ID64=(SELECT ItemID FROM #_Inventory WHERE CharID=@actor AND Slot=@slot);
    UPDATE #_Inventory SET ItemID=0 WHERE CharID=@actor AND Slot=@slot;
    IF (SELECT f FROM #flags)=7 RETURN -1;
    RETURN 1;
END
GO
INSERT #_Inventory VALUES(7,13,0),(7,14,12),(7,15,13),(7,16,14),(7,17,15),(7,18,0),(7,19,17);
INSERT #_Items(ID64,RefItemID,Data,Serial64) VALUES(12,102,2,102),(13,201,347,103),(14,301,2,104),(15,301,9,105),(17,104,2,107);
UPDATE #_Items SET OptLevel=7,MagParamNum=4 WHERE ID64=13;
SELECT * INTO #v FROM #_Inventory;
SELECT * INTO #i FROM #_Items;
"""
def same(v,i):
    return f"""
IF @@TRANCOUNT<>0 OR XACT_STATE()<>0 RAISERROR('Transaction still open',16,1);
IF
 EXISTS(SELECT * FROM #_Inventory EXCEPT SELECT * FROM {v}) OR
 EXISTS(SELECT * FROM {v} EXCEPT SELECT * FROM #_Inventory) OR
 EXISTS(SELECT * FROM #_Items EXCEPT SELECT * FROM {i}) OR
 EXISTS(SELECT * FROM {i} EXCEPT SELECT * FROM #_Items)
 BEGIN SELECT @@TRANCOUNT,XACT_STATE(); SELECT * FROM #_Inventory; SELECT * FROM #_Items; SELECT * FROM {i}; RAISERROR('Unexpected inventory or transaction state',16,1); END;
"""

# INSERT EXEC disallows ROLLBACK in a nested procedure. Inspect returned markers on stdout.
guard="IF @@TRANCOUNT<>1 OR XACT_STATE()<>1"
pieces=batch.split(guard)
assert len(pieces)==8
script=setup
for column in ('Data','OptLevel','MagParamNum'):
    script+=f'UPDATE #_Items SET {column}={column}+1 WHERE ID64=13;\n'+batch+f'\nUPDATE #_Items SET {column}={column}-1 WHERE ID64=13;\n'+same('#v','#i')+'\nGO\n'
for step in range(1,8):
    altered=pieces[:]
    altered[step-1]+="RAISERROR(''Simulated failure'',16,1); "
    script+=guard.join(altered)+'\n'+same('#v','#i')+'\nGO\n'
for code in [6,7]:
    script+=f'UPDATE #flags SET f={code};\n'+batch+'\n'+same('#v','#i')+'\nGO\n'
script+='UPDATE #flags SET f=0;\n'+batch+r"""
SELECT * INTO #finalV FROM #_Inventory;
SELECT * INTO #finalI FROM #_Items;
IF NOT EXISTS(SELECT 1 FROM #finalV WHERE Slot=13 AND ItemID=80)
 OR NOT EXISTS(SELECT 1 FROM #finalI WHERE ID64=80 AND Data=4 AND Serial64=180 AND OptLevel=86)
 OR NOT EXISTS(SELECT 1 FROM #finalI WHERE ID64=12 AND Data=7)
 OR NOT EXISTS(SELECT 1 FROM #finalV WHERE Slot=18 AND ItemID=85)
 OR NOT EXISTS(SELECT 1 FROM #finalI WHERE ID64=85 AND Data=8 AND Serial64=185)
 OR NOT EXISTS(SELECT 1 FROM #finalI WHERE ID64=17 AND Data=9)
 OR (SELECT COUNT(*) FROM #finalV WHERE Slot IN(15,16) AND ItemID=0)<>2
 OR EXISTS(SELECT 1 FROM #finalI WHERE ID64 IN(13,14))
 OR NOT EXISTS(SELECT 1 FROM #finalI WHERE ID64=15 AND Data=6)
 RAISERROR('Commit mismatch',16,1);
GO
"""+batch+'\n'+same('#finalV','#finalI')+'\nGO\n'
result=subprocess.run(['sqlcmd','-S','.','-E','-d','tempdb','-b','-l','5','-t','30','-h','-1','-W','-s','|'],
                      input=script,text=True,capture_output=True,timeout=60)
rows=[r.strip() for r in result.stdout.splitlines() if r.strip()]
expected=['-2|0|0']*12+['18|85|185','13|80|180','-1|0|0','-2|0|0']
if result.returncode or rows!=expected:
    raise RuntimeError((rows[:15],result.stderr[:600]))
print("PASS 3 stale equipment fields, option, 7 intermediate failures, 2 procedure failures, commit, replay, transaction cleanup")

parts=compound.split(guard)
assert len(parts)==7
script=setup
for step in range(6):
    fault=parts[:]
    fault[step]+="RAISERROR(''Simulated failure'',16,1); "
    script+=guard.join(fault)+'\n'+same('#v','#i')+'\nGO\n'
script+=compound+r"""
SELECT * INTO #finalV FROM #_Inventory;
SELECT * INTO #finalI FROM #_Items;
IF NOT EXISTS(SELECT 1 FROM #finalI WHERE ID64=80 AND Data=1 AND OptLevel=17)
 OR NOT EXISTS(SELECT 1 FROM #finalV WHERE Slot=13 AND ItemID=80)
 OR EXISTS(SELECT 1 FROM #finalI WHERE ID64=12)
 OR NOT EXISTS(SELECT 1 FROM #finalI WHERE ID64=13 AND Data=340)
 OR NOT EXISTS(SELECT 1 FROM #finalI WHERE ID64=14 AND Data=1)
 OR NOT EXISTS(SELECT 1 FROM #finalI WHERE ID64=15 AND Data=3)
 OR NOT EXISTS(SELECT 1 FROM #finalI WHERE ID64=17 AND Data=1)
 RAISERROR('Compound mismatch',16,1);
GO
"""+compound+'\n'+same('#finalV','#finalI')+'\nGO\n'
result=subprocess.run(['sqlcmd','-S','.','-E','-d','tempdb','-b','-l','5','-t','30','-h','-1','-W','-s','|'],
                      input=script,text=True,capture_output=True,timeout=60)
rows=[r.strip() for r in result.stdout.splitlines() if r.strip()]
if result.returncode or rows!=['-2|0|0']*6+['13|80|180','-1|0|0','-2|0|0']:
    raise RuntimeError((rows[:15],result.stderr[:600]))
print("PASS compound 6 rollbacks, 4 ingredients, recipe, option, commit, replay")

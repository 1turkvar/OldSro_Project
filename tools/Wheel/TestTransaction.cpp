// Generate an isolated SQL Server test using the actual GameServer query.
#include "../../SilkroadOnline/Server/SR_GameServer/WheelTransaction.h"

static void Query(Wheel::Snapshot& s)
{
    std::string sql=s.Command();
    for(size_t i=sql.find("dbo.");i!=std::string::npos;i=sql.find("dbo.",i+1))
        sql.replace(i,4,"#");
    puts(sql.c_str());
    puts("GO");
}
int main()
{
    Wheel::Snapshot s={0};
    s.character=1; s.id=9; s.serial=11; s.ref=18; s.slot=13;
    s.stoneID=10; s.stoneSerial=12; s.stoneRef=19; s.stone=14;
    s.stock=2; s.old.count=1; s.old.rows[0]=7;
    s.next.count=12;
    Wheel::Raw header=Wheel::Marker;
    for(int field=0;field<4;++field) Wheel::Put(header,field,field+1);
    s.next.rows[0]=header;
    for(int i=1;i<12;++i) s.next.rows[i]=((__int64)i<<32)|68;
    puts("SET NOCOUNT ON; CREATE TABLE #_Inventory(CharID int, Slot int, ItemID bigint);"
         "INSERT #_Inventory VALUES(1,13,9),(1,14,10);"
         "CREATE TABLE #_Items(ID64 bigint,Serial64 bigint,RefItemID int,Data int,MagParamNum int");
    for(int i=1;i<=12;++i) printf(",MagParam%d bigint\n",i);
    puts("); INSERT #_Items(ID64,Serial64,RefItemID,Data,MagParamNum,MagParam1) VALUES"
         "(9,11,18,0,1,7),(10,12,19,2,0,0); CREATE TABLE #fault(f int); INSERT #fault VALUES(1);\nGO\n"
         "CREATE PROC #_STRG_DEL_ITEM_NoTX @kind int,@c int,@s int AS BEGIN "
         "DELETE #_Inventory WHERE CharID=@c AND Slot=@s; IF EXISTS(SELECT 1 FROM #fault) RETURN -4; RETURN 1; END\nGO");
    Query(s);
    puts("IF NOT EXISTS(SELECT 1 FROM #_Items WHERE ID64=9 AND MagParamNum=12 AND MagParam1=4611686018427390161 AND MagParam12=47244640324) THROW 50004,'packed layout',1;\nGO");
    Query(s);
    puts("IF (SELECT Data FROM #_Items WHERE ID64=10)<>1 OR (SELECT MagParam1 FROM #_Items WHERE ID64=9)<>4611686018427390161 THROW 50000,'stack',1;\nGO");
    s.stock=1;
    Query(s);
    puts("IF NOT EXISTS(SELECT 1 FROM #_Inventory WHERE ItemID=10) THROW 50001,'stale target',1;\nGO");
    s.old=s.next; s.next.rows[11]=17;
    Query(s);
    puts("IF NOT EXISTS(SELECT 1 FROM #_Inventory WHERE ItemID=10) OR (SELECT MagParam1 FROM #_Items WHERE ID64=9)<>4611686018427390161 THROW 50002,'rollback',1; DELETE #fault;\nGO");
    Query(s);
    Query(s);
    puts("IF EXISTS(SELECT 1 FROM #_Inventory WHERE ItemID=10) OR (SELECT MagParam12 FROM #_Items WHERE ID64=9)<>17 THROW 50003,'last stone',1; PRINT 'PASS SQL';");
}

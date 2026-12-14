$ErrorActionPreference='Stop'
$suffix=[guid]::NewGuid().ToString('N').Substring(0,10)
$shard="OldSro_ItemChest_Test_$suffix"
$account="OldSro_ItemChest_AccountTest_$suffix"
$created=@()
function RunBatch([string]$Database,[string]$Sql) {
    $db=[Data.Odbc.OdbcConnection]::new("DRIVER={SQL Server};SERVER=.;DATABASE=$Database;Trusted_Connection=Yes")
    try {
        $db.Open()
        foreach($batch in ($Sql -split '(?im)^\s*GO\s*$')) {
            if(!$batch.Trim()){continue}
            $q=$db.CreateCommand(); $q.CommandText=$batch
            $r=$q.ExecuteReader()
            do {
                while($r.Read()) {
                    if($r.FieldCount -eq 15 -and $r[4] -eq 2024) {
                        if($r[5] -eq 2 -and ($r[6] -ne 29 -or $r[8] -ne 4 -or $r[11] -ne 4 -or $r[12] -ne 2)) {
                            throw 'Leap month or longest streak mismatch'
                        }
                        if($r[5] -eq 3 -and ($r[7] -ne 29 -or $r[9] -ne 0 -or $r[11] -ne 0 -or $r[12] -ne 0)) {
                            throw 'Monthly reset mismatch'
                        }
                    }
                    if($r.FieldCount) { $r[0] }
                }
            } while($r.NextResult())
            $r.Dispose()
        }
    } finally { $db.Dispose() }
}
try {
    foreach($name in @($shard,$account)) {
        RunBatch master "CREATE DATABASE [$name]"
        $created += $name
    }
    RunBatch $account @'
CREATE TABLE dbo.TestSilk(UserJID int PRIMARY KEY,Own int,Gift int,Point int);
GO
CREATE VIEW dbo.sk_silk AS SELECT UserJID AS JID,Own AS silk_own,Gift AS silk_gift,Point AS silk_point FROM dbo.TestSilk;
GO
CREATE PROCEDURE dbo._ConsumeSilkByGameServer @JID int,@Own int OUTPUT,@Gift int OUTPUT,@Point int OUTPUT,
    @ShardID int,@CharID int,@PackageID int,@IP int
AS BEGIN
    SET NOCOUNT ON;
    UPDATE dbo.TestSilk SET Own=Own-@Own WHERE UserJID=@JID AND Own>=@Own;
    IF @@ROWCOUNT<>1 RETURN -1;
    UPDATE dbo.TestSilk SET Gift=Gift-@Gift,Point=Point-@Point WHERE UserJID=@JID AND Gift>=@Gift AND Point>=@Point;
    IF @@ROWCOUNT<>1 RETURN -1;
    SELECT @Own=Own,@Gift=Gift,@Point=Point FROM dbo.TestSilk WHERE UserJID=@JID;
    RETURN 1;
END;
'@
    RunBatch $shard @'
CREATE TABLE dbo._User(UserJID int,CharID int,PRIMARY KEY(UserJID,CharID));
CREATE TABLE dbo._Char(CharID int PRIMARY KEY,InventorySize int);
CREATE TABLE dbo._Inventory(CharID int,Slot tinyint,ItemID bigint,PRIMARY KEY(CharID,Slot));
CREATE TABLE dbo._RefObjCommon(ID int PRIMARY KEY,Service int,TypeID1 int,TypeID2 int,Link int);
CREATE TABLE dbo._RefObjItem(ID int PRIMARY KEY,MaxStack int);
CREATE TABLE dbo._Items(ID64 bigint IDENTITY PRIMARY KEY,RefItemID int,Data int,OptLevel int,Variance int,MagParamNum int,Serial64 bigint);
CREATE TABLE dbo.TestFailAllocation(Fail bit NOT NULL);
GO
CREATE PROCEDURE dbo._STRG_ALLOC_ITEM_NoTX @Serial bigint OUTPUT AS
BEGIN
    SET NOCOUNT ON;
    SET @Serial=CASE WHEN EXISTS (SELECT 1 FROM dbo.TestFailAllocation WHERE Fail=1) THEN 0 ELSE 1234 END;
    INSERT dbo._Items(RefItemID,Serial64) VALUES(0,@Serial);
    RETURN CONVERT(int,SCOPE_IDENTITY());
END;
'@
    RunBatch $shard 'ALTER TABLE dbo._RefObjCommon ADD CodeName128 varchar(128); ALTER TABLE dbo._Char ADD CharName16 varchar(64), Deleted bit DEFAULT 0;'
    foreach($file in 'Install.sql','Test.sql','RollBook.sql','TestRollBook.sql','Flowers.sql','TestFlowers.sql','TestLive.sql') {
        $script=Get-Content -LiteralPath (Join-Path $PSScriptRoot $file) -Raw
        RunBatch $shard ($script.Replace('SRO_VT_ACCOUNT.',"[$account]."))
    }
} finally {
    foreach($name in $created) {
        RunBatch master "ALTER DATABASE [$name] SET SINGLE_USER WITH ROLLBACK IMMEDIATE; DROP DATABASE [$name];"
    }
}


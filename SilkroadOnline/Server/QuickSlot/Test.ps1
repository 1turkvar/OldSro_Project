$ErrorActionPreference='Stop'
$database='OldSro_QuickSlot_'+[guid]::NewGuid().ToString('N')
$install=Get-Content -LiteralPath (Join-Path $PSScriptRoot 'Install.sql') -Raw
function Invoke-SlotSql([string]$db,[string]$sql){
    $cn=[System.Data.SqlClient.SqlConnection]::new("Server=.;Database=$db;Integrated Security=True;TrustServerCertificate=True;Pooling=False")
    try {
        $cn.Open()
        $q=$cn.CreateCommand()
        $q.CommandText=$sql
        $dt=[Data.DataTable]::new()
        $dt.Load($q.ExecuteReader())
        return ,$dt
    } finally {$cn.Dispose()}
}
function Test-InstallFailure([int]$number){
    try {[void](Invoke-SlotSql $database $install);throw "Expected SQL $number"}
    catch [System.Data.SqlClient.SqlException] {if($_.Exception.Number -ne $number){throw}}
}
$created=$false
try {
    [void](Invoke-SlotSql master "CREATE DATABASE [$database] COLLATE SQL_Latin1_General_CP1_CI_AS")
    $created=$true
    [void](Invoke-SlotSql master "ALTER DATABASE [$database] SET COMPATIBILITY_LEVEL=100")
    [void](Invoke-SlotSql $database @'
CREATE TABLE dbo._Char(CharID int IDENTITY PRIMARY KEY,Deleted bit NOT NULL DEFAULT 0,RefObjID int,CharName16 varchar(64),Scale int,
 Strength int,Intellect int,LatestRegion int,PosX real,PosY real,PosZ real,AppointedTeleport int,InventorySize int,LastLogout datetime,
 CurLevel int,MaxLevel int,RemainGold bigint,RemainStatPoint int,RemainSkillPoint int,HP int,MP int,JobLvl_Trader int,JobLvl_Hunter int,JobLvl_Robber int,WorldID int);
CREATE TABLE dbo._User(UserJID int,CharID int);
CREATE TABLE dbo._Inventory(CharID int,Slot int,ItemID bigint);
CREATE TABLE dbo._InventoryForAvatar(CharID int,Slot int,ItemID bigint);
CREATE TABLE dbo._CharSkillMastery(CharID int,MasteryID int,Level int);
CREATE TABLE dbo._CharSkill(CharID int,SkillID int,Enable int);
CREATE TABLE dbo._RefCharDefault_SkillMastery(MasteryID int,Race int);
CREATE TABLE dbo._RefCharDefault_Skill(SkillID int,Race int);
CREATE TABLE dbo._CharQuest(CharID int,QuestID int,Status int,AchievementCount int,StartTime datetime,EndTime datetime,QuestData1 int,QuestData2 int);
CREATE TABLE dbo._RefQuest(ID int,CodeName varchar(64));
CREATE TABLE dbo._RefCharDefault_Quest(CodeName varchar(64),Race int,RequiredLevel int,Service int);
CREATE TABLE dbo._StaticAvatar(CharID int);
CREATE TABLE dbo._CharTrijob(CharID int,Job int,Lvl int,Exp int,Reward int,Contribution int);
CREATE TABLE dbo._CharNameList(CharName varchar(64),CharID int);
CREATE TABLE dbo._ClientConfig(CharID int NOT NULL,ConfigType tinyint NOT NULL,SlotSeq tinyint NOT NULL,SlotType tinyint NOT NULL,Data int NOT NULL);
CREATE INDEX IX__ClientConfig ON dbo._ClientConfig(CharID);
CREATE TABLE dbo._RefDummySlot(CNT int PRIMARY KEY);
DECLARE @n int=0;
WHILE @n<240 BEGIN INSERT dbo._RefDummySlot VALUES(@n); SET @n+=1; END;
INSERT dbo._Char(Deleted) VALUES(0),(0),(1);
INSERT dbo._ClientConfig SELECT 1,1,CNT,0,0 FROM dbo._RefDummySlot WHERE CNT<=50;
UPDATE dbo._ClientConfig SET SlotType=2,Data=431 WHERE SlotSeq=41;
INSERT dbo._ClientConfig VALUES(1,0,0,0,12),(1,11,0,0,99),(1,12,0,0,88),(1,13,0,0,77),(1,14,0,0,66),
 (2,1,120,3,787),(2,1,0,1,45),(3,1,5,2,13),(0,1,1,0,9);
EXEC('CREATE PROC dbo._IsExistingCharName @n varchar(64) AS RETURN 0');
EXEC('CREATE PROC dbo._GetObjCountry @id int AS RETURN 0');
EXEC('CREATE PROC dbo._ADD_ITEM_EXTERN @n varchar(64),@c varchar(128),@a int,@b int AS RETURN 1');
EXEC('CREATE PROC dbo._AddNewClientConfig @CharID int AS RETURN 0');
'@)
    $source=(Invoke-SlotSql SRO_VT_SHARD "SELECT OBJECT_DEFINITION(OBJECT_ID('dbo._AddNewChar')) AS body").Rows[0].body
    if($source -notmatch 'exec\s+_AddNewClientConfig\s+@NewCharID' -or $source -match '\bUSE\s+\[?SRO_|SRO_VT_\w+\.'){throw 'Review character creation dependency'}
    [void](Invoke-SlotSql $database $source)
    [void](Invoke-SlotSql $database 'INSERT dbo._ClientConfig VALUES(1,1,0,99,99)')
    Test-InstallFailure 51803
    [void](Invoke-SlotSql $database 'DELETE dbo._ClientConfig WHERE SlotType=99; DELETE dbo._RefDummySlot WHERE CNT=120;')
    Test-InstallFailure 51802
    [void](Invoke-SlotSql $database "IF (SELECT COUNT(*) FROM dbo._ClientConfig)<>60 THROW 51901,'Unexpected change',1; INSERT dbo._RefDummySlot VALUES(120)")
    $first=(Invoke-SlotSql $database $install).Rows[0]
    $second=(Invoke-SlotSql $database $install).Rows[0]
    if($first.AddedRows -ne 189 -or $second.AddedRows -ne 0){throw 'Migration count'}
    'PASS: duplicate and incomplete reference rejected; added 189, repeat 0'
    [void](Invoke-SlotSql $database @'
IF NOT EXISTS(SELECT 1 FROM dbo._ClientConfig WHERE CharID=2 AND SlotSeq=120 AND SlotType=3 AND Data=787)
    OR (SELECT COUNT(*) FROM dbo._ClientConfig WHERE CharID IN(0,3))<>2 THROW 51902,'Preservation',1;
DECLARE @id int;
EXEC @id=dbo._AddNewChar 17,1,'SlotTest',0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0;
IF @id<>4 OR @@TRANCOUNT<>0 THROW 51903,'New character',1;
EXEC dbo._AddNewClientConfig @id;
IF (SELECT COUNT(*) FROM dbo._ClientConfig WHERE CharID=@id)<>126 OR
   (SELECT COUNT(DISTINCT ConfigType) FROM dbo._ClientConfig WHERE CharID=@id AND ConfigType IN(0,11,12,13,14))<>5 OR
   EXISTS(SELECT 1 FROM dbo._ClientConfig WHERE CharID=@id AND (SlotType<>0 OR Data<>0)) THROW 51904,'Defaults',1;
UPDATE dbo._ClientConfig SET SlotType=2,Data=CharID*1000+SlotSeq WHERE CharID IN(1,4) AND ConfigType=1 AND SlotSeq IN(41,51,81,120);
IF @@ROWCOUNT<>8 THROW 51905,'Boundary update',1;
'@)
    [void](Invoke-SlotSql $database @'
IF (SELECT COUNT(*) FROM dbo._ClientConfig WHERE CharID IN(1,4) AND ConfigType=1 AND SlotSeq IN(41,51,81,120)
    AND SlotType=2 AND Data=CharID*1000+SlotSeq)<>8 THROW 51906,'Reopen',1;
IF EXISTS(SELECT 1 FROM (SELECT SlotSeq,ROW_NUMBER() OVER(PARTITION BY CharID ORDER BY SlotSeq)-1 expected
    FROM dbo._ClientConfig WHERE ConfigType=1 AND CharID IN(1,2,4)) x WHERE SlotSeq<>expected) THROW 51907,'Order',1;
IF EXISTS(SELECT 1 FROM dbo._ClientConfig WHERE SlotSeq>120) THROW 51908,'Out of bounds',1;
DELETE dbo._RefDummySlot WHERE CNT=81;
BEGIN TRY
    EXEC dbo._AddNewChar 17,1,'SlotFail',0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0;
    THROW 51909,'Expected creation rejection',1;
END TRY
BEGIN CATCH
    IF XACT_STATE()<>0 ROLLBACK TRANSACTION;
    IF ERROR_NUMBER()<>51805 THROW;
END CATCH;
IF EXISTS(SELECT 1 FROM dbo._Char WHERE CharName16='SlotFail') OR EXISTS(SELECT 1 FROM dbo._ClientConfig WHERE CharID>4)
    THROW 51910,'Partial character',1;
'@)
    'PASS: real _AddNewChar, 126 defaults, retry, slots 41/51/81/120 on new connection, failed creation rollback'
} finally {
    if($created -and $database -match '^OldSro_QuickSlot_[0-9a-f]{32}$'){
        [void](Invoke-SlotSql master "DROP DATABASE [$database]")
    }
}

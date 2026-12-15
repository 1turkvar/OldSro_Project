-- Executed only inside the isolated schema. No production identities consumed.
CREATE TABLE $(Test).AuditID (ID int IDENTITY(900001,1), kind int);
GO
CREATE TRIGGER $(Test).HiveAudit ON $(Test).Tab_RefHive AFTER INSERT AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS(SELECT 1 FROM inserted) INSERT $(Test).AuditID(kind) VALUES(1);
END;
GO
CREATE TRIGGER $(Test).NestAudit ON $(Test).Tab_RefNest AFTER INSERT AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS(SELECT 1 FROM inserted) INSERT $(Test).AuditID(kind) VALUES(2);
END;
GO
DECLARE @results TABLE (id int);
DECLARE @h int,@h2 int,@n int,@n2 int,@long varchar(129)=REPLICATE('A',129),
        @full varchar(128)=REPLICATE('A',128),@depth int=@@TRANCOUNT;
INSERT @results EXEC $(Test).SP_InsertRefHive 1,20,1.5,30,40,1,@full;
SELECT @h=id FROM @results;
IF NOT EXISTS(SELECT 1 FROM $(Test).Tab_RefHive WHERE dwHiveID=@h AND btKeepMonsterCountType=1
    AND dwOverwriteMaxTotalCount=20 AND fMonsterCountPerPC=1.5 AND dwSpawnSpeedIncreaseRate=30
    AND dwMaxIncreaseRate=40 AND btFlag=1 AND GameWorldID=1 AND HatchObjType=1 AND szDescString128=@full)
    THROW 51601,'Legacy Hive',1;
DELETE @results;
INSERT @results EXEC $(Test).SP_InsertRefHive 0,1,0,0,0,0,'Second',90,2;
SELECT @h2=id FROM @results;
IF NOT EXISTS(SELECT 1 FROM $(Test).Tab_RefHive WHERE dwHiveID=@h2 AND GameWorldID=90 AND HatchObjType=2)
    THROW 51602,'Extended Hive',1;
DELETE @results;
INSERT @results EXEC $(Test).SP_InsertRefNest @h,1,-32767,10.25,-2.5,30.75,-123,7,9,20,500,1000,5,1;
SELECT @n=id FROM @results;
IF NOT EXISTS(SELECT 1 FROM $(Test).Tab_RefNest WHERE dwNestID=@n AND dwHiveID=@h
    AND dwTacticsID=1 AND nRegionDBID=-32767 AND fLocalPosX=10.25 AND fLocalPosY=-2.5
    AND fLocalPosZ=30.75 AND wInitialDir=-123 AND nRadius=7 AND nGenerateRadius=9
    AND nChampionGenPercentage=20 AND dwDelayTimeMin=500 AND dwDelayTimeMax=1000
    AND dwMaxTotalCount=5 AND btFlag=1 AND btRespawn=1 AND btType=0)
    THROW 51603,'Legacy Nest',1;
DELETE @results;
INSERT @results EXEC $(Test).SP_InsertRefNest @h2,1,100,1,2,3,0,1,2,0,5,6,1,0,0,1;
SELECT @n2=id FROM @results;
IF NOT EXISTS(SELECT 1 FROM $(Test).Tab_RefNest WHERE dwNestID=@n2 AND dwHiveID=@h2
    AND nRegionDBID=100 AND btRespawn=0 AND btType=1) THROW 51604,'Extended Nest',1;

DELETE @results;
INSERT @results EXEC $(Test).SP_InsertRefHive 1,1,1,1,1,1,@long;
INSERT @results EXEC $(Test).SP_InsertRefHive 1,1,1,1,1,1,'World',99,1;
INSERT @results EXEC $(Test).SP_InsertRefHive 1,1,1,1,1,1,'Type',1,3;
IF (SELECT COUNT(*) FROM @results WHERE id=-1)<>3 THROW 51605,'Invalid Hive',1;
DELETE @results;
INSERT @results EXEC $(Test).SP_InsertRefNest -1,1,100,1,2,3,0,1,2,0,5,6,1,0;
IF NOT EXISTS(SELECT 1 FROM @results WHERE id=-2) THROW 51606,'Missing Hive',1;
DELETE @results;
INSERT @results EXEC $(Test).SP_InsertRefNest @h,1,0,1,2,3,0,1,2,0,5,6,1,0;
IF NOT EXISTS(SELECT 1 FROM @results WHERE id=-3) THROW 51607,'Zero region',1;
DELETE @results;
INSERT @results EXEC $(Test).SP_InsertRefNest @h,1,99999,1,2,3,0,1,2,0,5,6,1,0;
IF NOT EXISTS(SELECT 1 FROM @results WHERE id=-4) THROW 51608,'Missing region',1;
DELETE @results;
INSERT @results EXEC $(Test).SP_InsertRefNest @h,2,100,1,2,3,0,1,2,0,5,6,1,0;
IF NOT EXISTS(SELECT 1 FROM @results WHERE id=-5) THROW 51609,'Missing tactics',1;
DELETE @results;
INSERT @results EXEC $(Test).SP_InsertRefNest @h,1,100,1,2,3,0,1,2,0,5,6,NULL,0;
IF NOT EXISTS(SELECT 1 FROM @results WHERE id=-1) THROW 51610,'Constraint error',1;
IF (SELECT COUNT(*) FROM $(Test).Tab_RefHive)<>2 OR (SELECT COUNT(*) FROM $(Test).Tab_RefNest)<>2
    OR (SELECT COUNT(*) FROM $(Test).AuditID)<>4 OR @@TRANCOUNT<>@depth OR XACT_STATE()<>1
    THROW 51611,'Unexpected rows or transaction state',1;

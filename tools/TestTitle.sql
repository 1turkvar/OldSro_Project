SET NOCOUNT ON;
BEGIN TRAN;
DECLARE @c int=2147483646;
IF EXISTS(SELECT 1 FROM TA.Player WHERE CharID=@c) THROW 51100,'Test ID occupied',1;
DECLARE @o table(K int,I int,V bigint,A bigint);
INSERT @o EXEC TA.ApplyEvent @c,1,-2,1;
IF NOT EXISTS(SELECT 1 FROM @o WHERE K=0 AND I=0 AND A=3) THROW 51101,'Ownership',1;
INSERT @o EXEC TA.ApplyEvent @c,1,1,0,99999999;
IF EXISTS(SELECT 1 FROM TA.Owned WHERE CharID=@c) THROW 51102,'Early award',1;
INSERT @o EXEC TA.ApplyEvent @c,1,1,0,1;
INSERT @o EXEC TA.ApplyEvent @c,1,1,0,9223372036854775807;
INSERT @o EXEC TA.ApplyEvent @c,1,-2,1;
IF NOT EXISTS(SELECT 1 FROM TA.Player WHERE CharID=@c AND ActiveID=1) THROW 51103,'Equip',1;
INSERT @o EXEC TA.ApplyEvent @c,1,-2,0;
IF EXISTS(SELECT 1 FROM TA.Player WHERE CharID=@c AND ActiveID<>0) THROW 51104,'Clear',1;
INSERT @o EXEC TA.ApplyEvent @c,1,6,1,20;
INSERT @o EXEC TA.ApplyEvent @c,1,10,3877,1;
IF EXISTS(SELECT 1 FROM TA.Completed WHERE CharID=@c AND Ach=14) THROW 51105,'Level gate',1;
INSERT @o EXEC TA.ApplyEvent @c,120,10,3877,1;
IF (SELECT COUNT(*) FROM TA.Completed WHERE CharID=@c AND Ach IN (1,3,11,14))<>4 THROW 51106,'Completion',1;
IF NOT EXISTS(SELECT 1 FROM TA.Owned WHERE CharID=@c AND TitleID=6) THROW 51107,'ROC',1;
INSERT TA.Owned VALUES(@c,14,DATEADD(second,-1,SYSUTCDATETIME()));
INSERT @o EXEC TA.ApplyEvent @c,120,-2,14;
IF EXISTS(SELECT 1 FROM TA.Owned WHERE CharID=@c AND TitleID=14) THROW 51108,'Expiry',1;
INSERT @o EXEC TA.ApplyEvent @c,120,21,0,100;
IF NOT EXISTS(SELECT 1 FROM TA.Owned WHERE CharID=@c AND TitleID=2) THROW 51109,'Investment',1;
INSERT @o EXEC TA.ApplyEvent @c,120,17,0,200;
IF NOT EXISTS(SELECT 1 FROM TA.Owned WHERE CharID=@c AND TitleID=11) THROW 51110,'Arena',1;
DECLARE @mob int;
DECLARE mobs CURSOR LOCAL FAST_FORWARD FOR SELECT Target FROM TA.ConditionDef WHERE Ach=15 ORDER BY ID;
OPEN mobs;
FETCH NEXT FROM mobs INTO @mob;
WHILE @@FETCH_STATUS=0
BEGIN
 IF EXISTS(SELECT 1 FROM TA.Completed WHERE CharID=@c AND Ach=15) THROW 51111,'Partial multi-condition',1;
 INSERT @o EXEC TA.ApplyEvent @c,120,10,@mob,1;
 FETCH NEXT FROM mobs INTO @mob;
END
CLOSE mobs;
DEALLOCATE mobs;
IF NOT EXISTS(SELECT 1 FROM TA.Completed WHERE CharID=@c AND Ach=15) THROW 51112,'Multi-condition',1;
IF EXISTS(SELECT 1 FROM TA.Completed WHERE CharID=@c AND Ach IN(91,92)) THROW 51113,'Unmapped boss',1;
ROLLBACK;
PRINT 'PASS TA ownership, unlock, cap, equip, clear, level, potion, ROC, expiry, investment, arena, multi-condition, unmapped boss, rollback';
GO
SET XACT_ABORT ON;
BEGIN TRAN;
DECLARE @actor int=(SELECT TOP 1 CharID FROM dbo._Char WHERE MaxLevel>=1 AND CharID>0 ORDER BY CharID);
IF @actor IS NULL THROW 51130,'Need a test character',1;
DECLARE @fixture table(K int,I int,V bigint,A bigint);
INSERT @fixture EXEC TA.ApplyEvent @actor,20;
DECLARE @event bigint=9223372036854700000;
DECLARE @before bigint=ISNULL((SELECT Rev FROM TA.Player WHERE CharID=@actor),0);
EXEC TA.RecordResult 19,@event,@actor;
EXEC TA.RecordResult 19,@event,@actor;
EXEC TA.RecordResult 22,@event,@actor;
EXEC TA.RecordResult 22,@event,@actor;
IF (SELECT COUNT(*) FROM TA.EventResult WHERE EventID=@event AND CharID=@actor)<>2
 OR (SELECT Rev FROM TA.Player WHERE CharID=@actor)<>@before+2
 THROW 51131,'Duplicate event',1;
IF NOT EXISTS(SELECT 1 FROM TA.Progress WHERE CharID=@actor AND RuleID=9 AND Amount>=1)
 OR NOT EXISTS(SELECT 1 FROM TA.Progress WHERE CharID=@actor AND RuleID=15 AND Amount>=1)
 THROW 51132,'Result not counted',1;
ROLLBACK;
PRINT 'PASS Styria and target trade result replay, rollback';
GO

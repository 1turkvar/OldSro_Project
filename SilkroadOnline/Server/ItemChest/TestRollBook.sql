UPDATE dbo._RefObjCommon SET CodeName128='ITEM_MALL_RESURRECTION_100P_SCROLL' WHERE ID=50;
INSERT ItemChest.Attendance VALUES (22,'20240201'),(22,'20240202'),(22,'20240204'),(22,'20240229');
EXEC ItemChest.RollBook 22,202,1,2024,2;
EXEC ItemChest.RollBook 22,202,1,2024,3;
EXEC ItemChest.RollBook 22,202,3,0,0,1,50;
IF EXISTS(SELECT 1 FROM ItemChest.RollClaim) THROW 51211,'Early claim accepted.',1;
EXEC ItemChest.RollBook 22,202,2;
EXEC ItemChest.RollBook 22,202,2;
IF (SELECT COUNT(*) FROM ItemChest.Attendance WHERE JID=22 AND Stamp=CONVERT(date,GETDATE()))<>1 THROW 51212,'Duplicate check-in.',1;
EXEC ItemChest.RollBook 22,202,3,0,0,1,51;
IF EXISTS(SELECT 1 FROM ItemChest.RollClaim) THROW 51213,'Invalid reward accepted.',1;
EXEC ItemChest.RollBook 22,202,3,0,0,1,50;
EXEC ItemChest.RollBook 22,202,3,0,0,1,50;
IF (SELECT COUNT(*) FROM ItemChest.Entry WHERE UserJID=22 AND Amount=3 AND RefItemID=50)<>1
 OR (SELECT COUNT(*) FROM ItemChest.RollClaim WHERE JID=22)<>1 THROW 51214,'Claim mismatch.',1;
EXEC ItemChest.RollBook 11,101,2;
BEGIN TRY
    EXEC ItemChest.RollBook 11,101,3,0,0,1,50;
    THROW 51215,'Full chest accepted claim.',1;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>51005 THROW;
END CATCH;
IF EXISTS(SELECT 1 FROM ItemChest.RollClaim WHERE JID=11) THROW 51216,'Full chest burned claim.',1;
SELECT 'PASS: calendar, duplicate stamp, invalid item, duplicate claim, full chest rollback';
GO
IF DB_NAME() NOT LIKE 'OldSro[_]ItemChest[_]Test[_]%' THROW 51220,'Only for test databases',1;
DROP TABLE dbo._RefObjCommon, dbo._RefObjItem;
SELECT TOP(0) * INTO dbo._RefObjCommon FROM SRO_VT_SHARD.dbo._RefObjCommon;
SELECT TOP(0) * INTO dbo._RefObjItem FROM SRO_VT_SHARD.dbo._RefObjItem;
SELECT TOP(0) * INTO dbo._RefObjChar FROM SRO_VT_SHARD.dbo._RefObjChar;
SELECT TOP(0) * INTO dbo._RefSkill FROM SRO_VT_SHARD.dbo._RefSkill;
SELECT TOP(0) * INTO dbo._RefSkillGroup FROM SRO_VT_SHARD.dbo._RefSkillGroup;
SELECT TOP(0) * INTO dbo.Tab_RefTactics FROM SRO_VT_SHARD.dbo.Tab_RefTactics;

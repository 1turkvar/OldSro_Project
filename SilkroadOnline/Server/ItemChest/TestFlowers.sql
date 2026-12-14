IF (SELECT COUNT(*) FROM dbo._RefObjCommon c JOIN dbo._RefObjItem i ON i.ID=c.Link
    JOIN dbo._RefObjCommon mob ON mob.CodeName128=i.Desc1_128 JOIN dbo._RefObjChar ch ON ch.ID=mob.Link
    JOIN dbo._RefSkill sk ON sk.ID=ch.DefaultSkill_1 JOIN dbo._RefSkillGroup sg ON sg.ID=sk.GroupID
    JOIN dbo.Tab_RefTactics t ON t.dwObjID=mob.ID WHERE c.TypeID4=20 AND mob.TypeID4=8)<>15
    THROW 51221,'Flower links missing.',1;
EXEC ItemChest.RollBook 22,202,3,0,0,6,44110;
IF NOT EXISTS(SELECT 1 FROM ItemChest.Entry WHERE UserJID=22 AND RefItemID=44110 AND Amount=3)
    THROW 51222,'Flower reward missing.',1;
SELECT 'PASS: flower references and attendance delivery';

DECLARE @Gift uniqueidentifier=NEWID(),@Replay uniqueidentifier=NEWID(),@R int;
EXEC ItemChest.Gift 99,@Gift,'ITEM_DAILYLOGIN_SUMMON_FLOWER_02',1,'','<u j="11" c="101"/><u j="22" c="202"/>';
IF NOT EXISTS(SELECT 1 FROM ItemChest.GiftBatch WHERE Delivered=1 AND RecipientCount=2)
    THROW 51250,'Gift distribution mismatch.',1;
EXEC @R=ItemChest.GrantReward 22,202,'ITEM_DAILYLOGIN_SUMMON_FLOWER_03',1,4,@Replay;
EXEC @R=ItemChest.GrantReward 22,202,'ITEM_DAILYLOGIN_SUMMON_FLOWER_03',1,4,@Replay;
IF (SELECT COUNT(*) FROM ItemChest.Entry WHERE RequestID=@Replay)<>1 THROW 51251,'Duplicate event delivery.',1;
UPDATE dbo._Char SET CharName16='TestGift' WHERE CharID=202;
DECLARE @Single uniqueidentifier=NEWID();
EXEC ItemChest.Gift 99,@Single,'ITEM_DAILYLOGIN_SUMMON_FLOWER_02',1,'TestGift','';
IF NOT EXISTS(SELECT 1 FROM ItemChest.Entry WHERE RequestID=@Single AND UserJID=22)
    THROW 51252,'Named gift missing.',1;
BEGIN TRY
    EXEC ItemChest.Gift 99,@Single,'ITEM_DAILYLOGIN_SUMMON_FLOWER_02',1,'TestGift','';
    THROW 51253,'Duplicate gift accepted.',1;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>2627 THROW;
END CATCH;
IF (SELECT COUNT(*) FROM ItemChest.Entry WHERE RequestID=@Single)<>1 THROW 51254,'Gift repeated.',1;
SELECT 'PASS: gift distribution, named gift, replay, event replay';

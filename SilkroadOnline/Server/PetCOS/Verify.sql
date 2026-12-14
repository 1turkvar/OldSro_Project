CREATE TABLE $(Fixture)._Char(CharID int,CharName16 varchar(64),Deleted tinyint);
CREATE TABLE $(Fixture)._CharCOS(ID int PRIMARY KEY,OwnerCharID int,RefCharID int,State tinyint);
CREATE TABLE $(Fixture)._InvCOS(COSID int);
CREATE TABLE $(Fixture)._Inventory(CharID int,Slot int,ItemID bigint);
CREATE TABLE $(Fixture)._Chest(UserJID int,Slot int,ItemID bigint);
CREATE TABLE $(Fixture)._User(CharID int,UserJID int);
CREATE TABLE $(Fixture)._Items(ID64 bigint,RefItemID int,Data bigint);
CREATE TABLE $(Fixture)._RefObjCommon(ID int,TypeID1 int,TypeID2 int,TypeID3 int,Link int);
CREATE TABLE $(Fixture)._RefObjChar(ID int,InventorySize int);
GO
CREATE PROCEDURE $(Fixture)._DeleteCharCOS_NoTX @COSID int AS
BEGIN
    IF @COSID=99 RETURN -1;
    DELETE $(Fixture)._InvCOS WHERE COSID=@COSID;
    DELETE $(Fixture)._CharCOS WHERE ID=@COSID;
    RETURN 1;
END;
GO
-- LOOKUP
GO
INSERT $(Fixture)._Char VALUES(1,'One',0),(2,'Two',0),(3,'Gone',1);
INSERT $(Fixture)._User VALUES(1,50),(2,60);
INSERT $(Fixture)._RefObjCommon VALUES(10,1,2,3,100),(11,1,2,3,101),(12,3,2,1,0),(13,3,2,2,0);
INSERT $(Fixture)._RefObjChar VALUES(100,10),(101,0);
DECLARE @x int;
EXEC @x=$(Fixture)._GetEngagedCOSID 'Gone'; IF @x<>-1 THROW 51000,'deleted',1;
EXEC @x=$(Fixture)._GetEngagedCOSID 'Unknown'; IF @x<>-1 THROW 51000,'unknown',1;
EXEC @x=$(Fixture)._GetEngagedCOSID 'One'; IF @x<>0 THROW 51000,'empty',1;
INSERT $(Fixture)._CharCOS VALUES(0,0,0,3),(1,1,10,3),(2,1,10,1),(3,1,10,2),(4,1,11,3),(5,1,10,3),
(6,2,10,3),(7,0,10,7),(8,0,10,3),(9,0,10,3);
INSERT $(Fixture)._InvCOS SELECT ID FROM $(Fixture)._CharCOS WHERE ID<>5;
EXEC @x=$(Fixture)._GetEngagedCOSID 'One'; IF @x<>1 THROW 51000,'active direct',1;
EXEC @x=$(Fixture)._GetEngagedCOSID 'One',6; IF @x<>0 THROW 51000,'foreign',1;
INSERT $(Fixture)._Items VALUES(70,12,7),(80,12,8),(90,13,9);
INSERT $(Fixture)._Inventory VALUES(1,13,70),(1,14,90);
INSERT $(Fixture)._Chest VALUES(50,1,80);
EXEC @x=$(Fixture)._GetEngagedCOSID 'One'; IF @x<>0 THROW 51000,'ambiguous',1;
UPDATE $(Fixture)._CharCOS SET State=1 WHERE ID=1;
EXEC @x=$(Fixture)._GetEngagedCOSID 'One'; IF @x<>7 THROW 51000,'bag',1;
EXEC @x=$(Fixture)._GetEngagedCOSID 'One',8; IF @x<>8 THROW 51000,'chest',1;
EXEC @x=$(Fixture)._GetEngagedCOSID 'Two',8; IF @x<>0 THROW 51000,'foreign chest',1;
EXEC @x=$(Fixture)._GetEngagedCOSID 'One',9; IF @x<>0 THROW 51000,'wrong item',1;
IF (SELECT COUNT(*) FROM $(Fixture)._CharacterCOS(1))<>7 THROW 51000,'groups',1;
INSERT $(Fixture)._Chest VALUES(50,2,70);
EXEC @x=$(Fixture)._GetEngagedCOSID 'One'; IF @x<>0 THROW 51000,'duplicate',1;
EXEC @x=$(Fixture)._DeleteOwnedCOS_NoTX 0; IF @x<>-1 THROW 51000,'sentinel',1;
SAVE TRANSACTION failedPet;
INSERT $(Fixture)._CharCOS VALUES(99,1,10,1);
EXEC @x=$(Fixture)._DeleteOwnedCOS_NoTX 1; IF @x<>-2 THROW 51000,'propagation',1;
ROLLBACK TRANSACTION failedPet;
IF (SELECT COUNT(*) FROM $(Fixture)._CharCOS WHERE OwnerCharID=1)<>5 OR NOT EXISTS(SELECT 1 FROM $(Fixture)._InvCOS WHERE COSID=1) THROW 51000,'rollback',1;
EXEC @x=$(Fixture)._DeleteOwnedCOS_NoTX 1; IF @x<>1 OR EXISTS(SELECT 1 FROM $(Fixture)._CharCOS WHERE OwnerCharID=1) THROW 51000,'cleanup',1;
EXEC @x=$(Fixture)._DeleteOwnedCOS_NoTX 1; IF @x<>1 OR (SELECT COUNT(*) FROM $(Fixture)._CharCOS)<>5 THROW 51000,'repeat',1;

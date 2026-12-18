CREATE TABLE $(Fixture).TB_User(JID int PRIMARY KEY,StrUserID varchar(128),postcode varchar(10));
CREATE TABLE $(Fixture)._Punishment(SerialNo int IDENTITY PRIMARY KEY,UserJID int,[Type] tinyint,
 Executor varchar(128),Shard smallint,CharName varchar(64),CharInfo varchar(256),PosInfo varchar(64),
 Guide varchar(512),[Description] varchar(1024),RaiseTime datetime,BlockStartTime datetime,
 BlockEndTime datetime,PunishTime datetime,[Status] tinyint);
CREATE TABLE $(Fixture)._BlockedUser(UserJID int,UserID varchar(128),[Type] tinyint,SerialNo int,
 timeBegin datetime,timeEnd datetime,PRIMARY KEY(UserJID,[Type]),CHECK([Type]<>9));
GO
SET NOCOUNT ON;
INSERT $(Fixture).TB_User VALUES(1,'target','abc'),(2,'other','1');
DECLARE @out table(v int);
INSERT @out EXEC $(Fixture)._RegisterPunishment 1,1,'gm',1,'c','','','','',0,0,1,0;
IF NOT EXISTS(SELECT 1 FROM @out WHERE v=0) OR NOT EXISTS(SELECT 1 FROM $(Fixture)._BlockedUser WHERE UserID='target' AND UserJID=1 AND SerialNo=1) RAISERROR('name',16,1);
DELETE @out;
INSERT @out EXEC $(Fixture)._RegisterPunishment 1,1,'gm',1,'c','','','','',0,0,1,0;
IF NOT EXISTS(SELECT 1 FROM @out WHERE v=-1) RAISERROR('duplicate',16,1);
DELETE @out;
INSERT @out EXEC $(Fixture)._RegisterPunishment 99,1,'gm',1,'c','','','','',0,0,1,0;
IF NOT EXISTS(SELECT 1 FROM @out WHERE v=-2) RAISERROR('missing account',16,1);
INSERT @out EXEC $(Fixture)._RegisterPunishment 1,2,'gm',1,'c','','','','',0,0,1,0;
DELETE @out;
INSERT @out EXEC $(Fixture)._UpdatePunishment 1,2,1,'gm',1,'c','','','','',0,0,2,0;
IF NOT EXISTS(SELECT 1 FROM @out WHERE v=-1) RAISERROR('wrong account',16,1);
DELETE @out;
INSERT @out EXEC $(Fixture)._UpdatePunishment 1,1,1,'gm',1,'c','','','','',0,0,2,0;
IF NOT EXISTS(SELECT 1 FROM @out WHERE v=0) OR NOT EXISTS(SELECT 1 FROM $(Fixture)._BlockedUser WHERE [Type]=2 AND SerialNo=2)
 OR NOT EXISTS(SELECT 1 FROM $(Fixture)._BlockedUser WHERE [Type]=1 AND SerialNo=3) RAISERROR('edit',16,1);
DELETE @out;
INSERT @out EXEC $(Fixture)._UpdatePunishment 1,1,1,'gm',1,'c','','','','',0,0,2,0;
IF NOT EXISTS(SELECT 1 FROM @out WHERE v=-1) OR (SELECT COUNT(*) FROM $(Fixture)._Punishment)<>3 RAISERROR('stale edit',16,1);
GO
EXEC $(Fixture)._RegisterPunishment 1,9,'gm',1,'c','','','','',0,0,1,0;
IF EXISTS(SELECT 1 FROM $(Fixture)._Punishment WHERE [Type]=9) RAISERROR('partial write',16,1);

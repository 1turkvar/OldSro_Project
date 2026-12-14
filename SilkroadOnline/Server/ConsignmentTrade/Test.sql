:ON ERROR EXIT
IF DB_NAME()<>'tempdb' OR SCHEMA_ID('CT') IS NOT NULL OR @@TRANCOUNT<>0 THROW 51002,'require clean tempdb',1;
BEGIN TRAN;
CREATE TABLE dbo._Inventory(CharID int,Slot int,ItemID bigint);
CREATE TABLE dbo._Items(ID64 bigint,RefItemID int,Data int);
CREATE TABLE dbo._CharTrijob(CharID int,JobType int);
GO
:r Schema.sql
GO
INSERT dbo._Inventory VALUES(1,13,100),(2,13,101),(3,13,102),(4,13,103);
INSERT dbo._Items VALUES(100,38025,1),(101,38025,2),(102,38025,2),(103,38024,1);
INSERT dbo._CharTrijob VALUES(1,3),(2,3),(3,2),(4,3);
UPDATE CT.Settings SET Capacity=5;
EXEC CT.Run 0;
EXEC CT.Run 4,1,3,4,13,103,1;
EXEC CT.Run 4,1,2,1,13,100,1;
IF EXISTS(SELECT 1 FROM CT.Investment) THROW 51003,'bad input',1;
EXEC CT.Run 4,1,3,1,13,100,1;
EXEC CT.Run 4,1,3,1,13,100,1;
EXEC CT.Run 4,1,3,2,13,101,2;
EXEC CT.Run 4,1,2,3,13,102,2;
IF (SELECT COUNT(*) FROM CT.Convoy)<>2 OR (SELECT COUNT(*) FROM dbo._Inventory WHERE ItemID=0)<>3 THROW 51004,'dispatch',1;
EXEC CT.Run 2;
EXEC CT.Run 7,1,2,1,0,0,0,'<r><p id="1"/></r>';
EXEC CT.Run 1;
EXEC CT.Run 6,1,3,0,5;
IF EXISTS(SELECT 1 FROM CT.Payout) THROW 51005,'pause or shortcut',1;
EXEC CT.Run 7,1,2,1,0,0,0,'<r><p id="1"/><p id="1"/><p id="3"/><p id="4"/></r>';
EXEC CT.Run 7,1,2,1,0,0,0,'<r><p id="4"/></r>';
EXEC CT.Run 5,1,3,0,1;
EXEC CT.Run 5,1,3,0,2;
EXEC CT.Run 5,1,3,0,3;
EXEC CT.Run 5,1,3,0,4;
EXEC CT.Run 6,1,3,0,5;
IF (SELECT COUNT(*) FROM CT.Payout)<>4 OR (SELECT SUM(Gold) FROM CT.Payout)<>1250000
 OR (SELECT SUM(Exp) FROM CT.Payout)<>12500 OR EXISTS(SELECT 1 FROM CT.Payout WHERE CharID=3)
 OR NOT EXISTS(SELECT 1 FROM CT.Payout WHERE CharID=2 AND Gold=666667 AND Exp=6667) THROW 51006,'payout',1;
DECLARE @pid int=(SELECT ID FROM CT.Payout WHERE CharID=2);
EXEC CT.Run 8,@pid,3,2;
EXEC CT.Run 8,@pid,3,2;
EXEC CT.Run 9,@pid,3,2;
IF (SELECT COUNT(*) FROM CT.Payout WHERE Applied IS NOT NULL)<>1 THROW 51007,'delivery',1;
EXEC CT.Run 1;
EXEC CT.Run 3;
EXEC CT.Run 0;
UPDATE CT.Round SET Due=DATEADD(second,-5,GETUTCDATE()),Total=1 WHERE ID=3;
EXEC CT.Run 0;
IF (SELECT COUNT(*) FROM CT.Convoy)<>6 OR NOT EXISTS(SELECT 1 FROM CT.Round WHERE Phase=4) THROW 51008,'clock',1;
ROLLBACK;
PRINT 'PASS CT SQL';
GO

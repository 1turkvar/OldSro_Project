-- Run from repository root: sqlcmd -S . -E -C -b -d tempdb -i tools/Gori/Test.sql
IF DB_NAME()<>'tempdb' THROW 51100,'Requires tempdb',1;
SET NOCOUNT ON;
BEGIN TRANSACTION;
IF OBJECT_ID('dbo._GoriStack') IS NOT NULL OR OBJECT_ID('dbo._GoriExchange') IS NOT NULL OR OBJECT_ID('dbo._GoriReward') IS NOT NULL
 OR OBJECT_ID('dbo._GoriChoices') IS NOT NULL OR OBJECT_ID('dbo._GoriPayment') IS NOT NULL
 THROW 51101,'Use an isolated tempdb',1;
SELECT ID,Service,TypeID1,TypeID2,TypeID3,TypeID4,Country,Rarity,Link INTO dbo._RefObjCommon
 FROM SRO_VT_SHARD.dbo._RefObjCommon WHERE ID IN (24857,5772,5808,5844,71,107,5889,5890,5891,5892,11251,11287,11323,11359,11395,11431,11467,11503,11539,13933,14005,14041,14077,14113,14149,14797,14833,14869,11611);
SELECT ID,MaxStack,Dur_L INTO dbo._RefObjItem FROM SRO_VT_SHARD.dbo._RefObjItem WHERE ID IN (SELECT Link FROM dbo._RefObjCommon);
CREATE TABLE dbo._Char(CharID int,RemainGold bigint,InventorySize int,Deleted bit);
CREATE TABLE dbo._Inventory(CharID int, Slot int, ItemID bigint);
CREATE TABLE dbo._Items(ID64 bigint,Serial64 bigint,RefItemID int,OptLevel tinyint,Variance bigint,Data int,MagParamNum tinyint,
 MagParam1 bigint,MagParam2 bigint,MagParam3 bigint,MagParam4 bigint,MagParam5 bigint,MagParam6 bigint,MagParam7 bigint,MagParam8 bigint,MagParam9 bigint,MagParam10 bigint,MagParam11 bigint,MagParam12 bigint);
INSERT dbo._Char VALUES(1,1000,45,0);
INSERT dbo._Inventory VALUES(1,13,101),(1,14,102);
INSERT dbo._Items(ID64,RefItemID,Data) VALUES(101,71,1),(102,24857,1);
INSERT dbo._Inventory VALUES(1,15,103),(1,16,0),(1,17,0);
INSERT dbo._Items(ID64,RefItemID,Data) VALUES(103,5889,3);
GO
-- Isolated allocator for tempdb only.
CREATE PROCEDURE dbo._STRG_ADD_EQUIP_NORMAL_NoTX
 @id bigint OUTPUT,@serial bigint OUTPUT,@op int,@char int,@slot int,@ref int,@plus int,@variance bigint,@data int
AS
BEGIN
 IF @slot=17 AND @ref=11251 RETURN;
 SET @id=1000+@slot;
 SET @serial=2000+@slot;
 INSERT dbo._Items(ID64,Serial64,RefItemID,OptLevel,Variance,Data,MagParamNum)
 VALUES(@id,@serial,@ref,@plus,@variance,@data,0);
 UPDATE dbo._Inventory SET ItemID=@id WHERE CharID=@char AND Slot=@slot AND ItemID=0;
END;
GO
:r tools/Gori/Install.sql
:r tools/Gori/Install.sql
:r tools/Gori/Example.sql
GO



:r tools/Gori/StackRewards.sql


-- sqlcmd -S . -E -b -f 65001 -i ... -v Mode=Check
-- Check: transactional round trip, Apply: remove, Restore: recreate with original grants.
SET NOCOUNT ON;
SET XACT_ABORT ON;
SET LOCK_TIMEOUT 3000;
SET ANSI_PADDING ON;
DECLARE @mode int=CASE '$(Mode)' WHEN 'Check' THEN 0 WHEN 'Apply' THEN 1 WHEN 'Restore' THEN 2 END;
IF @mode IS NULL THROW 50001,'Invalid mode',1;
CREATE TABLE #items(id float NOT NULL PRIMARY KEY,CodeName nvarchar(255) COLLATE SQL_Latin1_General_CP1_CI_AS NOT NULL);
INSERT #items VALUES
(1,N'ITEM_COS_P_BROWNIE_SCROLL'),
(2,N'ITEM_COS_P_FLUTE'),
(3,N'ITEM_MALL_SKILL_GOLD_TIME_SERVICE_TICKET_1D'),
(4,N'ITEM_MALL_SKILL_RESTORATION_POTION'),
(5,N'ITEM_SKILL_POINT_3000'),
(6,N'ITEM_ETC_E051125_SANTA_SET_BLUE_M'),
(7,N'ITEM_ETC_E051125_SANTA_SET_BLUE_F'),
(8,N'ITEM_SKILL_POINT_6000'),
(9,N'ITEM_COS_P_BEAR_SCROLL'),
(10,N'ITEM_MALL_GOLD_TIME_SERVICE_TICKET_1D'),
(11,N'ITEM_MALL_REVERSE_RETURN_SCROLL'),
(12,N'ITEM_MALL_AVATAR_M_NASRUN'),
(13,N'ITEM_MALL_AVATAR_W_NASRUN'),
(14,N'ITEM_ETC_E051125_SANTA_SET_RED_M'),
(15,N'ITEM_ETC_E051125_SANTA_SET_RED_F'),
(16,N'ITEM_SKILL_POINT_12000'),
(17,N'ITEM_COS_P_PINKPIG_SCROLL'),
(18,N'ITEM_MALL_DAMAGE_INC_20P_SCROLL'),
(19,N'ITEM_MAILL_WAREHOUSE_ADDITION'),
(20,N'ITEM_COS_P_JINN_SCROLL'),
(21,N'ITEM_MALL_AVATAR_M_NASRUN'),
(22,N'ITEM_MALL_AVATAR_W_NASRUN'),
(23,N'ITEM_SKILL_POINT_20000'),
(24,N'ITEM_COS_P_GOLDPIG_SCROLL'),
(25,N'ITEM_MALL_SKILL_GOLD_TIME_SERVICE_TICKET_4W'),
(26,N'ITEM_MALL_INVENTORY_ADDITION'),
(27,N'ITEM_COS_P_FLUTE_WHITE'),
(28,N'ITEM_MALL_AVATAR_M_NASRUN'),
(29,N'ITEM_MALL_AVATAR_W_NASRUN');
BEGIN TRANSACTION;
BEGIN TRY
 USE SRO_VT_ACCOUNT;
 IF @mode <> 2
 BEGIN
  IF ISNULL(OBJECT_ID('dbo.tmp','U'),-1) <> 1758629308
   OR EXISTS (SELECT 1 FROM sys.objects WHERE parent_object_id=1758629308)
   OR EXISTS (SELECT 1 FROM sys.indexes WHERE object_id=1758629308 AND index_id>0)
   OR EXISTS (SELECT 1 FROM sys.sql_expression_dependencies WHERE referenced_id=1758629308)
   OR EXISTS (SELECT 1 FROM sys.extended_properties WHERE class=1 AND major_id=1758629308)
   OR (SELECT COUNT(*) FROM sys.database_permissions WHERE class=1 AND major_id=1758629308)<>0
   THROW 50002,'Schema changed: tmp',1;
  EXEC(N'IF (SELECT COUNT_BIG(*) FROM dbo.tmp WITH (TABLOCKX,HOLDLOCK))<>0
    THROW 50003,''Data changed: tmp'',1;');
  EXEC(N'DROP TABLE dbo.tmp');
 END
 IF @mode <> 1
 BEGIN
  EXEC(N'CREATE TABLE dbo.tmp (
 UserJID int NOT NULL, UserID varchar(128) COLLATE Latin1_General_CI_AS NOT NULL,
 [Type] tinyint NOT NULL, SerialNo int NOT NULL, timeBegin datetime NOT NULL, timeEnd datetime NOT NULL
  ) ON [PRIMARY]');
 END
 USE SRO_VT_ACCOUNT;
 IF @mode <> 2
 BEGIN
  IF ISNULL(OBJECT_ID('dbo._BlockedUser_bak','U'),-1) <> 1742629251
   OR EXISTS (SELECT 1 FROM sys.objects WHERE parent_object_id=1742629251)
   OR EXISTS (SELECT 1 FROM sys.indexes WHERE object_id=1742629251 AND index_id>0)
   OR EXISTS (SELECT 1 FROM sys.sql_expression_dependencies WHERE referenced_id=1742629251)
   OR EXISTS (SELECT 1 FROM sys.extended_properties WHERE class=1 AND major_id=1742629251)
   OR (SELECT COUNT(*) FROM sys.database_permissions WHERE class=1 AND major_id=1742629251)<>1
   THROW 50002,'Schema changed: _BlockedUser_bak',1;
  EXEC(N'IF (SELECT COUNT_BIG(*) FROM dbo._BlockedUser_bak WITH (TABLOCKX,HOLDLOCK))<>0
    THROW 50003,''Data changed: _BlockedUser_bak'',1;');
  EXEC(N'DROP TABLE dbo._BlockedUser_bak');
 END
 IF @mode <> 1
 BEGIN
  EXEC(N'CREATE TABLE dbo._BlockedUser_bak (
 UserJID int NOT NULL, UserID varchar(128) COLLATE Latin1_General_CI_AS NOT NULL,
 [Type] tinyint NOT NULL, SerialNo int NOT NULL, timeBegin datetime NOT NULL, timeEnd datetime NOT NULL
  ) ON [PRIMARY]');
  EXEC(N'GRANT SELECT ON dbo._BlockedUser_bak TO public');
 END
 USE SRO_VT_ACCOUNT;
 IF @mode <> 2
 BEGIN
  IF ISNULL(OBJECT_ID('dbo.Test_HN','U'),-1) <> 1826105546
   OR EXISTS (SELECT 1 FROM sys.objects WHERE parent_object_id=1826105546)
   OR EXISTS (SELECT 1 FROM sys.indexes WHERE object_id=1826105546 AND index_id>0)
   OR EXISTS (SELECT 1 FROM sys.sql_expression_dependencies WHERE referenced_id=1826105546)
   OR EXISTS (SELECT 1 FROM sys.extended_properties WHERE class=1 AND major_id=1826105546)
   OR (SELECT COUNT(*) FROM sys.database_permissions WHERE class=1 AND major_id=1826105546)<>1
   THROW 50002,'Schema changed: Test_HN',1;
  EXEC(N'IF (SELECT COUNT_BIG(*) FROM dbo.Test_HN WITH (TABLOCKX,HOLDLOCK))<>0
    THROW 50003,''Data changed: Test_HN'',1;');
  EXEC(N'DROP TABLE dbo.Test_HN');
 END
 IF @mode <> 1
 BEGIN
  EXEC(N'CREATE TABLE dbo.Test_HN (
 STT float NULL,
 [Username] nvarchar(255) COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
 [CodeCB] nvarchar(255) COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
 [Họ] nvarchar(255) COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
 [Tên] nvarchar(255) COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
 [Email] nvarchar(255) COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
 [password] nvarchar(255) COLLATE SQL_Latin1_General_CP1_CI_AS NULL,
 F_ONLINE float NULL
  ) ON [PRIMARY]');
  EXEC(N'GRANT SELECT ON dbo.Test_HN TO public');
 END
 USE SRO_VT_SHARD;
 IF @mode <> 2
 BEGIN
  IF ISNULL(OBJECT_ID('dbo.test_item_TNET','U'),-1) <> 644561730
   OR EXISTS (SELECT 1 FROM sys.objects WHERE parent_object_id=644561730)
   OR EXISTS (SELECT 1 FROM sys.indexes WHERE object_id=644561730 AND index_id>0)
   OR EXISTS (SELECT 1 FROM sys.sql_expression_dependencies WHERE referenced_id=644561730)
   OR EXISTS (SELECT 1 FROM sys.extended_properties WHERE class=1 AND major_id=644561730)
   OR (SELECT COUNT(*) FROM sys.database_permissions WHERE class=1 AND major_id=644561730)<>0
   THROW 50002,'Schema changed: test_item_TNET',1;
  EXEC(N'IF (SELECT COUNT_BIG(*) FROM dbo.test_item_TNET WITH (TABLOCKX,HOLDLOCK))<>29
    OR EXISTS (SELECT id,CONVERT(varbinary(510),CodeName) FROM #items EXCEPT SELECT id,CONVERT(varbinary(510),CodeName) FROM dbo.test_item_TNET)
    THROW 50003,''Data changed: test_item_TNET'',1;');
  EXEC(N'DROP TABLE dbo.test_item_TNET');
 END
 IF @mode <> 1
 BEGIN
  EXEC(N'CREATE TABLE dbo.test_item_TNET (
 id float NULL, CodeName nvarchar(255) COLLATE SQL_Latin1_General_CP1_CI_AS NULL
  ) ON [PRIMARY]');
  EXEC(N'INSERT dbo.test_item_TNET(id,CodeName) SELECT id,CodeName FROM #items;
   IF @@ROWCOUNT<>29 OR EXISTS (SELECT id,CONVERT(varbinary(510),CodeName) FROM #items EXCEPT SELECT id,CONVERT(varbinary(510),CodeName) FROM dbo.test_item_TNET)
    THROW 50004,''Restore mismatch'',1;');
 END
 IF @mode=0 ROLLBACK TRANSACTION;
 ELSE COMMIT TRANSACTION;
 PRINT '$(Mode) OK';
END TRY
BEGIN CATCH
 IF XACT_STATE()<>0 ROLLBACK TRANSACTION;
 THROW;
END CATCH;

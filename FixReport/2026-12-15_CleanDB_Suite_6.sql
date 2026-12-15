USE [SRO_VT_SHARD];
SET NOCOUNT ON;
DECLARE @suite bit=0,@server nvarchar(128)=CONVERT(nvarchar(128),SERVERPROPERTY('ServerName'));
IF @@TRANCOUNT=1 AND XACT_STATE()=1 AND OBJECT_ID('tempdb..#OldSroSuite') IS NOT NULL
 AND CONVERT(nvarchar(512),SESSION_CONTEXT(N'OldSroSuiteStep')) COLLATE Latin1_General_100_BIN2=N'STEP:6:'+@server
BEGIN
 SET @suite=1;
 EXEC sys.sp_set_session_context @key=N'OldSroSuiteStep',@value=NULL;
END;
IF (@@TRANCOUNT<>0 AND @suite=0) OR (@@OPTIONS & 2)<>0
BEGIN
 RAISERROR('Use a dedicated session or the CleanDB suite.',16,1);
 RETURN;
END;
DECLARE @approval nvarchar(4000)=CONVERT(nvarchar(4000),SESSION_CONTEXT(N'OldSroReset'));
IF @suite=0
BEGIN
 IF @approval IS NULL
 BEGIN
  SELECT @server AS serverName,DB_NAME() AS previewDatabase,N'RESET_ENTIRE_SHARD' AS operation;
  RETURN;
 END;
 EXEC sys.sp_set_session_context @key=N'OldSroReset',@value=NULL;
 IF @server IS NULL OR @approval COLLATE Latin1_General_100_BIN2<>N'RESET_ENTIRE_SHARD:'+@server
  THROW 55101,'Wrong server or operation.',1;
END;
DECLARE @previousAbort int=@@OPTIONS & 16384;
BEGIN TRY
 SET XACT_ABORT ON;
 IF @suite=0
 BEGIN
DECLARE @folder nvarchar(2048)=CONVERT(nvarchar(2048),SERVERPROPERTY('InstanceDefaultBackupPath'));
IF NULLIF(@folder,N'') IS NULL THROW 56406,'No SQL backup path.',1;
DECLARE @backup nvarchar(2200)=@folder+CASE WHEN RIGHT(@folder,1)=N'\' THEN N'' ELSE N'\' END
 +N'OldSro_SRO_VT_SHARD_'+CONVERT(nvarchar(36),NEWID())+N'.bak';
PRINT @backup;
BACKUP DATABASE [SRO_VT_SHARD] TO DISK=@backup WITH COPY_ONLY,CHECKSUM,NOINIT,STOP_ON_ERROR;
RESTORE VERIFYONLY FROM DISK=@backup WITH CHECKSUM,STOP_ON_ERROR;
 END;
 BEGIN TRAN;
IF @suite=0
BEGIN
DELETE s FROM dbo._SiegeFortressStruct s
JOIN dbo._RefObjCommon r ON r.ID=s.RefObjID
WHERE r.TypeID1=1 AND r.TypeID2=2 AND r.TypeID3=5 AND r.TypeID4=6;
UPDATE dbo._SiegeFortressStruct SET OwnerGuildID=0;
UPDATE dbo._SiegeFortress SET GuildID=0, TaxRatio=0, Tax=0, NPCHired=0,
 TempGuildID=0, Introduction=NULL, CreatedDungeonTime=NULL,
 CreatedDungeonCount=NULL, IntroductionModificationPermission=1;
END;
IF EXISTS(SELECT 1 FROM dbo._UserBalance_Nhat WITH(UPDLOCK,HOLDLOCK) WHERE JID>0)
 OR EXISTS(SELECT 1 FROM dbo._UserOld WITH(UPDLOCK,HOLDLOCK) WHERE UserJID>0)
 THROW 56601,'Legacy balances or owners remain. Review before reset.',1;
IF EXISTS(SELECT 1 FROM dbo._OldSroGuildDonation WITH(UPDLOCK,HOLDLOCK) WHERE Committed=0)
 THROW 56602,'Unresolved guild donations. Review before reset.',1;
UPDATE dbo._TrainingCampHonorRank SET CampID=NULL,[Rank]=NULL;
DELETE FROM [ItemChest].[RollClaim] WITH (TABLOCKX);
DELETE FROM [ItemChest].[Entry] WITH (TABLOCKX);
DELETE FROM [ItemChest].[Attendance] WITH (TABLOCKX);
DELETE FROM [ItemChest].[Purchase] WITH (TABLOCKX);
DELETE FROM [CT].[Payout] WITH (TABLOCKX);
DELETE FROM [CT].[Investment] WITH (TABLOCKX);
DELETE FROM [CT].[Convoy] WITH (TABLOCKX);
DELETE FROM [CT].[Round] WITH (TABLOCKX);
DELETE FROM dbo.[_CharCollectionBook] WITH (TABLOCKX);
DELETE FROM dbo.[_OpenMarket] WITH (TABLOCKX);
DELETE FROM dbo.[_FleaMarketNetwork] WITH (TABLOCKX);
DELETE FROM dbo.[_CharSkill] WITH (TABLOCKX);
DELETE FROM dbo.[_CharSkillMastery] WITH (TABLOCKX);
DELETE FROM dbo.[_GuildMember] WITH (TABLOCKX);
DELETE FROM dbo.[_BlockedWhisperers] WITH (TABLOCKX);
DELETE FROM dbo.[_Inventory] WITH (TABLOCKX);
DELETE FROM dbo.[_InventoryForAvatar] WITH (TABLOCKX);
DELETE FROM dbo.[_InventoryForLinkedStorage] WITH (TABLOCKX);
DELETE FROM dbo.[_TrainingCampMember] WITH (TABLOCKX);
DELETE FROM dbo.[_TrainingCampSubMentorHonorPoint] WITH (TABLOCKX);
DELETE FROM dbo.[_TrainingCampBuffStatus] WITH (TABLOCKX);
DELETE FROM dbo.[_TrainingCampHonorRankUpdateDate] WITH (TABLOCKX);
DELETE FROM dbo.[_TrainingCamp] WITH (TABLOCKX);
DELETE FROM dbo.[_StaticAvatar] WITH (TABLOCKX);
DELETE FROM dbo.[_User] WITH (TABLOCKX);
DELETE FROM dbo.[_Friend] WITH (TABLOCKX);
DELETE FROM dbo.[_Memo] WITH (TABLOCKX);
DELETE FROM dbo.[_TimedJob] WITH (TABLOCKX);
DELETE FROM dbo.[_TimedJobForPet] WITH (TABLOCKX);
DELETE FROM dbo.[_CharTrijobSafeTrade] WITH (TABLOCKX);
DELETE FROM dbo.[_CharTrijob] WITH (TABLOCKX);
DELETE FROM dbo.[_InvCOS] WITH (TABLOCKX);
DELETE FROM dbo.[_Chest] WITH (TABLOCKX);
DELETE FROM dbo.[_ChestInfo] WITH (TABLOCKX);
DELETE FROM dbo.[_ItemPool] WITH (TABLOCKX);
DELETE FROM dbo.[_GuildWar] WITH (TABLOCKX);
DELETE FROM dbo.[_CharNameList] WITH (TABLOCKX);
DELETE FROM dbo.[_CharQuest] WITH (TABLOCKX);
DELETE FROM dbo.[_ClientConfig] WITH (TABLOCKX);
DELETE FROM dbo.[_DeletedChar] WITH (TABLOCKX);
DELETE FROM dbo.[_SiegeFortressStoneState] WITH (TABLOCKX);
DELETE FROM dbo.[_SiegeFortressRequest] WITH (TABLOCKX);
DELETE FROM dbo.[_SiegeFortressObject] WITH (TABLOCKX);
DELETE FROM dbo.[_SiegeFortressItemForge] WITH (TABLOCKX);
DELETE FROM dbo.[_SiegeFortressBattleRecord] WITH (TABLOCKX);
DELETE FROM dbo.[_CharNickNameList] WITH (TABLOCKX);
DELETE FROM dbo.[_GPHistory] WITH (TABLOCKX);
DELETE FROM dbo.[_GuildChest] WITH (TABLOCKX);
DELETE FROM dbo.[_BindingOptionWithItem] WITH (TABLOCKX);
DELETE FROM dbo.[_ExploitLog] WITH (TABLOCKX);
DELETE FROM dbo.[_Log_SEEK_N_DESTROY_ITEM_FAST] WITH (TABLOCKX);
DELETE FROM dbo.[_OldTrijob] WITH (TABLOCKX);
DELETE FROM dbo.[_CharInstanceWorldData] WITH (TABLOCKX);
DELETE FROM dbo.[_ExchangeItem_Payment_Data] WITH (TABLOCKX);
DELETE FROM dbo.[_RentItemInfo] WITH (TABLOCKX);
DELETE FROM dbo.[_FlagWorld_EventParticipants] WITH (TABLOCKX);
DELETE FROM dbo.[_TrijobRanking4WEB] WITH (TABLOCKX);
DELETE FROM dbo._CharCOS WHERE ID>0;
DELETE FROM dbo._Char WHERE CharID>0;
DELETE FROM dbo._Items WHERE ID64>0;
DELETE FROM dbo._AccountJID WHERE JID>0;
UPDATE dbo._AlliedClans SET Ally1=0,Ally2=0,Ally3=0,Ally4=0,Ally5=0,Ally6=0,Ally7=0,Ally8=0;
DELETE FROM dbo._Guild WHERE ID>0;
DELETE FROM dbo._AlliedClans WHERE ID>0;
IF EXISTS(SELECT 1 FROM dbo._User) OR EXISTS(SELECT 1 FROM dbo._Char WHERE CharID>0)
 OR EXISTS(SELECT 1 FROM dbo._AccountJID WHERE JID>0) OR EXISTS(SELECT 1 FROM ItemChest.Purchase)
 THROW 56603,'Unexpected remaining owners.',1;
 COMMIT TRAN;
 IF @previousAbort=0 SET XACT_ABORT OFF;
END TRY
BEGIN CATCH
 IF XACT_STATE()<>0 ROLLBACK TRAN;
 IF @previousAbort=0 SET XACT_ABORT OFF;
 THROW;
END CATCH;

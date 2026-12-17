USE [SRO_VT_SHARD];
SET NOCOUNT ON;
DECLARE @suite bit=0,@server nvarchar(128)=CONVERT(nvarchar(128),SERVERPROPERTY('ServerName'));
IF @@TRANCOUNT=1 AND XACT_STATE()=1 AND OBJECT_ID('tempdb..#OldSroSuite') IS NOT NULL
 AND CONVERT(nvarchar(512),SESSION_CONTEXT(N'OldSroSuiteStep')) COLLATE Latin1_General_100_BIN2=N'STEP:1:'+@server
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
IF @suite=1 SET @approval=NULL;
IF @approval IS NOT NULL
BEGIN
 EXEC sys.sp_set_session_context @key=N'OldSroReset',@value=NULL;
 IF @approval COLLATE Latin1_General_100_BIN2<>N'REFRESH_HONOR'
  THROW 56101,'Unexpected approval. No changes.',1;
END;
DECLARE @rc int,@added int,@rows bigint;
BEGIN TRY
 BEGIN TRAN;
 SELECT @rows=COUNT_BIG(*) FROM dbo._TrainingCampHonorRank WITH(TABLOCKX,HOLDLOCK);
 IF EXISTS(SELECT 1 FROM dbo._TrainingCampHonorRank WHERE Ranking IS NULL OR Ranking NOT BETWEEN 1 AND 50)
  OR EXISTS(SELECT Ranking FROM dbo._TrainingCampHonorRank GROUP BY Ranking HAVING COUNT(*)>1)
  THROW 56102,'Unexpected ranking slots. Inspect before repair.',1;
 ;WITH slots AS (SELECT 1 AS n UNION ALL SELECT n+1 FROM slots WHERE n<50)
 INSERT dbo._TrainingCampHonorRank(Ranking)
 SELECT n FROM slots WHERE NOT EXISTS(SELECT 1 FROM dbo._TrainingCampHonorRank h WHERE h.Ranking=n);
 SET @added=@@ROWCOUNT;
 IF @approval IS NOT NULL
 BEGIN
  EXEC @rc=dbo._TRAINING_CAMP_UPDATEHONORRANK;
  IF ISNULL(@rc,0)<=0 OR XACT_STATE()<>1 OR @@TRANCOUNT<>1
   THROW 56103,'Honor refresh failed.',1;
 END;
 IF (SELECT COUNT(*) FROM dbo._TrainingCampHonorRank)<>50 OR
    (SELECT COUNT(DISTINCT Ranking) FROM dbo._TrainingCampHonorRank WHERE Ranking BETWEEN 1 AND 50)<>50
  THROW 56104,'Incomplete ranking slots.',1;
 COMMIT TRAN;
 SELECT @rows AS previousSlots,@added AS insertedSlots,@rc AS refreshResult;
END TRY
BEGIN CATCH
 IF XACT_STATE()<>0 ROLLBACK TRAN;
 THROW;
END CATCH;

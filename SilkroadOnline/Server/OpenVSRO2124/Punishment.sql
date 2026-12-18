-- OldSro-2124. Body shared by the existing registration and update signatures.
SET NOCOUNT ON;
DECLARE @edit bit = $(UpdateMode), @outer int = @@TRANCOUNT, @result int = 0;
DECLARE @account varchar(128), @newID int, @active int;
BEGIN TRY
    IF @outer = 0 BEGIN TRANSACTION;
    ELSE SAVE TRANSACTION PunishmentSave;
    SELECT @account=StrUserID FROM dbo.TB_User WITH (HOLDLOCK) WHERE JID=@UserJID;
    SELECT @active=SerialNo FROM dbo._BlockedUser WITH (UPDLOCK,HOLDLOCK)
        WHERE UserJID=@UserJID AND [Type]=@Type;
    IF NULLIF(@account,'') IS NULL SET @result=CASE WHEN @edit=1 THEN -1 ELSE -2 END;
    ELSE IF @edit=0 AND @active IS NOT NULL SET @result=-1;
    ELSE IF @edit=1 AND (@active IS NULL OR @SerialNo IS NULL OR @active<>@SerialNo) SET @result=-1;
    IF @result=0 AND @edit=1
    BEGIN
        UPDATE dbo._Punishment SET [Status]=1
            WHERE SerialNo=@SerialNo AND UserJID=@UserJID AND [Type]=@Type AND [Status] IN (0,2);
        IF @@ROWCOUNT<>1 SET @result=-1;
    END
    IF @result=0
    BEGIN
        INSERT dbo._Punishment
            (UserJID,[Type],Executor,Shard,CharName,CharInfo,PosInfo,Guide,[Description],
             RaiseTime,BlockStartTime,BlockEndTime,PunishTime,[Status])
        VALUES (@UserJID,@Type,@Executor,@Shard,@CharName,@CharInfo,@PosInfo,@Guide,@Description,
                @RaiseTime,@BlockStartTime,@BlockEndTime,@PunishTime,CASE WHEN @edit=1 THEN 2 ELSE 0 END);
        SET @newID=CONVERT(int,SCOPE_IDENTITY());
        IF @newID IS NULL RAISERROR('Missing punishment identity',16,1);
        IF @edit=0
            INSERT dbo._BlockedUser(UserJID,UserID,[Type],SerialNo,timeBegin,timeEnd)
            VALUES (@UserJID,@account,@Type,@newID,@BlockStartTime,@BlockEndTime);
        ELSE
            UPDATE dbo._BlockedUser SET UserID=@account,SerialNo=@newID,
                timeBegin=@BlockStartTime,timeEnd=@BlockEndTime
                WHERE UserJID=@UserJID AND [Type]=@Type AND SerialNo=@SerialNo;
        IF @@ROWCOUNT<>1 RAISERROR('Missing active punishment',16,1);
    END
    IF @outer=0 COMMIT TRANSACTION;
END TRY
BEGIN CATCH
    IF @outer=0 AND XACT_STATE()<>0 ROLLBACK TRANSACTION;
    ELSE IF @outer>0 AND XACT_STATE()=1 ROLLBACK TRANSACTION PunishmentSave;
    SET @result=-2;
END CATCH
SELECT @result;

-- Run on the shard database. Job 8 awards GP only. Job 42 exchanges SP for GP.
SET ANSI_NULLS ON
SET QUOTED_IDENTIFIER ON
GO
IF OBJECT_ID(N'dbo._OldSroGuildDonation',N'U') IS NULL
CREATE TABLE dbo._OldSroGuildDonation
(
    OperationID binary(16) NOT NULL PRIMARY KEY NONCLUSTERED,
    CreatedUTC datetime2 NOT NULL DEFAULT SYSUTCDATETIME(),
    GuildID int NOT NULL, CharID int NOT NULL, Amount int NOT NULL,
    SPBefore int NOT NULL, GuildBefore int NOT NULL, MemberBefore int NOT NULL,
    Committed bit NOT NULL
)
GO
CREATE OR ALTER PROCEDURE dbo._OldSroDonateGP
    @Guild int, @Char int, @Amount int, @GP int, @Member int,
    @SP int, @Hex varchar(32), @Mode int
AS
BEGIN
    SET NOCOUNT ON;
    SET XACT_ABORT ON;
    DECLARE @Key binary(16);
    IF DATALENGTH(@Hex)=32 AND @Hex COLLATE Latin1_General_BIN2 NOT LIKE '%[^0-9A-F]%' SET @Key=CONVERT(binary(16),@Hex,2);
    -- mode 0 submit, 1 resolve only, 8 automatic credit
    IF @@TRANCOUNT<>0 OR @Mode NOT IN (0,1,8) OR @Guild<=0 OR @Char<=0 OR @Amount<=0
       OR @Mode IS NULL OR @Amount IS NULL OR @Guild IS NULL OR @Char IS NULL
       OR (@Mode<>8 AND (@Key IS NULL OR @SP IS NULL OR @SP<@Amount))
       OR (@Mode=8 AND @Key IS NOT NULL)
        RETURN 0;
    BEGIN TRY
        BEGIN TRAN;
        IF @Mode<>8
        BEGIN
            DECLARE @result int;
            SELECT @result=CASE WHEN GuildID=@Guild AND CharID=@Char AND Amount=@Amount
                    AND SPBefore=@SP AND Committed=1 THEN 2 ELSE 0 END
            FROM dbo._OldSroGuildDonation WITH(UPDLOCK,HOLDLOCK) WHERE OperationID=@Key;
            IF @result IS NOT NULL
            BEGIN
                COMMIT;
                RETURN @result;
            END;
            INSERT dbo._OldSroGuildDonation(OperationID,GuildID,CharID,Amount,SPBefore,GuildBefore,MemberBefore,Committed)
                VALUES(@Key,@Guild,@Char,@Amount,@SP,@GP,@Member,0);
            IF @Mode=1
            BEGIN
                COMMIT;
                RETURN 0;
            END;
        END;
        IF @GP<0 OR @Member<0 OR @GP>2147483647-@Amount OR @Member>2147483647-@Amount
           OR @GP IS NULL OR @Member IS NULL
        BEGIN
            ROLLBACK;
            RETURN 0;
        END;
        UPDATE dbo._Guild SET GatheredSP=@GP+@Amount
            WHERE ID=@Guild AND GatheredSP=@GP AND Lvl BETWEEN 1 AND 5;
        IF @@ROWCOUNT<>1 BEGIN ROLLBACK; RETURN 0; END;
        UPDATE dbo._GuildMember SET GP_Donation=@Member+@Amount
            WHERE GuildID=@Guild AND CharID=@Char AND GP_Donation=@Member;
        IF @@ROWCOUNT<>1 BEGIN ROLLBACK; RETURN 0; END;
        IF @Mode=0
        BEGIN
            UPDATE dbo._Char SET RemainSkillPoint=@SP-@Amount
                WHERE CharID=@Char AND GuildID=@Guild AND RemainSkillPoint=@SP;
            IF @@ROWCOUNT<>1 BEGIN ROLLBACK; RETURN 0; END;
            UPDATE dbo._OldSroGuildDonation SET Committed=1 WHERE OperationID=@Key;
            IF @@ROWCOUNT<>1 BEGIN ROLLBACK; RETURN 0; END;
        END;
        COMMIT;
        RETURN 1;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT>0 ROLLBACK;
        THROW;
    END CATCH;
END
GO

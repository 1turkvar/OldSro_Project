-- SILKROAD_R_SHARD only. The old trigger references a missing local audit table.
SET ANSI_NULLS ON;
SET QUOTED_IDENTIFIER ON;
GO
IF NOT EXISTS(SELECT 1 FROM sys.triggers WHERE object_id=OBJECT_ID('dbo._SK_SILK_TR_U')
    AND parent_id=OBJECT_ID('dbo.SK_Silk') AND is_disabled=0)
    THROW 51840,'Unexpected Silk audit trigger or state',1;
IF OBJECT_ID('dbo._LogEventSilk','U') IS NULL
    CREATE TABLE dbo._LogEventSilk(
        EventID bigint IDENTITY(1,1) NOT NULL PRIMARY KEY,
        EventTime datetime2(3) NOT NULL DEFAULT SYSUTCDATETIME(),
        JID int NOT NULL,
        BeforeSilk bigint NOT NULL,
        AfterSilk bigint NOT NULL
    );
GO
ALTER TRIGGER dbo._SK_SILK_TR_U ON dbo.SK_Silk AFTER UPDATE
AS
BEGIN
    SET NOCOUNT ON;
    IF NOT UPDATE(silk_own) RETURN;
    IF UPDATE(JID) AND EXISTS(SELECT JID FROM deleted EXCEPT SELECT JID FROM inserted)
        THROW 51841,'Change JID separately from Silk balances',1;

    INSERT dbo._LogEventSilk(JID,BeforeSilk,AfterSilk)
    SELECT i.JID,d.silk_own,i.silk_own
    FROM inserted i JOIN deleted d ON d.JID=i.JID
    WHERE i.silk_own>d.silk_own
      AND CONVERT(bigint,i.silk_own)-d.silk_own NOT IN (30,50,100,200,300,400,500,700,1000,1500,2000);
END;
GO

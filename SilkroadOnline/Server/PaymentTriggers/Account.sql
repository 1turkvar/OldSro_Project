-- SRO_VT_ACCOUNT. Install in a single transaction with the companion script.
SET ANSI_NULLS ON;
SET QUOTED_IDENTIFIER ON;
GO
IF NOT EXISTS (SELECT 1 FROM sys.triggers WHERE object_id=OBJECT_ID('dbo.trgPaygate_Trans_Log')
    AND parent_id=OBJECT_ID('dbo.tb_paygate_trans') AND is_disabled=0)
    THROW 51830,'Unexpected Paygate trigger or state',1;
IF NOT EXISTS (SELECT 1 FROM sys.indexes WHERE object_id=OBJECT_ID('dbo.tb_paygate_trans')
               AND name='IX_Paygate_PartnerReference')
    CREATE INDEX IX_Paygate_PartnerReference ON dbo.tb_paygate_trans
        (account_id,PG_TransID,trans_type,bank_id);
GO
ALTER TRIGGER dbo.trgPaygate_Trans_Log ON dbo.tb_paygate_trans
AFTER INSERT
AS
BEGIN
    SET NOCOUNT ON;
    IF NOT EXISTS(SELECT 1 FROM inserted WHERE trans_type IN (N'ChargeMoney',N'PurchaseSilk')) RETURN;

    IF EXISTS(SELECT 1 FROM inserted WHERE trans_type IN (N'ChargeMoney',N'PurchaseSilk')
              AND (NULLIF(RTRIM(account_id),'') IS NULL OR moneyValue IS NULL OR moneyValue<0))
        THROW 51831,'Invalid payment partner or amount',1;

    DECLARE @opening TABLE(
        account_id varchar(15) COLLATE DATABASE_DEFAULT PRIMARY KEY,
        balance int NULL
    );
    -- Read the balance only after obtaining update locks. Hold them through the caller's commit.
    INSERT @opening(account_id,balance)
    SELECT a.account_id,p.balance
    FROM (SELECT DISTINCT account_id FROM inserted WHERE trans_type IN (N'ChargeMoney',N'PurchaseSilk')) a
    LEFT JOIN dbo.tb_partnerInfo p WITH(UPDLOCK,HOLDLOCK) ON p.partnerID=a.account_id;
    IF EXISTS(SELECT 1 FROM @opening WHERE balance IS NULL)
        THROW 51832,'Unknown payment partner or missing opening balance',1;

    -- A positive gateway ID is scoped to partner, bank and operation. NULL/zero are not identifiers.
    IF EXISTS(
        SELECT 1 FROM inserted i JOIN dbo.tb_paygate_trans t WITH(UPDLOCK,HOLDLOCK)
          ON t.account_id=i.account_id AND t.PG_TransID=i.PG_TransID AND t.trans_type=i.trans_type
          AND (t.bank_id=i.bank_id OR (t.bank_id IS NULL AND i.bank_id IS NULL))
          AND t.trans_ID<>i.trans_ID
        WHERE i.PG_TransID>0 AND i.trans_type IN (N'ChargeMoney',N'PurchaseSilk')
    ) THROW 51833,'Duplicate gateway transaction',1;

    DECLARE @ledger TABLE(
        trans_ID int PRIMARY KEY, account_id varchar(15) COLLATE DATABASE_DEFAULT NOT NULL,
        opening bigint NOT NULL, closing bigint NOT NULL, lastRow bit NOT NULL
    );
    ;WITH movements AS (
        SELECT i.trans_ID,i.account_id,b.balance,
               CASE WHEN i.trans_type=N'ChargeMoney' THEN CONVERT(bigint,i.moneyValue)
                    ELSE -CONVERT(bigint,i.moneyValue) END AS delta
        FROM inserted i JOIN @opening b ON b.account_id=i.account_id
        WHERE i.trans_type IN (N'ChargeMoney',N'PurchaseSilk')
    ), running AS (
        SELECT trans_ID,account_id,delta,
               balance+SUM(delta) OVER(PARTITION BY account_id ORDER BY trans_ID ROWS UNBOUNDED PRECEDING) AS closing,
               MAX(trans_ID) OVER(PARTITION BY account_id) AS lastID
        FROM movements
    )
    INSERT @ledger(trans_ID,account_id,opening,closing,lastRow)
    SELECT trans_ID,account_id,closing-delta,closing,CASE WHEN trans_ID=lastID THEN 1 ELSE 0 END FROM running;

    IF EXISTS(SELECT 1 FROM @ledger WHERE closing NOT BETWEEN -2147483648 AND 2147483647)
        THROW 51834,'Payment balance outside the storage range',1;

    UPDATE t SET beforeMoney=l.opening,afterMoney=l.closing
    FROM dbo.tb_paygate_trans t JOIN @ledger l ON l.trans_ID=t.trans_ID;
    IF @@ROWCOUNT<>(SELECT COUNT(*) FROM @ledger) THROW 51835,'Payment ledger row mismatch',1;

    UPDATE p SET balance=l.closing,udate=GETDATE()
    FROM dbo.tb_partnerInfo p JOIN @ledger l ON l.account_id=p.partnerID WHERE l.lastRow=1;
    IF @@ROWCOUNT<>(SELECT COUNT(*) FROM @opening) THROW 51836,'Payment balance row mismatch',1;
END;
GO

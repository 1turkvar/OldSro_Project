-- Read-only. Dates use the SQL Server clock, as in the payment procedure.
USE SRO_VT_SHARD;
SET NOCOUNT ON;
DECLARE @start date=DATEADD(day,1-DAY(GETDATE()),CONVERT(date,GETDATE()));
;WITH purchases AS
(
    SELECT JID,SUM(CONVERT(bigint,Silk_Own)) AS spent
    FROM SRO_VT_ACCOUNT.dbo.SK_PackageItemSaleLog
    WHERE ShardID=0 AND JID>0 AND RegDate>=@start AND RegDate<DATEADD(month,1,@start)
    GROUP BY JID HAVING SUM(CONVERT(bigint,Silk_Own))>0
), ranked AS
(
    SELECT JID,spent,ROW_NUMBER() OVER(ORDER BY spent DESC,JID ASC) AS place
    FROM purchases
)
SELECT JID,spent,place,
       CASE WHEN spent>=5000 AND place<=10 THEN 'VIP'
            WHEN spent>=5000 THEN 'Platinum'
            WHEN spent>=1000 THEN 'Gold'
            WHEN spent>=300 THEN 'Silver'
            WHEN spent>=100 THEN 'Bronze'
            ELSE 'Iron' END AS tier,
       DATEADD(month,1,@start) AS recalculation
FROM ranked ORDER BY place;

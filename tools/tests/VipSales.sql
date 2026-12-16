-- No persistent objects. Check account aggregation, period boundaries and ties.
SET NOCOUNT ON;
DECLARE @start date='20261201';
DECLARE @sales TABLE(JID int,ShardID int,CharID int,Silk_Own int,Silk_Gift int,RegDate datetime);
INSERT @sales VALUES
(1,0,111,100,0,'20261201'),(1,0,112,200,0,'20261231 23:59:59'),
(1,0,111,700,0,'20270101'),(1,0,111,700,0,'20261130'),
(1,1,111,700,0,'20261219'),(2,0,222,0,9999,'20261220'),
(3,0,333,5000,0,'20261204'),(4,0,444,5000,0,'20261204'),
(5,0,555,5000,0,'20261204'),(6,0,666,5000,0,'20261204'),
(7,0,777,5000,0,'20261204'),(8,0,888,5000,0,'20261204'),
(9,0,999,5000,0,'20261204'),(10,0,110,5000,0,'20261204'),
(11,0,111,5000,0,'20261204'),(12,0,112,5000,0,'20261204'),
(13,0,113,5000,0,'20261204');
DECLARE @ranked TABLE(JID int,spent bigint,place bigint);
INSERT @ranked
SELECT JID,SUM(CONVERT(bigint,Silk_Own)),ROW_NUMBER() OVER(ORDER BY SUM(CONVERT(bigint,Silk_Own)) DESC,JID)
FROM @sales WHERE ShardID=0 AND JID>0
AND RegDate>=DATEADD(month,DATEDIFF(month,0,@start),0)
AND RegDate<DATEADD(month,DATEDIFF(month,0,@start)+1,0)
GROUP BY JID HAVING SUM(CONVERT(bigint,Silk_Own))>0;
IF (SELECT COUNT(*) FROM @ranked)<>12 OR NOT EXISTS(SELECT 1 FROM @ranked WHERE JID=1 AND spent=300)
    OR EXISTS(SELECT 1 FROM @ranked WHERE JID=2)
    OR (SELECT COUNT(*) FROM @ranked WHERE spent>=5000 AND place<=10)<>10
    OR NOT EXISTS(SELECT 1 FROM @ranked WHERE JID=13 AND place=11)
    THROW 51610,'VIP ranking failure',1;
PRINT 'PASS VIP sales, gift exclusion, shard filter, month turnover, account totals and ties';

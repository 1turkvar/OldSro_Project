SET NOCOUNT ON;
SET QUOTED_IDENTIFIER ON;
USE tempdb;
CREATE TABLE #Before (JID int NOT NULL, Status tinyint NOT NULL, Payload char(48) NOT NULL);
CREATE TABLE #After (JID int NOT NULL, Status tinyint NOT NULL, Payload char(48) NOT NULL);
CREATE INDEX JID_only ON #Before(JID) WITH (FILLFACTOR=90);
CREATE INDEX JID_Status ON #Before(JID,Status) WITH (FILLFACTOR=90);
CREATE INDEX JID_Status ON #After(JID,Status) WITH (FILLFACTOR=90);
;WITH digit(n) AS (SELECT n FROM (VALUES(0),(1),(2),(3),(4),(5),(6),(7),(8),(9)) d(n))
SELECT a.n+10*b.n+100*c.n+1000*d.n AS n INTO #src FROM digit a CROSS JOIN digit b CROSS JOIN digit c CROSS JOIN digit d;
INSERT #Before SELECT n%1000,(n/1000)%3,'x' FROM #src;
INSERT #After SELECT n%1000,(n/1000)%3,'x' FROM #src;
IF EXISTS(SELECT JID,Status,COUNT_BIG(*) FROM #Before GROUP BY JID,Status EXCEPT SELECT JID,Status,COUNT_BIG(*) FROM #After GROUP BY JID,Status)
 OR (SELECT COUNT(*) FROM #After)<>10000 THROW 52000,'Result mismatch',1;
SELECT CASE WHEN p.object_id=OBJECT_ID('tempdb..#Before') THEN 'Before' ELSE 'After' END phase,i.name,p.row_count,p.used_page_count*8 usedKB,o.leaf_insert_count
FROM sys.dm_db_partition_stats p JOIN sys.indexes i ON i.object_id=p.object_id AND i.index_id=p.index_id
OUTER APPLY sys.dm_db_index_operational_stats(DB_ID(),p.object_id,p.index_id,1)o
WHERE p.object_id IN (OBJECT_ID('tempdb..#Before'),OBJECT_ID('tempdb..#After')) AND p.index_id>0;
SET STATISTICS IO ON;
SELECT COUNT(*) FROM #Before WHERE JID=22;
SELECT COUNT(*) FROM #After WHERE JID=22;
SELECT COUNT(*) FROM #Before WHERE JID=22 AND Status=1;
SELECT COUNT(*) FROM #After WHERE JID=22 AND Status=1;
SET STATISTICS IO OFF;

SET NOCOUNT ON;
SET XACT_ABORT OFF;
CREATE TABLE #Policy(RefPackageItemCodeName varchar(128) NOT NULL,FourCC int NOT NULL,Country int NOT NULL,
 PRIMARY KEY CLUSTERED(RefPackageItemCodeName,FourCC,Country));
CREATE INDEX IX_TestCountry ON #Policy(Country,RefPackageItemCodeName,FourCC);
INSERT #Policy VALUES ('test',1,1),('test',1,2),('test',2,1),('other',1,1);
BEGIN TRY
 INSERT #Policy VALUES ('test',1,1);
 THROW 54100,'Unexpected duplicate',1;
END TRY
BEGIN CATCH
 IF ERROR_NUMBER()<>2627 THROW;
END CATCH;
IF (SELECT COUNT(*) FROM #Policy WITH(INDEX(IX_TestCountry),FORCESEEK) WHERE Country=1)<>3 THROW 54101,'Seek mismatch',1;
CREATE TABLE #P(a int NOT NULL,b int NOT NULL,PRIMARY KEY(a,b));
CREATE TABLE #C(a int NULL,b int NULL);
INSERT #P VALUES(1,1),(2,2);
INSERT #C VALUES(1,1),(1,2),(NULL,1),(2,NULL),(NULL,NULL);
IF (SELECT COUNT_BIG(*) FROM #C c WHERE c.a IS NOT NULL AND c.b IS NOT NULL AND NOT EXISTS(SELECT 1 FROM #P p WHERE p.a=c.a AND p.b=c.b))<>1
 THROW 54102,'Composite FK test failed',1;
PRINT 'PASS: duplicate rejected, Country seek, composite mismatch and NULL handling';

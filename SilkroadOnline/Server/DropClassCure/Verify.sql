-- Only run through Install.ps1. All writes use the disposable test schema.
DECLARE @lvl int,@p1 real,@p2 real,@p3 real,@p4 real,@p5 real,@p6 real,@count int=0;
DECLARE levels CURSOR LOCAL FAST_FORWARD FOR
    SELECT MonLevel,ProbGroup1,ProbGroup2,ProbGroup3,ProbGroup4,ProbGroup5,ProbGroup6
    FROM dbo._RefDropClassSel_Cure ORDER BY MonLevel;
OPEN levels;
FETCH NEXT FROM levels INTO @lvl,@p1,@p2,@p3,@p4,@p5,@p6;
WHILE @@FETCH_STATUS=0
BEGIN
    EXEC $(Fixture)._InsertRefDropClassSel_Cure @lvl,@p1,@p2,@p3,@p4,@p5,@p6;
    SET @count+=1;
    FETCH NEXT FROM levels INTO @lvl,@p1,@p2,@p3,@p4,@p5,@p6;
END;
CLOSE levels;
DEALLOCATE levels;
IF @count=0 OR @count<>(SELECT COUNT(*) FROM $(Fixture)._RefDropClassSel_Cure)
 OR EXISTS(SELECT MonLevel,ProbGroup1,ProbGroup2,ProbGroup3,ProbGroup4,ProbGroup5,ProbGroup6
           FROM dbo._RefDropClassSel_Cure EXCEPT
           SELECT MonLevel,ProbGroup1,ProbGroup2,ProbGroup3,ProbGroup4,ProbGroup5,ProbGroup6
           FROM $(Fixture)._RefDropClassSel_Cure)
 OR EXISTS(SELECT 1 FROM $(Fixture)._RefDropClassSel_Cure WHERE ProbGroup7<>0 OR ProbGroup8<>0
    OR ProbGroup9<>0 OR ProbGroup10<>0 OR ProbGroup11<>0 OR ProbGroup12<>0 OR ProbGroup13<>0 OR ProbGroup14<>0)
    THROW 51802,'Legacy compatibility failure',1;

-- Reset only the private copy, so the test levels never conflict with future production data.
DELETE FROM $(Fixture)._RefDropClassSel_Cure;
EXEC $(Fixture)._InsertRefDropClassSel_Cure 1,
    .001,.002,.003,.004,.005,.006,.007,.008,.009,.010,.011,.012,.013,.014;
EXEC $(Fixture)._InsertRefDropClassSel_Cure 2,0,0,0,0,0,0,@ProbGroup14=.125;
BEGIN TRY
    EXEC $(Fixture)._InsertRefDropClassSel_Cure 1,0,0,0,0,0,0;
    THROW 51803,'Duplicate accepted',1;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>51801 THROW;
END CATCH;
BEGIN TRY
    EXEC $(Fixture)._InsertRefDropClassSel_Cure 3,0,0,0,0,0,0,@ProbGroup14=NULL;
    THROW 51804,'NULL accepted',1;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>515 THROW;
END CATCH;
IF (SELECT COUNT(*) FROM $(Fixture)._RefDropClassSel_Cure)<>2
 OR NOT EXISTS(SELECT 1 FROM $(Fixture)._RefDropClassSel_Cure WHERE MonLevel=1)
 OR EXISTS(SELECT * FROM $(Fixture)._RefDropClassSel_Cure WHERE MonLevel=1 EXCEPT
    SELECT 1,CONVERT(real,.001),CONVERT(real,.002),CONVERT(real,.003),CONVERT(real,.004),
        CONVERT(real,.005),CONVERT(real,.006),CONVERT(real,.007),CONVERT(real,.008),
        CONVERT(real,.009),CONVERT(real,.010),CONVERT(real,.011),CONVERT(real,.012),
        CONVERT(real,.013),CONVERT(real,.014))
 OR NOT EXISTS(SELECT 1 FROM $(Fixture)._RefDropClassSel_Cure WHERE MonLevel=2 AND ProbGroup14=.125 AND ProbGroup13=0)
 OR @@TRANCOUNT<>1 OR XACT_STATE()<>1 THROW 51805,'Values or transaction mismatch',1;
SELECT @count;

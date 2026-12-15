ALTER PROCEDURE dbo._InsertRefDropClassSel_Cure
    @MonLevel int,
    @ProbGroup1 real, @ProbGroup2 real, @ProbGroup3 real,
    @ProbGroup4 real, @ProbGroup5 real, @ProbGroup6 real,
    @ProbGroup7 real=0, @ProbGroup8 real=0, @ProbGroup9 real=0, @ProbGroup10 real=0,
    @ProbGroup11 real=0, @ProbGroup12 real=0, @ProbGroup13 real=0, @ProbGroup14 real=0
AS
BEGIN
    -- The GameServer map accepts one row per level. Keep this an insert-only operation.
    INSERT dbo._RefDropClassSel_Cure
        (MonLevel, ProbGroup1, ProbGroup2, ProbGroup3, ProbGroup4, ProbGroup5, ProbGroup6,
         ProbGroup7, ProbGroup8, ProbGroup9, ProbGroup10, ProbGroup11, ProbGroup12, ProbGroup13, ProbGroup14)
    SELECT @MonLevel, @ProbGroup1, @ProbGroup2, @ProbGroup3, @ProbGroup4, @ProbGroup5, @ProbGroup6,
           @ProbGroup7, @ProbGroup8, @ProbGroup9, @ProbGroup10, @ProbGroup11, @ProbGroup12, @ProbGroup13, @ProbGroup14
    WHERE NOT EXISTS (SELECT 1 FROM dbo._RefDropClassSel_Cure WITH(UPDLOCK,HOLDLOCK)
                      WHERE MonLevel=@MonLevel);
    IF @@ROWCOUNT=0 THROW 51801,'Cure drop level already exists',1;
END;

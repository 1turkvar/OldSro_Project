DECLARE @code varchar(129), @expected int, @actual int, @checked int=0;
DECLARE tabs CURSOR LOCAL FAST_FORWARD FOR
    SELECT CodeName128, ID FROM dbo._RefShopTab ORDER BY ID;
OPEN tabs;
FETCH NEXT FROM tabs INTO @code, @expected;
WHILE @@FETCH_STATUS=0
BEGIN
    EXEC @actual=dbo._FindRefShopTab @code;
    IF @actual IS NULL OR @actual<>@expected OR @actual<=0
        THROW 51100,'Shop tab lookup mismatch',1;
    SET @checked+=1;
    FETCH NEXT FROM tabs INTO @code, @expected;
END;
CLOSE tabs;
DEALLOCATE tabs;
IF @checked=0 THROW 51101,'No shop tabs to check',1;
EXEC @actual=dbo._FindRefShopTab NULL;
IF @actual<>0 THROW 51102,'NULL lookup',1;
EXEC @actual=dbo._FindRefShopTab '   ';
IF @actual<>0 THROW 51103,'Blank lookup',1;
SET @code=CONVERT(varchar(36),NEWID());
EXEC @actual=dbo._FindRefShopTab @code;
IF @actual<>0 THROW 51104,'Missing lookup',1;
SELECT @checked AS VerifiedTabs;

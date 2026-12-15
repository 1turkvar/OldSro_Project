ALTER PROCEDURE dbo._FindRefShopTab
    @ShopCodeName varchar(129)
AS
BEGIN
    SET NOCOUNT ON;
    DECLARE @tab_id int = 0;
    IF NULLIF(LTRIM(RTRIM(@ShopCodeName)), '') IS NULL RETURN 0;

    -- Legacy callers pass no country. Never choose an arbitrary match.
    SELECT @tab_id = CASE WHEN COUNT_BIG(*) = 1 AND MIN(ID) > 0 THEN MIN(ID) ELSE 0 END
    FROM dbo._RefShopTab
    WHERE CodeName128 = @ShopCodeName;
    RETURN @tab_id;
END;

-- SRO_VT_ACCOUNT. Preserve the eight positional and named parameters.
CREATE OR ALTER PROCEDURE dbo._ConsumeSilkByGameServer
    @JID int, @Silk_Offset_Own int OUTPUT, @Silk_Offset_Gift int OUTPUT,
    @Mileage_Offset int OUTPUT, @ShardID int, @CharID int, @PackageItemID int, @IP int
AS
BEGIN
    SET NOCOUNT ON;
    SET XACT_ABORT ON;
    IF ISNULL(@JID,0)<=0 RETURN -3000;
    IF ISNULL(@Silk_Offset_Own,-1)<0 OR ISNULL(@Silk_Offset_Gift,-1)<0 OR ISNULL(@Mileage_Offset,-1)<0 RETURN -3001;
    IF @Silk_Offset_Own=0 AND @Silk_Offset_Gift=0 AND @Mileage_Offset=0 RETURN -3002;
    DECLARE @outer int=@@TRANCOUNT, @own int, @gift int, @point int, @error int=0;
    BEGIN TRY
        IF @outer=0 BEGIN TRANSACTION;
        SELECT @own=silk_own,@gift=silk_gift,@point=silk_point
        FROM dbo.SK_Silk WITH (UPDLOCK,HOLDLOCK) WHERE JID=@JID;
        IF @@ROWCOUNT<>1 SET @error=CASE WHEN @Silk_Offset_Own>0 THEN -4000 ELSE -4200 END;
        ELSE IF @own<@Silk_Offset_Own SET @error=-4001;
        ELSE IF @gift<@Silk_Offset_Gift SET @error=-5002;
        ELSE IF @point<@Mileage_Offset SET @error=-6002;
        IF @error<>0
        BEGIN
            IF @outer=0 ROLLBACK TRANSACTION;
            RETURN @error;
        END;
        UPDATE dbo.SK_Silk SET silk_own=@own-@Silk_Offset_Own,
            silk_gift=@gift-@Silk_Offset_Gift,silk_point=@point-@Mileage_Offset WHERE JID=@JID;
        IF @@ROWCOUNT<>1 THROW 51601,'Silk account changed',1;
        INSERT dbo.SK_PackageItemSaleLog(JID,ShardID,CharID,PackageItemID,Silk_Own,Silk_Gift,Silk_Point,IP,RegDate)
        VALUES(@JID,@ShardID,@CharID,@PackageItemID,@Silk_Offset_Own,@Silk_Offset_Gift,@Mileage_Offset,@IP,GETDATE());
        IF @@ROWCOUNT<>1 THROW 51602,'Silk sale log failed',1;
        IF @outer=0 COMMIT TRANSACTION;
        SELECT @Silk_Offset_Own=@own-@Silk_Offset_Own,@Silk_Offset_Gift=@gift-@Silk_Offset_Gift,@Mileage_Offset=@point-@Mileage_Offset;
        RETURN 1;
    END TRY
    BEGIN CATCH
        IF @outer=0 AND XACT_STATE()<>0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

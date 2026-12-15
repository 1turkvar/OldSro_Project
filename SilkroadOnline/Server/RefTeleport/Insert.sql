ALTER PROCEDURE dbo._InsertRefTeleport
    @Service int,
    @CodeName128 varchar(129),
    @GenWorldCodeName varchar(129),
    @AssocObjCodeName varchar(129),
    @ZoneName128 varchar(129),
    @GenRegionID int,
    @GenPos_X smallint,
    @GenPos_Y smallint,
    @GenPos_Z smallint,
    @GenAreaRadius smallint,
    @CanBeResurrectPos tinyint,
    @CanGotoResurrectPos tinyint,
    @BindInteractionMask tinyint,
    @FixedService tinyint=NULL
AS
BEGIN
    SET NOCOUNT ON;
    DECLARE @world smallint,@obj int=0,@id int,@depth int=@@TRANCOUNT;
    IF NULLIF(LTRIM(RTRIM(@CodeName128)),'') IS NULL
        OR NULLIF(LTRIM(RTRIM(@AssocObjCodeName)),'') IS NULL
        THROW 52001,'Missing teleport or object code',1;
    -- The server reads a WORD while SQL stores a signed smallint.
    IF @GenRegionID IS NULL OR @GenRegionID NOT BETWEEN -32768 AND 65535
        THROW 52002,'Region outside 16-bit range',1;
    IF @GenRegionID>32767 SET @GenRegionID-=65536;

    IF @depth=0 BEGIN TRANSACTION;
    ELSE SAVE TRANSACTION WriteTeleport;
    BEGIN TRY
        SELECT @world=ID FROM dbo._RefGame_World WITH(HOLDLOCK)
        WHERE WorldCodeName128=@GenWorldCodeName;
        IF @@ROWCOUNT<>1 OR ISNULL(@world,0)<1 THROW 52003,'Missing or ambiguous world',1;

        IF @AssocObjCodeName='xxx' SET @AssocObjCodeName='xxx';
        ELSE
        BEGIN
            SELECT @obj=ID,@AssocObjCodeName=CodeName128 FROM dbo._RefObjCommon WITH(HOLDLOCK)
            WHERE CodeName128=@AssocObjCodeName;
            IF @@ROWCOUNT<>1 OR ISNULL(@obj,0)<1 THROW 52004,'Missing or ambiguous associated object',1;
        END;

        SELECT @id=ID FROM dbo._RefTeleport WITH(UPDLOCK,HOLDLOCK)
        WHERE CodeName128=@CodeName128;
        IF @@ROWCOUNT>1 THROW 52005,'Duplicate teleport code',1;
        -- Only active teleports populate the per-object pTeleport pointer.
        IF @obj<>0 AND @Service<>0 AND EXISTS(
            SELECT 1 FROM dbo._RefTeleport WITH(UPDLOCK,HOLDLOCK)
            WHERE Service<>0 AND AssocRefObjID=@obj AND (@id IS NULL OR ID<>@id))
            THROW 52006,'Object already assigned to another active teleport',1;

        IF @id IS NULL
            INSERT dbo._RefTeleport
                (Service,CodeName128,AssocRefObjCodeName128,AssocRefObjID,ZoneName128,
                 GenRegionID,GenPos_X,GenPos_Y,GenPos_Z,GenAreaRadius,CanBeResurrectPos,
                 CanGotoResurrectPos,GenWorldID,BindInteractionMask,FixedService)
            VALUES
                (@Service,@CodeName128,@AssocObjCodeName,@obj,@ZoneName128,
                 @GenRegionID,@GenPos_X,@GenPos_Y,@GenPos_Z,@GenAreaRadius,@CanBeResurrectPos,
                 @CanGotoResurrectPos,@world,@BindInteractionMask,ISNULL(@FixedService,0));
        ELSE
            UPDATE dbo._RefTeleport
            SET Service=@Service,AssocRefObjCodeName128=@AssocObjCodeName,AssocRefObjID=@obj,
                ZoneName128=@ZoneName128,GenRegionID=@GenRegionID,
                GenPos_X=@GenPos_X,GenPos_Y=@GenPos_Y,GenPos_Z=@GenPos_Z,GenAreaRadius=@GenAreaRadius,
                CanBeResurrectPos=@CanBeResurrectPos,CanGotoResurrectPos=@CanGotoResurrectPos,
                GenWorldID=@world,BindInteractionMask=@BindInteractionMask,
                FixedService=ISNULL(@FixedService,FixedService)
            WHERE ID=@id;
        IF @depth=0 COMMIT TRANSACTION;
        RETURN 0;
    END TRY
    BEGIN CATCH
        IF @depth=0 AND XACT_STATE()<>0 ROLLBACK TRANSACTION;
        ELSE IF @depth>0 AND XACT_STATE()=1 ROLLBACK TRANSACTION WriteTeleport;
        THROW;
    END CATCH;
END;

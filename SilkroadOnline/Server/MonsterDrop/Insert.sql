ALTER PROCEDURE dbo._InsertRefMonster_AssignedItemDrop
    @Service tinyint, @MonsterCodeName varchar(128), @ItemCodeName varchar(128),
    @DropGroupType varchar(128), @OptLevel tinyint, @DropAmountMin tinyint, @DropAmountMax tinyint, @DropRatio real,
    @MagicOptionCodeName1 varchar(129), @MagicOptionLevel1 tinyint, @MagicOptionValue1 int,
    @MagicOptionCodeName2 varchar(129), @MagicOptionLevel2 tinyint, @MagicOptionValue2 int,
    @MagicOptionCodeName3 varchar(129), @MagicOptionLevel3 tinyint, @MagicOptionValue3 int,
    @MagicOptionCodeName4 varchar(129), @MagicOptionLevel4 tinyint, @MagicOptionValue4 int,
    @MagicOptionCodeName5 varchar(129), @MagicOptionLevel5 tinyint, @MagicOptionValue5 int,
    @MagicOptionCodeName6 varchar(129), @MagicOptionLevel6 tinyint, @MagicOptionValue6 int,
    @MagicOptionCodeName7 varchar(129), @MagicOptionLevel7 tinyint, @MagicOptionValue7 int,
    @MagicOptionCodeName8 varchar(129), @MagicOptionLevel8 tinyint, @MagicOptionValue8 int,
    @MagicOptionCodeName9 varchar(129), @MagicOptionLevel9 tinyint, @MagicOptionValue9 int
AS
BEGIN
    SET NOCOUNT ON;
    DECLARE @monster int,@item int,@depth int=@@TRANCOUNT;
    SELECT @monster=ID FROM dbo._RefObjCommon
    WHERE CodeName128=@MonsterCodeName AND Service<>0 AND TypeID1=1 AND TypeID2=2 AND TypeID3=1;
    IF @@ROWCOUNT<>1 OR ISNULL(@monster,0)<1 RETURN -1;
    SELECT @item=ID FROM dbo._RefObjCommon
    WHERE CodeName128=@ItemCodeName AND Service<>0 AND TypeID1=3;
    IF @@ROWCOUNT<>1 OR ISNULL(@item,0)<1 RETURN -2;

    DECLARE @opts TABLE (slot tinyint PRIMARY KEY, opt smallint);
    INSERT @opts(slot,opt)
    SELECT v.slot,MIN(m.ID)
    FROM (VALUES
        (1,@MagicOptionCodeName1,@MagicOptionLevel1),
        (2,@MagicOptionCodeName2,@MagicOptionLevel2),
        (3,@MagicOptionCodeName3,@MagicOptionLevel3),
        (4,@MagicOptionCodeName4,@MagicOptionLevel4),
        (5,@MagicOptionCodeName5,@MagicOptionLevel5),
        (6,@MagicOptionCodeName6,@MagicOptionLevel6),
        (7,@MagicOptionCodeName7,@MagicOptionLevel7),
        (8,@MagicOptionCodeName8,@MagicOptionLevel8),
        (9,@MagicOptionCodeName9,@MagicOptionLevel9)
    ) v(slot,code,lvl)
    LEFT JOIN dbo._RefMagicOpt m ON v.code<>'xxx' AND m.MOptName128=v.code AND m.MLevel=v.lvl
    GROUP BY v.slot,v.code
    HAVING v.code='xxx' OR (COUNT(m.ID)=1 AND MIN(m.ID) BETWEEN 1 AND 32767);
    IF @@ROWCOUNT<>9 RETURN -3;
    IF ISNULL(@Service,0)<>1 RETURN 0;

    DECLARE @o1 smallint,@o2 smallint,@o3 smallint,@o4 smallint,@o5 smallint,@o6 smallint,@o7 smallint,@o8 smallint,@o9 smallint;
    SELECT
        @o1=MAX(CASE WHEN slot=1 THEN opt END),
        @o2=MAX(CASE WHEN slot=2 THEN opt END),
        @o3=MAX(CASE WHEN slot=3 THEN opt END),
        @o4=MAX(CASE WHEN slot=4 THEN opt END),
        @o5=MAX(CASE WHEN slot=5 THEN opt END),
        @o6=MAX(CASE WHEN slot=6 THEN opt END),
        @o7=MAX(CASE WHEN slot=7 THEN opt END),
        @o8=MAX(CASE WHEN slot=8 THEN opt END),
        @o9=MAX(CASE WHEN slot=9 THEN opt END)
    FROM @opts;

    -- The original _InsertRefChar passes 11 but this table uses group 0.
    IF @depth=0 BEGIN TRANSACTION;
    ELSE SAVE TRANSACTION AssignedDrop;
    BEGIN TRY
        DECLARE @matches int;
        SELECT @matches=COUNT(*) FROM dbo._RefMonster_AssignedItemDrop WITH(UPDLOCK,HOLDLOCK)
        WHERE RefMonsterID=@monster AND RefItemID=@item;
        IF @matches>1 THROW 51901,'Ambiguous assigned drop',1;
        IF @matches=1
            UPDATE dbo._RefMonster_AssignedItemDrop
            SET DropGroupType=0, OptLevel=@OptLevel, DropAmountMin=@DropAmountMin,
                DropAmountMax=@DropAmountMax, DropRatio=@DropRatio,
                RefMagicOptionID1=@o1, CustomValue1=@MagicOptionValue1,
                RefMagicOptionID2=@o2, CustomValue2=@MagicOptionValue2,
                RefMagicOptionID3=@o3, CustomValue3=@MagicOptionValue3,
                RefMagicOptionID4=@o4, CustomValue4=@MagicOptionValue4,
                RefMagicOptionID5=@o5, CustomValue5=@MagicOptionValue5,
                RefMagicOptionID6=@o6, CustomValue6=@MagicOptionValue6,
                RefMagicOptionID7=@o7, CustomValue7=@MagicOptionValue7,
                RefMagicOptionID8=@o8, CustomValue8=@MagicOptionValue8,
                RefMagicOptionID9=@o9, CustomValue9=@MagicOptionValue9
            WHERE RefMonsterID=@monster AND RefItemID=@item;
        ELSE
            INSERT dbo._RefMonster_AssignedItemDrop
                (RefMonsterID,RefItemID,DropGroupType,OptLevel,DropAmountMin,DropAmountMax,DropRatio,
                 RefMagicOptionID1,CustomValue1,
                 RefMagicOptionID2,CustomValue2,
                 RefMagicOptionID3,CustomValue3,
                 RefMagicOptionID4,CustomValue4,
                 RefMagicOptionID5,CustomValue5,
                 RefMagicOptionID6,CustomValue6,
                 RefMagicOptionID7,CustomValue7,
                 RefMagicOptionID8,CustomValue8,
                 RefMagicOptionID9,CustomValue9,
                 RentCodeName)
            VALUES
                (@monster,@item,0,@OptLevel,@DropAmountMin,@DropAmountMax,@DropRatio,
                 @o1,@MagicOptionValue1,
                 @o2,@MagicOptionValue2,
                 @o3,@MagicOptionValue3,
                 @o4,@MagicOptionValue4,
                 @o5,@MagicOptionValue5,
                 @o6,@MagicOptionValue6,
                 @o7,@MagicOptionValue7,
                 @o8,@MagicOptionValue8,
                 @o9,@MagicOptionValue9,
                 'xxx');
        IF @depth=0 COMMIT TRANSACTION;
        RETURN 0;
    END TRY
    BEGIN CATCH
        IF @depth=0 AND XACT_STATE()<>0 ROLLBACK TRANSACTION;
        ELSE IF @depth>0 AND XACT_STATE()=1 ROLLBACK TRANSACTION AssignedDrop;
        IF XACT_STATE()=-1 THROW;
        RETURN -4;
    END CATCH;
END;

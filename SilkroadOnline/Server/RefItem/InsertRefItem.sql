ALTER PROCEDURE dbo._InsertRefItem
    @Service int, @CodeName128 varchar(129), @ObjName128 varchar(129),
    @OrgObjCodeName128 varchar(129), @NameStrID128 varchar(129), @DescStrID128 varchar(129),
    @CashItem tinyint, @Bionic tinyint, @TypeID1 int,
    @TypeID2 int, @TypeID3 int, @TypeID4 int,
    @DecayTime int, @Country tinyint, @Rarity tinyint,
    @CanTrade tinyint, @CanSell tinyint, @CanBuy tinyint,
    @CanBorrow tinyint, @CanDrop tinyint, @CanPick tinyint,
    @CanRepair tinyint, @CanRevive tinyint, @CanUse tinyint,
    @CanThrow tinyint, @Price int, @CostRepair int,
    @CostRevive int, @CostBorrow int, @KeepingFee int,
    @SellPrice int, @ReqLevelType1 int, @ReqLevel1 tinyint,
    @ReqLevelType2 int, @ReqLevel2 tinyint, @ReqLevelType3 int,
    @ReqLevel3 tinyint, @ReqLevelType4 int, @ReqLevel4 tinyint,
    @MaxContain int, @RegionID int, @Dir smallint,
    @OffsetX smallint, @OffsetY smallint, @OffsetZ smallint,
    @Speed1 smallint, @Speed2 smallint, @Scale int,
    @BCHeight smallint, @BCRadius smallint, @EventName128 varchar(129),
    @AssocFileObj128 varchar(129), @AssocFileDrop128 varchar(129), @AssocFileIcon128 varchar(129),
    @AssocFile1_128 varchar(129), @AssocFile2_128 varchar(129), @MaxStack int,
    @ReqGender tinyint, @ReqStr int, @ReqInt int,
    @ItemClass tinyint, @SetID128 varchar(129), @Dur_L real,
    @Dur_U real, @PD_L real, @PD_U real,
    @PDInc real, @ER_L real, @ER_U real,
    @ERInc real, @PAR_L real, @PAR_U real,
    @PARInc real, @BR_L real, @BR_U real,
    @MD_L real, @MD_U real, @MDInc real,
    @MAR_L real, @MAR_U real, @MARInc real,
    @PDStr_L real, @PDStr_U real, @MDInt_L real,
    @MDInt_U real, @Quivered tinyint, @Ammo1_TID4 int,
    @Ammo2_TID4 int, @Ammo3_TID4 int, @Ammo4_TID4 int,
    @Ammo5_TID4 int, @SpeedClass int, @TwoHanded tinyint,
    @Range smallint, @PAttackMin_L real, @PAttackMin_U real,
    @PAttackMax_L real, @PAttackMax_U real, @PAttackInc real,
    @MAttackMin_L real, @MAttackMin_U real, @MAttackMax_L real,
    @MAttackMax_U real, @MAttackInc real, @PAStrMin_L real,
    @PAStrMin_U real, @PAStrMax_L real, @PAStrMax_U real,
    @MAInt_Min_L real, @MAInt_Min_U real, @MAInt_Max_L real,
    @MAInt_Max_U real, @HR_L real, @HR_U real,
    @HRInc real, @CHR_L real, @CHR_U real,
    @Param1 int, @Desc1_128 varchar(129), @Param2 int,
    @Desc2_128 varchar(129), @Param3 int, @Desc3_128 varchar(129),
    @Param4 int, @Desc4_128 varchar(129), @Param5 int,
    @Desc5_128 varchar(129), @Param6 int, @Desc6_128 varchar(129),
    -- Appended parameters: NULL preserves existing attributes on update.
    @Param7 int = NULL, @Desc7_128 varchar(129) = NULL,
    @Param8 int = NULL, @Desc8_128 varchar(129) = NULL,
    @Param9 int = NULL, @Desc9_128 varchar(129) = NULL,
    @Param10 int = NULL, @Desc10_128 varchar(129) = NULL,
    @Param11 int = NULL, @Desc11_128 varchar(129) = NULL,
    @Param12 int = NULL, @Desc12_128 varchar(129) = NULL,
    @Param13 int = NULL, @Desc13_128 varchar(129) = NULL,
    @Param14 int = NULL, @Desc14_128 varchar(129) = NULL,
    @Param15 int = NULL, @Desc15_128 varchar(129) = NULL,
    @Param16 int = NULL, @Desc16_128 varchar(129) = NULL,
    @Param17 int = NULL, @Desc17_128 varchar(129) = NULL,
    @Param18 int = NULL, @Desc18_128 varchar(129) = NULL,
    @Param19 int = NULL, @Desc19_128 varchar(129) = NULL,
    @Param20 int = NULL, @Desc20_128 varchar(129) = NULL,
    @MaxMagicOptCount tinyint = NULL, @ChildItemCount tinyint = NULL
AS
BEGIN
    SET NOCOUNT ON;
    IF ISNULL(@TypeID1,0)<>3 OR NULLIF(LTRIM(RTRIM(@CodeName128)),'') IS NULL
       OR @CodeName128='xxx' OR ISNULL(@EventName128,'xxx')<>'xxx'
        THROW 51401,'Expected an item code and a supported event marker',1;

    DECLARE @depth int=@@TRANCOUNT, @set_id int, @link int, @objectID int,
            @existingType int, @status int;
    SET @Desc1_128=RTRIM(@Desc1_128);
    SET @Desc2_128=RTRIM(@Desc2_128);
    SET @Desc3_128=RTRIM(@Desc3_128);
    SET @Desc4_128=RTRIM(@Desc4_128);
    SET @Desc5_128=RTRIM(@Desc5_128);
    SET @Desc6_128=RTRIM(@Desc6_128);
    IF @SpeedClass<0 SET @SpeedClass=0;
    IF @Ammo1_TID4<0 SET @Ammo1_TID4=0;
    IF @Ammo2_TID4<0 SET @Ammo2_TID4=0;
    IF @Ammo3_TID4<0 SET @Ammo3_TID4=0;
    IF @Ammo4_TID4<0 SET @Ammo4_TID4=0;
    IF @Ammo5_TID4<0 SET @Ammo5_TID4=0;

    IF @depth=0 BEGIN TRANSACTION;
    ELSE SAVE TRANSACTION WriteRefItem;
    BEGIN TRY
        IF NULLIF(LTRIM(RTRIM(@SetID128)),'') IS NOT NULL AND @SetID128 NOT IN ('xxx','0')
        BEGIN
            SELECT @set_id=ID FROM dbo._RefSetItemGroup WITH(HOLDLOCK)
            WHERE CodeName128=@SetID128 AND ID>0;
            IF @@ROWCOUNT<>1 THROW 51402,'Unknown or ambiguous item set',1;
        END;

        SELECT @objectID=ID, @link=Link, @existingType=TypeID1
        FROM dbo._RefObjCommon WITH(UPDLOCK,HOLDLOCK) WHERE CodeName128=@CodeName128;
        IF @@ROWCOUNT>1 THROW 51403,'Ambiguous object code',1;
        IF @objectID IS NOT NULL
        BEGIN
            IF @existingType<>3 OR ISNULL(@link,0)<=0 OR EXISTS
                (SELECT 1 FROM dbo._RefObjCommon WITH(HOLDLOCK)
                 WHERE TypeID1=3 AND Link=@link AND ID<>@objectID)
                THROW 51404,'Invalid or shared item link',1;
            UPDATE dbo._RefObjItem SET
                [MaxStack]=@MaxStack, [ReqGender]=@ReqGender,
                [ReqStr]=@ReqStr, [ReqInt]=@ReqInt,
                [ItemClass]=@ItemClass, [SetID]=ISNULL(@set_id,[SetID]),
                [Dur_L]=@Dur_L, [Dur_U]=@Dur_U,
                [PD_L]=@PD_L, [PD_U]=@PD_U,
                [PDInc]=@PDInc, [ER_L]=@ER_L,
                [ER_U]=@ER_U, [ERInc]=@ERInc,
                [PAR_L]=@PAR_L, [PAR_U]=@PAR_U,
                [PARInc]=@PARInc, [BR_L]=@BR_L,
                [BR_U]=@BR_U, [MD_L]=@MD_L,
                [MD_U]=@MD_U, [MDInc]=@MDInc,
                [MAR_L]=@MAR_L, [MAR_U]=@MAR_U,
                [MARInc]=@MARInc, [PDStr_L]=@PDStr_L,
                [PDStr_U]=@PDStr_U, [MDInt_L]=@MDInt_L,
                [MDInt_U]=@MDInt_U, [Quivered]=@Quivered,
                [Ammo1_TID4]=@Ammo1_TID4, [Ammo2_TID4]=@Ammo2_TID4,
                [Ammo3_TID4]=@Ammo3_TID4, [Ammo4_TID4]=@Ammo4_TID4,
                [Ammo5_TID4]=@Ammo5_TID4, [SpeedClass]=@SpeedClass,
                [TwoHanded]=@TwoHanded, [Range]=@Range,
                [PAttackMin_L]=@PAttackMin_L, [PAttackMin_U]=@PAttackMin_U,
                [PAttackMax_L]=@PAttackMax_L, [PAttackMax_U]=@PAttackMax_U,
                [PAttackInc]=@PAttackInc, [MAttackMin_L]=@MAttackMin_L,
                [MAttackMin_U]=@MAttackMin_U, [MAttackMax_L]=@MAttackMax_L,
                [MAttackMax_U]=@MAttackMax_U, [MAttackInc]=@MAttackInc,
                [PAStrMin_L]=@PAStrMin_L, [PAStrMin_U]=@PAStrMin_U,
                [PAStrMax_L]=@PAStrMax_L, [PAStrMax_U]=@PAStrMax_U,
                [MAInt_Min_L]=@MAInt_Min_L, [MAInt_Min_U]=@MAInt_Min_U,
                [MAInt_Max_L]=@MAInt_Max_L, [MAInt_Max_U]=@MAInt_Max_U,
                [HR_L]=@HR_L, [HR_U]=@HR_U,
                [HRInc]=@HRInc, [CHR_L]=@CHR_L,
                [CHR_U]=@CHR_U, [Param1]=@Param1,
                [Desc1_128]=@Desc1_128, [Param2]=@Param2,
                [Desc2_128]=@Desc2_128, [Param3]=@Param3,
                [Desc3_128]=@Desc3_128, [Param4]=@Param4,
                [Desc4_128]=@Desc4_128, [Param5]=@Param5,
                [Desc5_128]=@Desc5_128, [Param6]=@Param6,
                [Desc6_128]=@Desc6_128, [Param7]=ISNULL(@Param7,[Param7]),
                [Desc7_128]=ISNULL(@Desc7_128,[Desc7_128]), [Param8]=ISNULL(@Param8,[Param8]),
                [Desc8_128]=ISNULL(@Desc8_128,[Desc8_128]), [Param9]=ISNULL(@Param9,[Param9]),
                [Desc9_128]=ISNULL(@Desc9_128,[Desc9_128]), [Param10]=ISNULL(@Param10,[Param10]),
                [Desc10_128]=ISNULL(@Desc10_128,[Desc10_128]), [Param11]=ISNULL(@Param11,[Param11]),
                [Desc11_128]=ISNULL(@Desc11_128,[Desc11_128]), [Param12]=ISNULL(@Param12,[Param12]),
                [Desc12_128]=ISNULL(@Desc12_128,[Desc12_128]), [Param13]=ISNULL(@Param13,[Param13]),
                [Desc13_128]=ISNULL(@Desc13_128,[Desc13_128]), [Param14]=ISNULL(@Param14,[Param14]),
                [Desc14_128]=ISNULL(@Desc14_128,[Desc14_128]), [Param15]=ISNULL(@Param15,[Param15]),
                [Desc15_128]=ISNULL(@Desc15_128,[Desc15_128]), [Param16]=ISNULL(@Param16,[Param16]),
                [Desc16_128]=ISNULL(@Desc16_128,[Desc16_128]), [Param17]=ISNULL(@Param17,[Param17]),
                [Desc17_128]=ISNULL(@Desc17_128,[Desc17_128]), [Param18]=ISNULL(@Param18,[Param18]),
                [Desc18_128]=ISNULL(@Desc18_128,[Desc18_128]), [Param19]=ISNULL(@Param19,[Param19]),
                [Desc19_128]=ISNULL(@Desc19_128,[Desc19_128]), [Param20]=ISNULL(@Param20,[Param20]),
                [Desc20_128]=ISNULL(@Desc20_128,[Desc20_128]), [MaxMagicOptCount]=ISNULL(@MaxMagicOptCount,[MaxMagicOptCount]),
                [ChildItemCount]=ISNULL(@ChildItemCount,[ChildItemCount])
            WHERE ID=@link;
            IF @@ROWCOUNT<>1 THROW 51405,'Missing item detail',1;
        END
        ELSE
        BEGIN
            INSERT dbo._RefObjItem (
                [MaxStack], [ReqGender], [ReqStr], [ReqInt], [ItemClass], [SetID],
                [Dur_L], [Dur_U], [PD_L], [PD_U], [PDInc], [ER_L],
                [ER_U], [ERInc], [PAR_L], [PAR_U], [PARInc], [BR_L],
                [BR_U], [MD_L], [MD_U], [MDInc], [MAR_L], [MAR_U],
                [MARInc], [PDStr_L], [PDStr_U], [MDInt_L], [MDInt_U], [Quivered],
                [Ammo1_TID4], [Ammo2_TID4], [Ammo3_TID4], [Ammo4_TID4], [Ammo5_TID4], [SpeedClass],
                [TwoHanded], [Range], [PAttackMin_L], [PAttackMin_U], [PAttackMax_L], [PAttackMax_U],
                [PAttackInc], [MAttackMin_L], [MAttackMin_U], [MAttackMax_L], [MAttackMax_U], [MAttackInc],
                [PAStrMin_L], [PAStrMin_U], [PAStrMax_L], [PAStrMax_U], [MAInt_Min_L], [MAInt_Min_U],
                [MAInt_Max_L], [MAInt_Max_U], [HR_L], [HR_U], [HRInc], [CHR_L],
                [CHR_U], [Param1], [Desc1_128], [Param2], [Desc2_128], [Param3],
                [Desc3_128], [Param4], [Desc4_128], [Param5], [Desc5_128], [Param6],
                [Desc6_128], [Param7], [Desc7_128], [Param8], [Desc8_128], [Param9],
                [Desc9_128], [Param10], [Desc10_128], [Param11], [Desc11_128], [Param12],
                [Desc12_128], [Param13], [Desc13_128], [Param14], [Desc14_128], [Param15],
                [Desc15_128], [Param16], [Desc16_128], [Param17], [Desc17_128], [Param18],
                [Desc18_128], [Param19], [Desc19_128], [Param20], [Desc20_128], [MaxMagicOptCount],
                [ChildItemCount], [Link]
            ) VALUES (
                @MaxStack, @ReqGender, @ReqStr, @ReqInt, @ItemClass,
                ISNULL(@set_id,0), @Dur_L, @Dur_U, @PD_L, @PD_U,
                @PDInc, @ER_L, @ER_U, @ERInc, @PAR_L,
                @PAR_U, @PARInc, @BR_L, @BR_U, @MD_L,
                @MD_U, @MDInc, @MAR_L, @MAR_U, @MARInc,
                @PDStr_L, @PDStr_U, @MDInt_L, @MDInt_U, @Quivered,
                @Ammo1_TID4, @Ammo2_TID4, @Ammo3_TID4, @Ammo4_TID4, @Ammo5_TID4,
                @SpeedClass, @TwoHanded, @Range, @PAttackMin_L, @PAttackMin_U,
                @PAttackMax_L, @PAttackMax_U, @PAttackInc, @MAttackMin_L, @MAttackMin_U,
                @MAttackMax_L, @MAttackMax_U, @MAttackInc, @PAStrMin_L, @PAStrMin_U,
                @PAStrMax_L, @PAStrMax_U, @MAInt_Min_L, @MAInt_Min_U, @MAInt_Max_L,
                @MAInt_Max_U, @HR_L, @HR_U, @HRInc, @CHR_L,
                @CHR_U, @Param1, @Desc1_128, @Param2, @Desc2_128,
                @Param3, @Desc3_128, @Param4, @Desc4_128, @Param5,
                @Desc5_128, @Param6, @Desc6_128, ISNULL(@Param7,-1), ISNULL(@Desc7_128,'xxx'),
                ISNULL(@Param8,-1), ISNULL(@Desc8_128,'xxx'), ISNULL(@Param9,-1), ISNULL(@Desc9_128,'xxx'), ISNULL(@Param10,-1),
                ISNULL(@Desc10_128,'xxx'), ISNULL(@Param11,-1), ISNULL(@Desc11_128,'xxx'), ISNULL(@Param12,-1), ISNULL(@Desc12_128,'xxx'),
                ISNULL(@Param13,-1), ISNULL(@Desc13_128,'xxx'), ISNULL(@Param14,-1), ISNULL(@Desc14_128,'xxx'), ISNULL(@Param15,-1),
                ISNULL(@Desc15_128,'xxx'), ISNULL(@Param16,-1), ISNULL(@Desc16_128,'xxx'), ISNULL(@Param17,-1), ISNULL(@Desc17_128,'xxx'),
                ISNULL(@Param18,-1), ISNULL(@Desc18_128,'xxx'), ISNULL(@Param19,-1), ISNULL(@Desc19_128,'xxx'), ISNULL(@Param20,-1),
                ISNULL(@Desc20_128,'xxx'), ISNULL(@MaxMagicOptCount,0), ISNULL(@ChildItemCount,0), 0
            );
            SET @link=CONVERT(int,SCOPE_IDENTITY());
            IF ISNULL(@link,0)<=0 THROW 51406,'Missing item identity',1;
        END;

        EXEC @status=dbo._InsertRefObjCommon
            @Service, @CodeName128, @ObjName128, @OrgObjCodeName128, @NameStrID128,
            @DescStrID128, @CashItem, @Bionic, @TypeID1, @TypeID2,
            @TypeID3, @TypeID4, @DecayTime, @Country, @Rarity,
            @CanTrade, @CanSell, @CanBuy, @CanBorrow, @CanDrop,
            @CanPick, @CanRepair, @CanRevive, @CanUse, @CanThrow,
            @Price, @CostRepair, @CostRevive, @CostBorrow, @KeepingFee,
            @SellPrice, @ReqLevelType1, @ReqLevel1, @ReqLevelType2, @ReqLevel2,
            @ReqLevelType3, @ReqLevel3, @ReqLevelType4, @ReqLevel4, @MaxContain,
            @RegionID, @Dir, @OffsetX, @OffsetY, @OffsetZ,
            @Speed1, @Speed2, @Scale, @BCHeight, @BCRadius,
            @EventName128, @AssocFileObj128, @AssocFileDrop128, @AssocFileIcon128, @AssocFile1_128,
            @AssocFile2_128, @link;
        IF ISNULL(@status,-1)<>0 OR NOT EXISTS
            (SELECT 1 FROM dbo._RefObjCommon WHERE CodeName128=@CodeName128
             AND TypeID1=3 AND Link=@link AND (@objectID IS NULL OR ID=@objectID))
            THROW 51407,'Common object write failed',1;
        IF @depth=0 COMMIT TRANSACTION;
        RETURN 0;
    END TRY
    BEGIN CATCH
        IF @depth=0 AND XACT_STATE()<>0 ROLLBACK TRANSACTION;
        ELSE IF @depth>0 AND XACT_STATE()=1
        BEGIN
            ROLLBACK TRANSACTION WriteRefItem;
            -- A failed _InsertRefObjCommon can leave its nested BEGIN outstanding.
            -- Savepoint rollback restores data but does not decrement @@TRANCOUNT.
            -- The caller still owns at least one level, so this cannot commit its work.
            IF @@TRANCOUNT=@depth+1 COMMIT TRANSACTION;
        END;
        THROW;
    END CATCH;
END;

-- The fixture reads a real potion as a template and writes only to the test schema.
CREATE PROCEDURE $(Test).RunItem
    @code varchar(129), @stack int, @modern bit=0, @set varchar(129)='xxx',
    @kind int=3, @event varchar(129)='xxx'
AS
BEGIN
    DECLARE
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
    @Desc5_128 varchar(129), @Param6 int, @Desc6_128 varchar(129);
    SELECT
    @Service=c.[Service], @CodeName128=@code,
    @ObjName128=c.[ObjName128], @OrgObjCodeName128=c.[OrgObjCodeName128],
    @NameStrID128=c.[NameStrID128], @DescStrID128=c.[DescStrID128],
    @CashItem=c.[CashItem], @Bionic=c.[Bionic],
    @TypeID1=@kind, @TypeID2=c.[TypeID2],
    @TypeID3=c.[TypeID3], @TypeID4=c.[TypeID4],
    @DecayTime=c.[DecayTime], @Country=c.[Country],
    @Rarity=c.[Rarity], @CanTrade=c.[CanTrade],
    @CanSell=c.[CanSell], @CanBuy=c.[CanBuy],
    @CanBorrow=c.[CanBorrow], @CanDrop=c.[CanDrop],
    @CanPick=c.[CanPick], @CanRepair=c.[CanRepair],
    @CanRevive=c.[CanRevive], @CanUse=c.[CanUse],
    @CanThrow=c.[CanThrow], @Price=c.[Price],
    @CostRepair=c.[CostRepair], @CostRevive=c.[CostRevive],
    @CostBorrow=c.[CostBorrow], @KeepingFee=c.[KeepingFee],
    @SellPrice=c.[SellPrice], @ReqLevelType1=c.[ReqLevelType1],
    @ReqLevel1=c.[ReqLevel1], @ReqLevelType2=c.[ReqLevelType2],
    @ReqLevel2=c.[ReqLevel2], @ReqLevelType3=c.[ReqLevelType3],
    @ReqLevel3=c.[ReqLevel3], @ReqLevelType4=c.[ReqLevelType4],
    @ReqLevel4=c.[ReqLevel4], @MaxContain=c.[MaxContain],
    @RegionID=c.[RegionID], @Dir=c.[Dir],
    @OffsetX=c.[OffsetX], @OffsetY=c.[OffsetY],
    @OffsetZ=c.[OffsetZ], @Speed1=c.[Speed1],
    @Speed2=c.[Speed2], @Scale=c.[Scale],
    @BCHeight=c.[BCHeight], @BCRadius=c.[BCRadius],
    @EventName128=@event, @AssocFileObj128=c.[AssocFileObj128],
    @AssocFileDrop128=c.[AssocFileDrop128], @AssocFileIcon128=c.[AssocFileIcon128],
    @AssocFile1_128=c.[AssocFile1_128], @AssocFile2_128=c.[AssocFile2_128],
    @MaxStack=@stack, @ReqGender=i.[ReqGender],
    @ReqStr=i.[ReqStr], @ReqInt=i.[ReqInt],
    @ItemClass=i.[ItemClass], @SetID128=@set,
    @Dur_L=i.[Dur_L], @Dur_U=i.[Dur_U],
    @PD_L=i.[PD_L], @PD_U=i.[PD_U],
    @PDInc=i.[PDInc], @ER_L=i.[ER_L],
    @ER_U=i.[ER_U], @ERInc=i.[ERInc],
    @PAR_L=i.[PAR_L], @PAR_U=i.[PAR_U],
    @PARInc=i.[PARInc], @BR_L=i.[BR_L],
    @BR_U=i.[BR_U], @MD_L=i.[MD_L],
    @MD_U=i.[MD_U], @MDInc=i.[MDInc],
    @MAR_L=i.[MAR_L], @MAR_U=i.[MAR_U],
    @MARInc=i.[MARInc], @PDStr_L=i.[PDStr_L],
    @PDStr_U=i.[PDStr_U], @MDInt_L=i.[MDInt_L],
    @MDInt_U=i.[MDInt_U], @Quivered=i.[Quivered],
    @Ammo1_TID4=i.[Ammo1_TID4], @Ammo2_TID4=i.[Ammo2_TID4],
    @Ammo3_TID4=i.[Ammo3_TID4], @Ammo4_TID4=i.[Ammo4_TID4],
    @Ammo5_TID4=i.[Ammo5_TID4], @SpeedClass=i.[SpeedClass],
    @TwoHanded=i.[TwoHanded], @Range=i.[Range],
    @PAttackMin_L=i.[PAttackMin_L], @PAttackMin_U=i.[PAttackMin_U],
    @PAttackMax_L=i.[PAttackMax_L], @PAttackMax_U=i.[PAttackMax_U],
    @PAttackInc=i.[PAttackInc], @MAttackMin_L=i.[MAttackMin_L],
    @MAttackMin_U=i.[MAttackMin_U], @MAttackMax_L=i.[MAttackMax_L],
    @MAttackMax_U=i.[MAttackMax_U], @MAttackInc=i.[MAttackInc],
    @PAStrMin_L=i.[PAStrMin_L], @PAStrMin_U=i.[PAStrMin_U],
    @PAStrMax_L=i.[PAStrMax_L], @PAStrMax_U=i.[PAStrMax_U],
    @MAInt_Min_L=i.[MAInt_Min_L], @MAInt_Min_U=i.[MAInt_Min_U],
    @MAInt_Max_L=i.[MAInt_Max_L], @MAInt_Max_U=i.[MAInt_Max_U],
    @HR_L=i.[HR_L], @HR_U=i.[HR_U],
    @HRInc=i.[HRInc], @CHR_L=i.[CHR_L],
    @CHR_U=i.[CHR_U], @Param1=i.[Param1],
    @Desc1_128=i.[Desc1_128], @Param2=i.[Param2],
    @Desc2_128=i.[Desc2_128], @Param3=i.[Param3],
    @Desc3_128=i.[Desc3_128], @Param4=i.[Param4],
    @Desc4_128=i.[Desc4_128], @Param5=i.[Param5],
    @Desc5_128=i.[Desc5_128], @Param6=i.[Param6],
    @Desc6_128=i.[Desc6_128]
    FROM dbo._RefObjCommon c JOIN dbo._RefObjItem i ON c.Link=i.ID
    WHERE c.CodeName128='ITEM_ETC_HP_POTION_01' AND c.TypeID1=3;
    IF @@ROWCOUNT<>1 THROW 51500,'Expected one template',1;
    DECLARE @rc int;
    IF @modern=0
        EXEC @rc=$(Test)._InsertRefItem
    @Service, @CodeName128, @ObjName128, @OrgObjCodeName128, @NameStrID128, @DescStrID128,
    @CashItem, @Bionic, @TypeID1, @TypeID2, @TypeID3, @TypeID4,
    @DecayTime, @Country, @Rarity, @CanTrade, @CanSell, @CanBuy,
    @CanBorrow, @CanDrop, @CanPick, @CanRepair, @CanRevive, @CanUse,
    @CanThrow, @Price, @CostRepair, @CostRevive, @CostBorrow, @KeepingFee,
    @SellPrice, @ReqLevelType1, @ReqLevel1, @ReqLevelType2, @ReqLevel2, @ReqLevelType3,
    @ReqLevel3, @ReqLevelType4, @ReqLevel4, @MaxContain, @RegionID, @Dir,
    @OffsetX, @OffsetY, @OffsetZ, @Speed1, @Speed2, @Scale,
    @BCHeight, @BCRadius, @EventName128, @AssocFileObj128, @AssocFileDrop128, @AssocFileIcon128,
    @AssocFile1_128, @AssocFile2_128, @MaxStack, @ReqGender, @ReqStr, @ReqInt,
    @ItemClass, @SetID128, @Dur_L, @Dur_U, @PD_L, @PD_U,
    @PDInc, @ER_L, @ER_U, @ERInc, @PAR_L, @PAR_U,
    @PARInc, @BR_L, @BR_U, @MD_L, @MD_U, @MDInc,
    @MAR_L, @MAR_U, @MARInc, @PDStr_L, @PDStr_U, @MDInt_L,
    @MDInt_U, @Quivered, @Ammo1_TID4, @Ammo2_TID4, @Ammo3_TID4, @Ammo4_TID4,
    @Ammo5_TID4, @SpeedClass, @TwoHanded, @Range, @PAttackMin_L, @PAttackMin_U,
    @PAttackMax_L, @PAttackMax_U, @PAttackInc, @MAttackMin_L, @MAttackMin_U, @MAttackMax_L,
    @MAttackMax_U, @MAttackInc, @PAStrMin_L, @PAStrMin_U, @PAStrMax_L, @PAStrMax_U,
    @MAInt_Min_L, @MAInt_Min_U, @MAInt_Max_L, @MAInt_Max_U, @HR_L, @HR_U,
    @HRInc, @CHR_L, @CHR_U, @Param1, @Desc1_128, @Param2,
    @Desc2_128, @Param3, @Desc3_128, @Param4, @Desc4_128, @Param5,
    @Desc5_128, @Param6, @Desc6_128;
    ELSE
        EXEC @rc=$(Test)._InsertRefItem
    @Service, @CodeName128, @ObjName128, @OrgObjCodeName128, @NameStrID128, @DescStrID128,
    @CashItem, @Bionic, @TypeID1, @TypeID2, @TypeID3, @TypeID4,
    @DecayTime, @Country, @Rarity, @CanTrade, @CanSell, @CanBuy,
    @CanBorrow, @CanDrop, @CanPick, @CanRepair, @CanRevive, @CanUse,
    @CanThrow, @Price, @CostRepair, @CostRevive, @CostBorrow, @KeepingFee,
    @SellPrice, @ReqLevelType1, @ReqLevel1, @ReqLevelType2, @ReqLevel2, @ReqLevelType3,
    @ReqLevel3, @ReqLevelType4, @ReqLevel4, @MaxContain, @RegionID, @Dir,
    @OffsetX, @OffsetY, @OffsetZ, @Speed1, @Speed2, @Scale,
    @BCHeight, @BCRadius, @EventName128, @AssocFileObj128, @AssocFileDrop128, @AssocFileIcon128,
    @AssocFile1_128, @AssocFile2_128, @MaxStack, @ReqGender, @ReqStr, @ReqInt,
    @ItemClass, @SetID128, @Dur_L, @Dur_U, @PD_L, @PD_U,
    @PDInc, @ER_L, @ER_U, @ERInc, @PAR_L, @PAR_U,
    @PARInc, @BR_L, @BR_U, @MD_L, @MD_U, @MDInc,
    @MAR_L, @MAR_U, @MARInc, @PDStr_L, @PDStr_U, @MDInt_L,
    @MDInt_U, @Quivered, @Ammo1_TID4, @Ammo2_TID4, @Ammo3_TID4, @Ammo4_TID4,
    @Ammo5_TID4, @SpeedClass, @TwoHanded, @Range, @PAttackMin_L, @PAttackMin_U,
    @PAttackMax_L, @PAttackMax_U, @PAttackInc, @MAttackMin_L, @MAttackMin_U, @MAttackMax_L,
    @MAttackMax_U, @MAttackInc, @PAStrMin_L, @PAStrMin_U, @PAStrMax_L, @PAStrMax_U,
    @MAInt_Min_L, @MAInt_Min_U, @MAInt_Max_L, @MAInt_Max_U, @HR_L, @HR_U,
    @HRInc, @CHR_L, @CHR_U, @Param1, @Desc1_128, @Param2,
    @Desc2_128, @Param3, @Desc3_128, @Param4, @Desc4_128, @Param5,
    @Desc5_128, @Param6, @Desc6_128,
    @Param7=1, @Desc7_128='text1', @Param8=3,
    @Desc8_128='text3', @Param9=5, @Desc9_128='text5',
    @Param10=7, @Desc10_128='text7', @Param11=9,
    @Desc11_128='text9', @Param12=11, @Desc12_128='text11',
    @Param13=13, @Desc13_128='text13', @Param14=15,
    @Desc14_128='text15', @Param15=17, @Desc15_128='text17',
    @Param16=19, @Desc16_128='text19', @Param17=21,
    @Desc17_128='text21', @Param18=23, @Desc18_128='text23',
    @Param19=25, @Desc19_128='text25', @Param20=27,
    @Desc20_128='text27', @MaxMagicOptCount=29, @ChildItemCount=30;
    IF @rc<>0 THROW 51501,'Procedure returned failure',1;
END;
GO
EXEC $(Test).RunItem 'TEST_ITEM',1000;
DECLARE @link int,@id int;
SELECT @id=ID,@link=Link FROM $(Test)._RefObjCommon WHERE CodeName128='TEST_ITEM';
IF @@ROWCOUNT<>1 OR @link IS NULL THROW 51502,'Common row missing',1;
IF NOT EXISTS(SELECT 1 FROM $(Test)._RefObjItem WHERE ID=@link AND
    [Param7]=-1 AND
    [Desc7_128]='xxx' AND
    [Param8]=-1 AND
    [Desc8_128]='xxx' AND
    [Param9]=-1 AND
    [Desc9_128]='xxx' AND
    [Param10]=-1 AND
    [Desc10_128]='xxx' AND
    [Param11]=-1 AND
    [Desc11_128]='xxx' AND
    [Param12]=-1 AND
    [Desc12_128]='xxx' AND
    [Param13]=-1 AND
    [Desc13_128]='xxx' AND
    [Param14]=-1 AND
    [Desc14_128]='xxx' AND
    [Param15]=-1 AND
    [Desc15_128]='xxx' AND
    [Param16]=-1 AND
    [Desc16_128]='xxx' AND
    [Param17]=-1 AND
    [Desc17_128]='xxx' AND
    [Param18]=-1 AND
    [Desc18_128]='xxx' AND
    [Param19]=-1 AND
    [Desc19_128]='xxx' AND
    [Param20]=-1 AND
    [Desc20_128]='xxx' AND
    [MaxMagicOptCount]=0 AND
    [ChildItemCount]=0 AND Link=0)
    THROW 51503,'Legacy defaults',1;
IF EXISTS(SELECT
    i.[MaxStack], i.[ReqGender], i.[ReqStr], i.[ReqInt], i.[ItemClass], i.[SetID],
    i.[Dur_L], i.[Dur_U], i.[PD_L], i.[PD_U], i.[PDInc], i.[ER_L],
    i.[ER_U], i.[ERInc], i.[PAR_L], i.[PAR_U], i.[PARInc], i.[BR_L],
    i.[BR_U], i.[MD_L], i.[MD_U], i.[MDInc], i.[MAR_L], i.[MAR_U],
    i.[MARInc], i.[PDStr_L], i.[PDStr_U], i.[MDInt_L], i.[MDInt_U], i.[Quivered],
    i.[Ammo1_TID4], i.[Ammo2_TID4], i.[Ammo3_TID4], i.[Ammo4_TID4], i.[Ammo5_TID4], i.[SpeedClass],
    i.[TwoHanded], i.[Range], i.[PAttackMin_L], i.[PAttackMin_U], i.[PAttackMax_L], i.[PAttackMax_U],
    i.[PAttackInc], i.[MAttackMin_L], i.[MAttackMin_U], i.[MAttackMax_L], i.[MAttackMax_U], i.[MAttackInc],
    i.[PAStrMin_L], i.[PAStrMin_U], i.[PAStrMax_L], i.[PAStrMax_U], i.[MAInt_Min_L], i.[MAInt_Min_U],
    i.[MAInt_Max_L], i.[MAInt_Max_U], i.[HR_L], i.[HR_U], i.[HRInc], i.[CHR_L],
    i.[CHR_U], i.[Param1], i.[Desc1_128], i.[Param2], i.[Desc2_128], i.[Param3],
    i.[Desc3_128], i.[Param4], i.[Desc4_128], i.[Param5], i.[Desc5_128], i.[Param6],
    i.[Desc6_128], i.[Param7], i.[Desc7_128], i.[Param8], i.[Desc8_128], i.[Param9],
    i.[Desc9_128], i.[Param10], i.[Desc10_128], i.[Param11], i.[Desc11_128], i.[Param12],
    i.[Desc12_128], i.[Param13], i.[Desc13_128], i.[Param14], i.[Desc14_128], i.[Param15],
    i.[Desc15_128], i.[Param16], i.[Desc16_128], i.[Param17], i.[Desc17_128], i.[Param18],
    i.[Desc18_128], i.[Param19], i.[Desc19_128], i.[Param20], i.[Desc20_128], i.[MaxMagicOptCount],
    i.[ChildItemCount], i.[Link]
    FROM dbo._RefObjItem i JOIN dbo._RefObjCommon c ON c.Link=i.ID WHERE c.CodeName128='ITEM_ETC_HP_POTION_01'
    EXCEPT SELECT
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
    FROM $(Test)._RefObjItem WHERE ID=@link)
    THROW 51504,'Template mismatch',1;
EXEC $(Test).RunItem 'TEST_ITEM',500,1,'ITEMSET_ROC_CH_M_RED_LIGHTNING';
EXEC $(Test).RunItem 'TEST_ITEM',750;
EXEC $(Test).RunItem 'TEST_ITEM',750;
IF NOT EXISTS(SELECT 1 FROM $(Test)._RefObjItem WHERE ID=@link AND MaxStack=750 AND SetID=1 AND
    [Param7]=1 AND
    [Desc7_128]='text1' AND
    [Param8]=3 AND
    [Desc8_128]='text3' AND
    [Param9]=5 AND
    [Desc9_128]='text5' AND
    [Param10]=7 AND
    [Desc10_128]='text7' AND
    [Param11]=9 AND
    [Desc11_128]='text9' AND
    [Param12]=11 AND
    [Desc12_128]='text11' AND
    [Param13]=13 AND
    [Desc13_128]='text13' AND
    [Param14]=15 AND
    [Desc14_128]='text15' AND
    [Param15]=17 AND
    [Desc15_128]='text17' AND
    [Param16]=19 AND
    [Desc16_128]='text19' AND
    [Param17]=21 AND
    [Desc17_128]='text21' AND
    [Param18]=23 AND
    [Desc18_128]='text23' AND
    [Param19]=25 AND
    [Desc19_128]='text25' AND
    [Param20]=27 AND
    [Desc20_128]='text27' AND
    [MaxMagicOptCount]=29 AND
    [ChildItemCount]=30)
    THROW 51505,'Legacy update overwrote extended values',1;
IF (SELECT COUNT(*) FROM $(Test)._RefObjItem)<>1 OR (SELECT COUNT(*) FROM $(Test)._RefObjCommon)<>1
    OR NOT EXISTS(SELECT 1 FROM $(Test)._RefObjCommon WHERE ID=@id AND Link=@link)
    THROW 51506,'Duplicate or changed identity',1;
EXEC $(Test).RunItem 'SECOND_ITEM',200,1;
IF NOT EXISTS(SELECT 1 FROM $(Test)._RefObjItem WHERE ID<>@link AND Param7=1 AND Desc20_128='text27'
    AND MaxMagicOptCount=29 AND ChildItemCount=30) THROW 51507,'Extended insert',1;
DECLARE @case int=1,@expected int,@caught int,@depth int=@@TRANCOUNT;
WHILE @case<=6
BEGIN
    SAVE TRANSACTION FixtureCase;
    SET @caught=0;
    IF @case=4 DELETE $(Test)._RefObjItem WHERE ID=@link;
    IF @case=5 UPDATE $(Test)._RefObjCommon SET Link=@link WHERE CodeName128='SECOND_ITEM';
    IF @case=6 UPDATE $(Test)._RefObjCommon SET TypeID1=1 WHERE ID=@id;
    SET @expected=CASE @case WHEN 1 THEN 51401 WHEN 2 THEN 51402 WHEN 3 THEN 51401
        WHEN 4 THEN 51405 ELSE 51404 END;
    BEGIN TRY
        IF @case=1 EXEC $(Test).RunItem 'TEST_ITEM',10,0,'xxx',1;
        IF @case=2 EXEC $(Test).RunItem 'TEST_ITEM',10,0,'BAD_SET';
        IF @case=3 EXEC $(Test).RunItem 'TEST_ITEM',10,0,'xxx',3,'BAD_EVENT';
        IF @case>=4 EXEC $(Test).RunItem 'TEST_ITEM',10;
    END TRY
    BEGIN CATCH
        IF ERROR_NUMBER()<>@expected THROW;
        SET @caught=1;
    END CATCH;
    IF @caught<>1 OR XACT_STATE()<>1 OR @@TRANCOUNT<>@depth THROW 51508,'Error handling',1;
    ROLLBACK TRANSACTION FixtureCase;
    SET @case+=1;
END;
GO
-- Exercise the real nested helper with a failing common-table constraint.
ALTER TABLE $(Test)._RefObjCommon ADD CHECK(CodeName128<>'BLOCKED_ITEM');
DECLARE @failed int=0;
BEGIN TRY
    EXEC $(Test).RunItem 'BLOCKED_ITEM',50;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>547 THROW;
    SET @failed=1;
END CATCH;
IF @failed<>1 OR (SELECT COUNT(*) FROM $(Test)._RefObjItem)<>2
    OR XACT_STATE()<>1 OR @@TRANCOUNT<>1
    THROW 51510,'Constraint rollback or transaction depth mismatch',1;
GO
-- Fail after the detail write, before common object persistence.
ALTER PROCEDURE $(Test)._InsertRefObjCommon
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
    @AssocFile1_128 varchar(129), @AssocFile2_128 varchar(129), @Link int
AS
BEGIN
    RETURN -1;
END;
GO
DECLARE @caught int=0;
BEGIN TRY
    EXEC $(Test).RunItem 'FAILED_ITEM',50;
END TRY
BEGIN CATCH
    IF ERROR_NUMBER()<>51407 THROW;
    SET @caught=1;
END CATCH;
IF @caught<>1 OR (SELECT COUNT(*) FROM $(Test)._RefObjItem)<>2
    OR (SELECT COUNT(*) FROM $(Test)._RefObjCommon)<>2 OR XACT_STATE()<>1 OR @@TRANCOUNT<>1
    THROW 51509,'Partial insert or transaction leak',1;

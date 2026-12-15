ALTER PROCEDURE dbo._InsertRefShop
    @Service int, @ShopCodeName varchar(129), @StrID_Shop varchar(129),
    @ShopType int, @NPCCodeName varchar(129),
    @TabCodeName_1 varchar(129), @TabCodeName_2 varchar(129),
    @TabCodeName_3 varchar(129), @TabCodeName_4 varchar(129),
    @TabCodeName_5 varchar(129), @TabCodeName_6 varchar(129),
    @TabCodeName_7 varchar(129), @TabCodeName_8 varchar(129),
    @TabCodeName_9 varchar(129), @TabCodeName_10 varchar(129),
    @StrID_Greeting varchar(129), @StrID_Farewell varchar(129)
AS
BEGIN
    SET NOCOUNT ON;
    -- Text and type arguments have no columns in the current shop schema.
    IF @Service IS NULL OR @Service NOT IN (0,1) OR NULLIF(LTRIM(RTRIM(@ShopCodeName)),'') IS NULL
       OR @ShopCodeName='xxx' OR NULLIF(LTRIM(RTRIM(@NPCCodeName)),'') IS NULL
        THROW 52301,'Invalid shop parameters',1;

    DECLARE @depth int=@@TRANCOUNT,@country int,@id int,@group varchar(129),@npc varchar(129);
    DECLARE @tabs TABLE(code varchar(129) PRIMARY KEY);
    INSERT @tabs SELECT DISTINCT code FROM (VALUES
        (@TabCodeName_1),(@TabCodeName_2),(@TabCodeName_3),(@TabCodeName_4),(@TabCodeName_5),
        (@TabCodeName_6),(@TabCodeName_7),(@TabCodeName_8),(@TabCodeName_9),(@TabCodeName_10)
    ) v(code) WHERE code NOT IN ('','xxx');
    DECLARE @links TABLE(code varchar(129) PRIMARY KEY);
    IF @depth=0 BEGIN TRANSACTION;
    ELSE SAVE TRANSACTION WriteShop;
    BEGIN TRY
        SELECT @id=ID,@country=Country FROM dbo._RefShop WITH(UPDLOCK,HOLDLOCK)
        WHERE CodeName128=@ShopCodeName;
        IF @@ROWCOUNT>1 THROW 52302,'Ambiguous shop code',1;

        IF @Service=0
        BEGIN
            -- Never disable a different shop by submitting an unrelated NPC.
            IF @id IS NULL THROW 52303,'Unknown shop to disable',1;
        END;

        IF LEFT(@NPCCodeName,9)='SILKMALL_' OR (@NPCCodeName='xxx' AND LEFT(@ShopCodeName,5)='MALL_')
        BEGIN
            IF LEFT(@ShopCodeName,5)<>'MALL_' THROW 52304,'Invalid mall shop code',1;
            SET @npc='xxx';
            SET @group='GROUP_MALL';
        END
        ELSE IF @NPCCodeName='xxx'
        BEGIN
            IF LEN(@ShopCodeName)>123 THROW 52304,'Shop group name too long',1;
            SET @npc='xxx';
            SET @group='GROUP_'+@ShopCodeName;
        END
        ELSE
        BEGIN
            SELECT @npc=CodeName128 FROM dbo._RefObjCommon WITH(HOLDLOCK)
            WHERE CodeName128=@NPCCodeName AND TypeID1=1 AND TypeID2=2 AND TypeID3=2 AND Service<>0;
            IF @@ROWCOUNT<>1 THROW 52304,'Unknown or ambiguous shop NPC',1;
        END;

        IF @Service=1
        BEGIN
            IF NOT EXISTS(SELECT 1 FROM @tabs) THROW 52305,'Shop requires a tab',1;
            -- Resolve each code once. A tab attaches its entire group in this schema.
            IF EXISTS(SELECT x.code FROM @tabs x LEFT JOIN dbo._RefShopTab t WITH(HOLDLOCK)
                ON t.CodeName128=x.code AND t.Service<>0
                LEFT JOIN dbo._RefShopTabGroup g WITH(HOLDLOCK)
                ON g.CodeName128=t.RefTabGroupCodeName AND g.Country=t.Country AND g.Service<>0
                GROUP BY x.code HAVING COUNT(g.ID)<>1)
                THROW 52305,'Unknown or ambiguous shop tab',1;
            DECLARE @resolved TABLE(country int,code varchar(129));
            INSERT @resolved SELECT DISTINCT t.Country,g.CodeName128 FROM @tabs x
            JOIN dbo._RefShopTab t ON t.CodeName128=x.code AND t.Service<>0
            JOIN dbo._RefShopTabGroup g ON g.CodeName128=t.RefTabGroupCodeName AND g.Country=t.Country AND g.Service<>0;
            IF @country IS NULL SELECT @country=MIN(country) FROM @resolved;
            IF EXISTS(SELECT 1 FROM @resolved WHERE country<>@country)
                THROW 52306,'Shop country mismatch',1;
            INSERT @links SELECT code FROM @resolved;
        END;

        -- Prefer the exact mapping. Some NPCs serve multiple groups.
        DECLARE @matched varchar(129);
        SELECT @matched=g.CodeName128 FROM dbo._RefShopGroup g WITH(UPDLOCK,HOLDLOCK)
        JOIN dbo._RefMappingShopGroup m WITH(UPDLOCK,HOLDLOCK)
          ON m.Country=g.Country AND m.RefShopGroupCodeName=g.CodeName128
        WHERE g.Country=@country AND g.RefNPCCodeName=@npc AND m.RefShopCodeName=@ShopCodeName
          AND (@group IS NULL OR g.CodeName128=@group) AND (@Service=0 OR g.Service<>0);
        IF @@ROWCOUNT>1 THROW 52307,'Ambiguous NPC mapping',1;
        IF @matched IS NULL AND @id IS NOT NULL
            THROW 52307,'Existing shop has no matching NPC mapping',1;

        IF @Service=0
        BEGIN
            IF EXISTS(SELECT 1 FROM dbo._RefMappingShopGroup WITH(UPDLOCK,HOLDLOCK)
                WHERE Country=@country AND RefShopCodeName=@ShopCodeName AND RefShopGroupCodeName<>@matched AND Service<>0)
                THROW 52308,'Cannot disable a shared shop through one NPC',1;
            IF EXISTS(SELECT 1 FROM dbo._RefAccessPermissionOfShop WITH(HOLDLOCK)
                WHERE Country=@country AND RefShopCodeName=@ShopCodeName AND Service<>0)
                OR EXISTS(SELECT 1 FROM dbo._RefTreatItemOfShop WITH(HOLDLOCK)
                WHERE Country=@country AND RefShopCodeName=@ShopCodeName AND Service<>0)
                THROW 52310,'Active shop rules still reference this shop',1;
            UPDATE dbo._RefMappingShopWithTab SET Service=0 WHERE Country=@country AND RefShopCodeName=@ShopCodeName;
            UPDATE dbo._RefMappingShopGroup SET Service=0 WHERE Country=@country AND RefShopCodeName=@ShopCodeName;
            UPDATE dbo._RefShop SET Service=0 WHERE Country=@country AND ID=@id;
        END
        ELSE
        BEGIN
            IF @matched IS NULL
            BEGIN
                SELECT @matched=CodeName128 FROM dbo._RefShopGroup WITH(UPDLOCK,HOLDLOCK)
                WHERE Country=@country AND RefNPCCodeName=@npc AND Service<>0 AND (@group IS NULL OR CodeName128=@group);
                IF @@ROWCOUNT>1 THROW 52307,'Ambiguous NPC group',1;
                IF @matched IS NULL
                BEGIN
                    IF LEN(@ShopCodeName)>123 OR @group='GROUP_MALL'
                        THROW 52309,'Missing mall group or invalid group name',1;
                    SET @matched='GROUP_'+@ShopCodeName;
                    IF EXISTS(SELECT 1 FROM dbo._RefShopGroup WITH(UPDLOCK,HOLDLOCK)
                        WHERE CodeName128=@matched OR (@npc<>'xxx' AND RefNPCCodeName=@npc AND Country=@country))
                        THROW 52309,'Conflicting shop group',1;
                    INSERT dbo._RefShopGroup(Service,Country,CodeName128,RefNPCCodeName,
                        Param1,Param1_Desc128,Param2,Param2_Desc128,Param3,Param3_Desc128,Param4,Param4_Desc128)
                    VALUES(1,@country,@matched,@npc,-1,'xxx',-1,'xxx',-1,'xxx',-1,'xxx');
                END;
            END;
            IF @id IS NULL
                INSERT dbo._RefShop(Service,Country,CodeName128,
                    Param1,Param1_Desc128,Param2,Param2_Desc128,Param3,Param3_Desc128,Param4,Param4_Desc128)
                VALUES(1,@country,@ShopCodeName,-1,'xxx',-1,'xxx',-1,'xxx',-1,'xxx');
            ELSE
                UPDATE dbo._RefShop SET Service=1 WHERE Country=@country AND ID=@id AND Service=0;

            UPDATE dbo._RefMappingShopGroup SET Service=1
            WHERE Country=@country AND RefShopGroupCodeName=@matched AND RefShopCodeName=@ShopCodeName;
            IF @@ROWCOUNT=0
                INSERT dbo._RefMappingShopGroup(Service,Country,RefShopGroupCodeName,RefShopCodeName)
                VALUES(1,@country,@matched,@ShopCodeName);

            -- Preserve unmentioned groups: the legacy input only has ten tab slots.
            UPDATE m SET Service=1 FROM dbo._RefMappingShopWithTab m
            JOIN @links l ON l.code=m.RefTabGroupCodeName
            WHERE m.Country=@country AND m.RefShopCodeName=@ShopCodeName AND m.Service=0;
            INSERT dbo._RefMappingShopWithTab(Service,Country,RefShopCodeName,RefTabGroupCodeName)
            SELECT 1,@country,@ShopCodeName,l.code FROM @links l
            WHERE NOT EXISTS(SELECT 1 FROM dbo._RefMappingShopWithTab m WITH(UPDLOCK,HOLDLOCK)
                WHERE m.Country=@country AND m.RefShopCodeName=@ShopCodeName AND m.RefTabGroupCodeName=l.code);
        END;
        IF @depth=0 COMMIT TRANSACTION;
        RETURN 0;
    END TRY
    BEGIN CATCH
        IF @depth=0 AND XACT_STATE()<>0 ROLLBACK TRANSACTION;
        ELSE IF @depth>0 AND XACT_STATE()=1 ROLLBACK TRANSACTION WriteShop;
        THROW;
    END CATCH;
END;

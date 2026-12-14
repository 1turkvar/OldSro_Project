# SILKROAD_R_SHARD · Prosedür incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o471724783"></a>
### `dbo.__GetGoldTraceOffset` · İzle
6 satır · SELECT×1 · 1 bağımlılık kaydı · ID 471724783 · son DDL 2023-04-06

Başvurular — `__GoldTrace`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o487724840"></a>
### `dbo.__GoldTracePerMin` · İzle
34 satır · SELECT×7 INSERT×1 · 5 bağımlılık kaydı · ID 487724840 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Char`, `_Guild`, `_GuildWar`, `__GoldTrace`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o455724726"></a>
### `dbo.__TraceRareItem` · P3
11 satır · SELECT×2 INSERT×1 · 3 bağımlılık kaydı · ID 455724726 · son DDL 2023-04-06

Başvurular — `_Items`, `_RefObjCommon`, `__TRACE_ITEM`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o503724897"></a>
### `dbo._Achievement_AddNewChar` · P3
67 satır · SELECT×4 INSERT×3 · 5 bağımlılık kaydı · ID 503724897 · son DDL 2023-04-06

Başvurular — `DBO._Achievement`, `DBO._AchievementCondition`, `DBO._RefAchievement`, `DBO._RefAchievementCondition`, `_Achievement`

- **P3 OKUMA** — L25 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L39 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o551725068"></a>
### `dbo._Achievement_CharLevelUP` · P3
91 satır · SELECT×5 INSERT×4 UPDATE×2 MERGE×2 · 6 bağımlılık kaydı · ID 551725068 · son DDL 2023-04-06

Başvurular — `_Achievement`, `_AchievementCondition`, `_RefAchievementCondition`, `dbo._Achievement`, `dbo._AchievementCondition`, `dbo._RefAchievement`

- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L45 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o519724954"></a>
### `dbo._Achievement_Impossible` · P3
28 satır · UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 519724954 · son DDL 2023-04-06

Başvurular — `DBO._Achievement`, `DBO._AchievementCondition`

- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o567725125"></a>
### `dbo._Achievement_InsertData` · P3
524 satır · SELECT×24 INSERT×10 UPDATE×3 DELETE×5 · 12 bağımlılık kaydı · ID 567725125 · son DDL 2023-04-06

Başvurular — `A`, `B`, `DBO._Achievement`, `DBO._AchievementCondition`, `DBO._Char`, `DBO._CharTitle`, `DBO._CharTradeConflictJob`, `DBO._RefAchievement`, `DBO._RefAchievementCondition`, `DBO._RefAchievementConditionLevel`, `DBO._RefAchievementRewardTitle`, `DBO._RefTitle`

- **P3 OKUMA** — L3 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L79 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o535725011"></a>
### `dbo._Achievement_LoadAchievement` · P3
18 satır · SELECT×1 EXEC×1 · 2 bağımlılık kaydı · ID 535725011 · son DDL 2023-04-06

Başvurular — `DBO._Achievement`, `dbo._Achievement_ManageAchievement`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L14 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o583725182"></a>
### `dbo._Achievement_LoadAchievementCondtion` · P3
11 satır · SELECT×1 · 1 bağımlılık kaydı · ID 583725182 · son DDL 2023-04-06

Başvurular — `DBO._AchievementCondition`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o615725296"></a>
### `dbo._Achievement_ManageAchievement` · P3
175 satır · SELECT×10 INSERT×5 UPDATE×1 DELETE×2 · 12 bağımlılık kaydı · ID 615725296 · son DDL 2023-04-06

Başvurular — `A`, `AC`, `DBO._CharTitle`, `DBO._RefAchievementRewardTitle`, `DBO._RefTitle`, `_Achievement`, `_AchievementCondition`, `_Char`, `dbo._Achievement`, `dbo._AchievementCondition`, `dbo._RefAchievement`, `dbo._RefAchievementCondition`

Yerel statik çağıran / başvuran (1) — `dbo._Achievement_LoadAchievement`

- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L19 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o599725239"></a>
### `dbo._Achievement_PlayingData` · P3
71 satır · SELECT×2 UPDATE×3 DELETE×1 · 4 bağımlılık kaydı · ID 599725239 · son DDL 2023-04-06

Başvurular — `DBO._Achievement`, `DBO._AchievementCondition`, `DBO._RefAchievementCondition`, `_AchievementCondition`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L21 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o631725353"></a>
### `dbo._Achievement_UnregisterTradeConflictJob` · P3
106 satır · SELECT×4 INSERT×2 UPDATE×2 DELETE×1 MERGE×1 · 8 bağımlılık kaydı · ID 631725353 · son DDL 2023-04-06

Başvurular — `A`, `CT`, `DBO._Achievement`, `DBO._AchievementCondition`, `DBO._CharTitle`, `DBO._RefAchievementCondition`, `DBO._RefAchievementRewardTitle`, `DBO._User`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L34 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o647725410"></a>
### `dbo._Achievement_UnregisterTradeConflictJob_DEC19` · P3
106 satır · SELECT×4 INSERT×2 UPDATE×2 DELETE×1 MERGE×1 · 8 bağımlılık kaydı · ID 647725410 · son DDL 2023-04-06

Başvurular — `A`, `CT`, `DBO._Achievement`, `DBO._AchievementCondition`, `DBO._CharTitle`, `DBO._RefAchievementCondition`, `DBO._RefAchievementRewardTitle`, `DBO._User`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L34 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o663725467"></a>
### `dbo._ActivateCharCOS` · İzle
20 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 663725467 · son DDL 2023-04-06

Başvurular — `_CharCOS`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o695725581"></a>
### `dbo._ADD_BADGE_ITEM_CHEST_CT_FORTRESS_OCCUPY_GUILDMEMBER` · P3
194 satır · SELECT×11 INSERT×3 UPDATE×2 EXEC×1 · 14 bağımlılık kaydı · ID 695725581 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Char`, `_Chest`, `_ChestInfo`, `_FortressTemp`, `_Guild`, `_Items`, `_LOG_EVENT_PAYMENT_ITEM_OCCUPY_SIEGEFORTRESS`, `_RefObjChar`, `_RefObjCommon`, `_RefSiegeFortress`, `_STRG_ALLOC_ITEM_NoTX`, `_SiegeFortress`, `_User`

- **P3 DÖNGÜ** — L69 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L20 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L40 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L140 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o679725524"></a>
### `dbo._ADD_ITEM_EXTERN` · P2
112 satır · SELECT×7 EXEC×2 · 6 bağımlılık kaydı · ID 679725524 · son DDL 2023-04-06

Başvurular — `_Inventory`, `_RefDummySlot`, `_RefObjCommon`, `_RefObjItem`, `_char`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`

- **P2 SQL137** — L45 · `Must declare the scalar variable "@CharID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L18 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o711725638"></a>
### `dbo._ADD_ITEM_EXTERN_CHEST` · P3
27 satır · SELECT×2 EXEC×1 · 3 bağımlılık kaydı · ID 711725638 · son DDL 2023-04-06

Başvurular — `_ADD_ITEM_EXTERN_CHEST_FAST`, `_AccountJID`, `_RefObjCommon`

- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o743725752"></a>
### `dbo._ADD_ITEM_EXTERN_CHEST_FAST` · P3
187 satır · SELECT×10 INSERT×10 EXEC×1 · 8 bağımlılık kaydı · ID 743725752 · son DDL 2023-04-06

Başvurular — `_Chest`, `_ChestInfo`, `_RefDummySlot`, `_RefObjCommon`, `_RefObjItem`, `_STRG_ALLOC_ITEM_NoTX`, `_TEMP_ADDITEMEXTERN_CHEST_LOG`, `_User`

- **P3 OKUMA** — L21 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o727725695"></a>
### `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT2` · P3
204 satır · SELECT×9 INSERT×8 UPDATE×2 · 11 bağımlılık kaydı · ID 727725695 · son DDL 2023-04-06

Başvurular — `_Chest`, `_ChestInfo`, `_LatestItemSerial`, `_RefObjCommon`, `_RefObjItem`, `_TEMP_ADDITEMEXTERN_CHEST_LOG`, `a`, `dbo.S_Copy2`, `dbo._Chest`, `dbo._Items`, `dbo._LatestItemSerial`

- **P3 OKUMA** — L42 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o759725809"></a>
### `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT_TEMP` · P3
199 satır · SELECT×8 INSERT×8 UPDATE×3 EXEC×1 · 7 bağımlılık kaydı · ID 759725809 · son DDL 2023-04-06

Başvurular — `_Chest`, `_ChestInfo`, `_Items`, `_RefObjCommon`, `_RefObjItem`, `_STRG_ALLOC_ITEM_NoTX`, `_TEMP_ADDITEMEXTERN_CHEST_LOG`

- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.
- **P3 DÖNGÜ** — L137 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L45 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L11 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o775725866"></a>
### `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FULL_DATA` · P3
174 satır · SELECT×6 INSERT×8 UPDATE×1 EXEC×1 · 6 bağımlılık kaydı · ID 775725866 · son DDL 2023-04-06

Başvurular — `_RefObjCommon`, `_RefObjItem`, `_STRG_ALLOC_ITEM_NoTX`, `_TEMP_ADDITEMEXTERN_CHEST_LOG`, `_User`, `_chest`

- **P3 OKUMA** — L36 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o791725923"></a>
### `dbo._ADD_ITEM_EXTERN_CHEST_FGT2` · P3
127 satır · SELECT×2 EXEC×1 · 3 bağımlılık kaydı · ID 791725923 · son DDL 2023-04-06

Başvurular — `_ADD_ITEM_EXTERN_CHEST_FAST_FGT2`, `_AccountJID`, `_RefObjCommon`

Yerel statik çağıran / başvuran (1) — `dbo._AddNewUser_FGT2`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o807725980"></a>
### `dbo._ADD_ITEM_EXTERN_CHEST_FGT_TEMP` · P3
127 satır · SELECT×2 EXEC×1 · 3 bağımlılık kaydı · ID 807725980 · son DDL 2023-04-06

Başvurular — `_ADD_ITEM_EXTERN_CHEST_FAST_FGT_TEMP`, `_AccountJID`, `_RefObjCommon`

Yerel statik çağıran / başvuran (1) — `dbo._AddNewUser_FGT_TEMP`

- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.
- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o823726037"></a>
### `dbo._ADD_ITEM_EXTERN_FOR_EVENT` · P3
123 satır · SELECT×5 INSERT×7 EXEC×1 · 6 bağımlılık kaydı · ID 823726037 · son DDL 2023-04-06

Başvurular — `_RefObjCommon`, `_RefObjItem`, `_TEMP_ADDITEMEXTERN_LOG`, `_char`, `_inventory`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`

- **P3 OKUMA** — L21 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o839726094"></a>
### `dbo._ADD_SOMETHING_FOR_JCPLANET` · P3
208 satır · SELECT×1 UPDATE×1 EXEC×126 · 3 bağımlılık kaydı · ID 839726094 · son DDL 2023-04-06

Başvurular — `_Char`, `_FN_ADD_INITIAL_INVENTORY_ITEM`, `_RefObjCommon`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o855726151"></a>
### `dbo._AddCollectionBook_Item` · İzle
14 satır · INSERT×1 · 1 bağımlılık kaydı · ID 855726151 · son DDL 2023-04-06

Başvurular — `dbo._CharCollectionBook`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o871726208"></a>
### `dbo._AddCraftedMacroUser` · İzle
14 satır · INSERT×1 · 1 bağımlılık kaydı · ID 871726208 · son DDL 2023-04-06

Başvurular — `_CraftedMacroUser`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o887726265"></a>
### `dbo._AddEventSpawnCount` · P2
19 satır · SELECT×2 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 887726265 · son DDL 2023-04-06

Başvurular — `_EVENTNPCCOUNT`

- **P2 İŞLEM** — L5 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o903726322"></a>
### `dbo._AddEventTicket` · P3
12 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 903726322 · son DDL 2023-04-06

Başvurular — `_EventTicket_Participants`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o919726379"></a>
### `dbo._AddFlagEventParticipant` · P3
11 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 919726379 · son DDL 2023-04-06

Başvurular — `_FlagWorld_EventParticipants`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o935726436"></a>
### `dbo._AddGPHistory` · P3
41 satır · SELECT×4 INSERT×1 DELETE×1 · 3 bağımlılık kaydı · ID 935726436 · son DDL 2023-04-06

Başvurular — `_Char`, `_GPHistory`, `_Guild`

- **P3 KİMLİK** — L24 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L11 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o951726493"></a>
### `dbo._AddInitialCOSEquip` · P3
99 satır · EXEC×6 · 1 bağımlılık kaydı · ID 951726493 · son DDL 2023-04-06

Başvurular — `_FN_ADD_INITIAL_COS_EQUIP`

- **P3 İŞLEM** — L24 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o967726550"></a>
### `dbo._AddLogItem` · P3
43 satır · INSERT×4 · 1 bağımlılık kaydı · ID 967726550 · son DDL 2023-04-06

Başvurular — `_LogEventItem`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o983726607"></a>
### `dbo._AddLogUnique` · P2
62 satır · SELECT×8 INSERT×1 EXEC×5 · 7 bağımlılık kaydı · ID 983726607 · son DDL 2023-07-12

Başvurular — `SILKROAD_R_ACCOUNT._Rigid_AddSilk_By_PortalJID_NEW`, `SILKROAD_R_ACCOUNT.dbo.TB_User`, `SILKROAD_R_ACCOUNT.dbo._Rigid_ItemNameDesc`, `SILKROAD_R_SHARD.dbo._Char`, `SILKROAD_R_SHARD.dbo._CharUniqueKill`, `SILKROAD_R_SHARD.dbo._RefObjCommon`, `SILKROAD_R_SHARD.dbo._User`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT._Rigid_AddSilk_By_PortalJID_NEW`, `SILKROAD_R_ACCOUNT.dbo.TB_User`, `SILKROAD_R_ACCOUNT.dbo._Rigid_ItemNameDesc` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L18 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o2049546485"></a>
### `dbo._AddNewChar` · P3
857 satır · SELECT×151 INSERT×10 UPDATE×12 EXEC×37 · 24 bağımlılık kaydı · ID 2049546485 · son DDL 2023-09-25

Başvurular — `_ADD_ITEM_EXTERN`, `_Achievement_AddNewChar`, `_AddNewClientConfig`, `_Char`, `_CharNameList`, `_CharNewTrade`, `_CharQuest`, `_CharSkill`, `_CharSkillMastery`, `_CharTradeConflictJob`, `_CharTrijob`, `_FN_ADD_INITIAL_EQUIP`, `_GetObjCountry`, `_IsExistingCharName`, `_Items`, `_RefCharDefault_Quest`, `_RefCharDefault_Skill`, `_RefCharDefault_SkillMastery`, `_RefObjChar`, `_RefObjCommon`, `_RefObjItem`, `_RefQuest`, `_StaticAvatar`, `_User`

Yerel statik çağıran / başvuran (1) — `dbo._AddNewChar_Channel`

- **P3 KİMLİK** — L351 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L303 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L335 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o999726664"></a>
### `dbo._AddNewChar_Channel` · İzle
68 satır · EXEC×1 · 1 bağımlılık kaydı · ID 999726664 · son DDL 2023-04-06

Başvurular — `dbo._AddNewChar`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1015726721"></a>
### `dbo._AddNewCharForEvent` · P3
452 satır · SELECT×8 INSERT×14 EXEC×10 · 24 bağımlılık kaydı · ID 1015726721 · son DDL 2023-04-06

Başvurular — `_AddNewClientConfig`, `_Char`, `_CharAlchemy_MK_Recipe`, `_CharNameList`, `_CharNewTrade`, `_CharQuest`, `_CharSkill`, `_CharSkillMastery`, `_CharTradeConflictJob`, `_CharTrijob`, `_CheckMaxLevelCharacter`, `_EventSupportHighLevelUser`, `_FN_ADD_INITIAL_EQUIP`, `_FriendGroup`, `_GetObjCountry`, `_IsExistingCharName`, `_RefAlchemy_MK_Recipe`, `_RefCharDefault_Quest`, `_RefCharDefault_Skill`, `_RefCharDefault_SkillMastery`, `_RefLearnRecipeByReqType`, `_RefQuest`, `_StaticAvatar`, `_User`

- **P3 KİMLİK** — L138 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L41 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L98 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1031726778"></a>
### `dbo._AddNewClientConfig` · P3
21 satır · SELECT×1 INSERT×2 · 2 bağımlılık kaydı · ID 1031726778 · son DDL 2023-04-06

Başvurular — `_ClientConfig`, `_RefDummySlot`

- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1047726835"></a>
### `dbo._AddNewCOS` · P3
79 satır · INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 1047726835 · son DDL 2023-04-22

Başvurular — `_CharCOS`, `_Items`

- **P3 KİMLİK** — L59 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L24 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1063726892"></a>
### `dbo._AddNewUser` · P2
114 satır · SELECT×3 INSERT×3 · 3 bağımlılık kaydı · ID 1063726892 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_ChestInfo`, `_UserTradeConflictJob`

- **P2 SQL213** — L48 · `Column name or number of supplied values does not match table definition.` INSERT hedef sütunlarını açıkça yaz, değer sayısı ve türlerini kontrol et.
- **P3 OKUMA** — L18 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L32 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L44 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1095727006"></a>
### `dbo._AddNewUser_Channel` · P2
94 satır · SELECT×3 INSERT×3 EXEC×1 · 4 bağımlılık kaydı · ID 1095727006 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.dbo._GetChannelingUSN`, `_AccountJID`, `_ChestInfo`, `_UserTradeConflictJob`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.dbo._GetChannelingUSN` için ortam eşlemesini doğrula.
- **P3 YILDIZ** — L26 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L58 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1111727063"></a>
### `dbo._AddNewUser_FGT2` · P2
121 satır · SELECT×5 INSERT×4 EXEC×1 · 6 bağımlılık kaydı · ID 1111727063 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Chest`, `_ChestInfo`, `_UserTradeConflictJob`, `dbo._ADD_ITEM_EXTERN_CHEST_FGT2`, `dbo._RefDummySlot`

- **P2 SQL213** — L38 · `Column name or number of supplied values does not match table definition.` INSERT hedef sütunlarını açıkça yaz, değer sayısı ve türlerini kontrol et.
- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L27 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L34 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1127727120"></a>
### `dbo._AddNewUser_FGT_TEMP` · P2
121 satır · SELECT×5 INSERT×4 EXEC×1 · 6 bağımlılık kaydı · ID 1127727120 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Chest`, `_ChestInfo`, `_UserTradeConflictJob`, `dbo._ADD_ITEM_EXTERN_CHEST_FGT_TEMP`, `dbo._RefDummySlot`

- **P2 SQL213** — L38 · `Column name or number of supplied values does not match table definition.` INSERT hedef sütunlarını açıkça yaz, değer sayısı ve türlerini kontrol et.
- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.
- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L27 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L34 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1143727177"></a>
### `dbo._AddPremiumItemToChest` · İzle
45 satır · SELECT×3 EXEC×1 · 4 bağımlılık kaydı · ID 1143727177 · son DDL 2023-04-06

Başvurular — `_ADD_ITEM_EXTERN_CHEST`, `_AccountJID`, `_User`, `_refObjcommon`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1159727234"></a>
### `dbo._AddSiegeFortressObject` · P3
28 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1159727234 · son DDL 2023-04-06

Başvurular — `_SiegeFortressObject`

- **P3 KİMLİK** — L20 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o1191727348"></a>
### `dbo._AddSurvivalPVPRecord_LastSurviving` · İzle
92 satır · INSERT×6 UPDATE×6 · 2 bağımlılık kaydı · ID 1191727348 · son DDL 2023-04-06

Başvurular — `_SurvivalPVPRecord_LastSurviving`, `_SurvivalPVPRecord_LastSurvivingForReward`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1175727291"></a>
### `dbo._AddSurvivalPVPRecord_PartyMatching` · İzle
92 satır · INSERT×6 UPDATE×6 · 2 bağımlılık kaydı · ID 1175727291 · son DDL 2023-04-06

Başvurular — `_SurvivalPVPRecord_PartyMatching`, `_SurvivalPVPRecord_PartyMatchingForReward`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o212247861"></a>
### `dbo._AddTimedJob` · P3
66 satır · SELECT×4 INSERT×2 UPDATE×1 MERGE×1 · 3 bağımlılık kaydı · ID 212247861 · son DDL 2023-04-06

Başvurular — `_Char`, `_TimedJob`, `_User`

- **P3 OKUMA** — L25 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L25 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o164247690"></a>
### `dbo._AddTimedJob_copy` · P2
34 satır · SELECT×1 INSERT×1 · 2 bağımlılık kaydı · ID 164247690 · son DDL 2023-04-06

Başvurular — `_Char`, `_TimedJob`

- **P2 SQL207** — L28 · `Invalid column name 'JID'.` Canlı tablo sütunlarını prosedürle eşleştir.
- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.
- **P3 KİMLİK** — L31 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L21 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o196247804"></a>
### `dbo._AddTimedJobForPet` · P3
38 satır · SELECT×1 INSERT×1 · 2 bağımlılık kaydı · ID 196247804 · son DDL 2023-04-06

Başvurular — `_CharCOS`, `_TimedJobForPet`

- **P3 KİMLİK** — L33 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L21 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o180247747"></a>
### `dbo._AddTimedJobForPet_copy` · P2
39 satır · SELECT×1 INSERT×1 · 2 bağımlılık kaydı · ID 180247747 · son DDL 2023-04-06

Başvurular — `_CharCOS`, `_TimedJobForPet`

- **P2 SQL207** — L26 · `Invalid column name 'JID'.` Canlı tablo sütunlarını prosedürle eşleştir.
- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.
- **P3 KİMLİK** — L32 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L17 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o228247918"></a>
### `dbo._AddTrijobReward` · İzle
5 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 228247918 · son DDL 2023-04-06

Başvurular — `_TrijobRewards`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o260248032"></a>
### `dbo._AllianceCreate` · P3
33 satır · INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 260248032 · son DDL 2023-04-06

Başvurular — `_AlliedClans`, `_Guild`

- **P3 KİMLİK** — L18 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o244247975"></a>
### `dbo._AllianceRemove` · İzle
39 satır · SELECT×1 UPDATE×1 DELETE×2 · 3 bağımlılık kaydı · ID 244247975 · son DDL 2023-04-06

Başvurular — `_AllianceCrest`, `_AlliedClans`, `_Guild`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o276248089"></a>
### `dbo._ASSIGN_GM_EQUIPS` · İzle
123 satır · SELECT×9 EXEC×6 · 4 bağımlılık kaydı · ID 276248089 · son DDL 2023-04-06

Başvurular — `_Char`, `_RefObjChar`, `_RefObjCommon`, `_STRG_ADD_EQUIP_NORMAL`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o292248146"></a>
### `dbo._AssignNickName` · İzle
18 satır · INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 292248146 · son DDL 2023-04-06

Başvurular — `_CanAssignThisNickName`, `_CharNickNameList`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o324248260"></a>
### `dbo._Bind_Option_Manager` · P3
86 satır · SELECT×2 INSERT×1 UPDATE×1 DELETE×1 · 1 bağımlılık kaydı · ID 324248260 · son DDL 2023-04-06

Başvurular — `_BindingOptionWithItem`

- **P3 İŞLEM** — L18 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o308248203"></a>
### `dbo._BlockedPartyInviter_Add` · P3
30 satır · SELECT×3 INSERT×1 · 2 bağımlılık kaydı · ID 308248203 · son DDL 2023-04-06

Başvurular — `_BlockedPartyInviter`, `_CharNameList`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o340248317"></a>
### `dbo._BlockedPartyInviter_Remove` · İzle
13 satır · DELETE×1 · 1 bağımlılık kaydı · ID 340248317 · son DDL 2023-04-06

Başvurular — `_BlockedPartyInviter`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o356248374"></a>
### `dbo._BlockedWhisperer_Add` · P3
31 satır · SELECT×3 INSERT×1 · 2 bağımlılık kaydı · ID 356248374 · son DDL 2023-04-06

Başvurular — `_BlockedWhisperers`, `_CharNameList`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o404248545"></a>
### `dbo._BlockedWhisperer_Remove` · İzle
13 satır · DELETE×1 · 1 bağımlılık kaydı · ID 404248545 · son DDL 2023-04-06

Başvurular — `_BlockedWhisperers`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o388248488"></a>
### `dbo._BuildAccountDataDup` · P3
42 satır · SELECT×4 DELETE×1 EXEC×1 · 1 bağımlılık kaydı · ID 388248488 · son DDL 2023-04-06

Başvurular — `_AccountJID`

- **P3 DİNAMİK** — L21 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o372248431"></a>
### `dbo._CalcCharExp` · P3
40 satır · SELECT×3 INSERT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 372248431 · son DDL 2023-04-06

Başvurular — `_CalcCharExpLog`, `_Char`, `_RefLevel`

- **P3 YILDIZ** — L4 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o436248659"></a>
### `dbo._CalcCharWithdrawSkill_n_Mastery` · P3
53 satır · SELECT×3 EXEC×4 · 6 bağımlılık kaydı · ID 436248659 · son DDL 2023-04-06

Başvurular — `_CalcInvestedSP_Mastery`, `_CalcInvestedSP_Skill`, `_CalcWithdrawGold_Mastery`, `_CalcWithdrawGold_Skill`, `_Char`, `_TempWithdraw`

- **P3 DÖNGÜ** — L23 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L20 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o420248602"></a>
### `dbo._CalcInvestedSP_Mastery` · İzle
11 satır · SELECT×1 · 1 bağımlılık kaydı · ID 420248602 · son DDL 2023-04-06

Başvurular — `_RefLevel`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o468248773"></a>
### `dbo._CalcInvestedSP_Skill` · İzle
18 satır · SELECT×2 · 1 bağımlılık kaydı · ID 468248773 · son DDL 2023-04-06

Başvurular — `_RefSkill`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o452248716"></a>
### `dbo._CalcInvestedSP_Skill_n_Mastery` · P3
32 satır · SELECT×3 EXEC×2 · 5 bağımlılık kaydı · ID 452248716 · son DDL 2023-04-06

Başvurular — `_CalcInvestedSP_Mastery`, `_CalcInvestedSP_Skill`, `_CharSkill`, `_CharSkillMastery`, `_RefCharDefault_Skill`

- **P3 DÖNGÜ** — L14 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L10 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o532249001"></a>
### `dbo._CalcServerGoldStatistics` · P3
275 satır · SELECT×9 INSERT×1 · 10 bağımlılık kaydı · ID 532249001 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Char`, `_CharTrijob`, `_Guild`, `_GuildWar`, `_OpenMarket`, `_RefSiegeFortress`, `_ServerGoldStatistics`, `_SiegeFortress`, `_TrijobRewards`

- **P3 OKUMA** — L81 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o500248887"></a>
### `dbo._CalcWithdrawGold_Mastery` · P3
21 satır · SELECT×1 · 2 bağımlılık kaydı · ID 500248887 · son DDL 2023-04-06

Başvurular — `_RefDropGold`, `dbo.CalcWithdrwaGold_Skill_n_Mastery`

- **P3 DÖNGÜ** — L17 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o516248944"></a>
### `dbo._CalcWithdrawGold_Skill` · P3
36 satır · SELECT×3 · 3 bağımlılık kaydı · ID 516248944 · son DDL 2023-04-06

Başvurular — `_RefDropGold`, `_RefSkill`, `dbo.CalcWithdrwaGold_Skill_n_Mastery`

- **P3 DÖNGÜ** — L30 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L26 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o484248830"></a>
### `dbo._CanAssignThisNickName` · İzle
17 satır · EXEC×1 · 1 bağımlılık kaydı · ID 484248830 · son DDL 2023-04-06

Başvurular — `_IsExistingCharName`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o564249115"></a>
### `dbo._CASHITEM_STATISTIC` · P2
11 satır · SELECT×1 · 2 bağımlılık kaydı · ID 564249115 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._LogCashItem`, `_RefPackageItem`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._LogCashItem` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o596249229"></a>
### `dbo._CASHITEM_STATISTIC_BY_CHANNELING` · P2
26 satır · SELECT×2 · 2 bağımlılık kaydı · ID 596249229 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._LogCashItem`, `_RefObjCommon`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._LogCashItem` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o580249172"></a>
### `dbo._CASHITEM_STATISTIC_BY_CHANNELING_OLD` · P2
26 satır · SELECT×2 · 2 bağımlılık kaydı · ID 580249172 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._LogCashItem`, `_RefObjCommon`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._LogCashItem` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o548249058"></a>
### `dbo._CASHITEM_STATISTIC_OLD` · P2
8 satır · SELECT×1 · 2 bağımlılık kaydı · ID 548249058 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._LogCashItem_Old`, `_RefObjCommon`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._LogCashItem_Old` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o612249286"></a>
### `dbo._CertifyTB_User` · P3
79 satır · SELECT×3 · 2 bağımlılık kaydı · ID 612249286 · son DDL 2023-04-06

Başvurular — `TB_User`, `_BlockedUser`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L64 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o644249400"></a>
### `dbo._CertifyTB_User_Integration` · P3
96 satır · SELECT×3 EXEC×1 · 3 bağımlılık kaydı · ID 644249400 · son DDL 2023-04-06

Başvurular — `TB_User`, `_BlockedUser`, `_GetChannelingUSN`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L68 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o660249457"></a>
### `dbo._CertifyUser` · P3
33 satır · SELECT×4 · 1 bağımlılık kaydı · ID 660249457 · son DDL 2023-04-06

Başvurular — `TB_User`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o628249343"></a>
### `dbo._CertifyUser_WebItemMall` · P3
23 satır · INSERT×1 · 1 bağımlılık kaydı · ID 628249343 · son DDL 2023-04-06

Başvurular — `dbo.WEB_ITEM_CERTIFYKEY`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o676249514"></a>
### `dbo._ChangeCOSState` · İzle
20 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 676249514 · son DDL 2023-04-06

Başvurular — `_CharCOS`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o692249571"></a>
### `dbo._Char_Delete_MK_Recipe` · P3
31 satır · SELECT×3 DELETE×1 · 3 bağımlılık kaydı · ID 692249571 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharAlchemy_MK_Recipe`, `_RefAlchemy_MK_Recipe`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L5 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o724249685"></a>
### `dbo._Char_Learn_MK_Recipe` · P3
51 satır · SELECT×5 INSERT×1 · 3 bağımlılık kaydı · ID 724249685 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharAlchemy_MK_Recipe`, `_RefAlchemy_MK_Recipe`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L5 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o708249628"></a>
### `dbo._CharInstanceWorldDataMarkUpLastWorld` · P3
28 satır · UPDATE×2 · 1 bağımlılık kaydı · ID 708249628 · son DDL 2023-04-06

Başvurular — `_CharInstanceworldData`

- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o740249742"></a>
### `dbo._CharInstanceWorldDataUpdate` · P3
68 satır · SELECT×1 INSERT×1 UPDATE×2 MERGE×1 · 1 bağımlılık kaydı · ID 740249742 · son DDL 2023-04-06

Başvurular — `_CharInstanceworldData`

- **P3 İŞLEM** — L17 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o756249799"></a>
### `dbo._CheckFriendValidity` · P3
23 satır · SELECT×3 · 1 bağımlılık kaydı · ID 756249799 · son DDL 2023-04-06

Başvurular — `_Friend`

- **P3 DÖNGÜ** — L13 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L5 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o788249913"></a>
### `dbo._CheckIntergrityConsignmentTrade` · P3
39 satır · SELECT×4 EXEC×2 · 3 bağımlılık kaydı · ID 788249913 · son DDL 2023-04-06

Başvurular — `_ConsignmentTrade_Progress`, `_Insert_ConsignmentTrade`, `_PathPositionRememberPathPatrol`

- **P3 YILDIZ** — L21 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o772249856"></a>
### `dbo._CheckMaxLevelCharacter` · P3
22 satır · SELECT×1 · 2 bağımlılık kaydı · ID 772249856 · son DDL 2023-04-06

Başvurular — `_Char`, `_User`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o804249970"></a>
### `dbo._CheckPrevReward_ConsignmentTrade` · P3
19 satır · SELECT×2 · 2 bağımlılık kaydı · ID 804249970 · son DDL 2023-04-06

Başvurular — `_ConsignmentTrade_Invest`, `_ConsignmentTrade_Progress`

- **P3 YILDIZ** — L12 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o836250084"></a>
### `dbo._CheckTradeConflict_UnregisterUserJob` · P3
92 satır · SELECT×8 · 11 bağımlılık kaydı · ID 836250084 · son DDL 2023-04-06

Başvurular — `_CharCOS`, `_CharQuest`, `_ConsignmentTrade_Invest`, `_ConsignmentTrade_Progress`, `_Inventory`, `_Items`, `_RefObjCommon`, `_RefQuestReward`, `_TradeEquipInventory`, `_User`, `_UserTradeConflictJob`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o852250141"></a>
### `dbo._ClearAllStaleCharacters` · P3
238 satır · SELECT×11 INSERT×5 UPDATE×3 DELETE×8 EXEC×3 · 16 bağımlılık kaydı · ID 852250141 · son DDL 2023-04-06

Başvurular — `_CharNameList`, `_CharQuest`, `_CharSkill`, `_CharSkillMastery`, `_DeleteCharCOS_NoTX`, `_DeletedChar`, `_Guild`, `_GuildMember`, `_Guild_DelMember_NoTX`, `_Guild_DeleteGuild_NoTX`, `_Inventory`, `_ItemPool`, `_TempRemovedStaleChar`, `_TimedJob`, `_User`, `_char`

- **P3 DÖNGÜ** — L36 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L32 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L11 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L30 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L38 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o820250027"></a>
### `dbo._ClearCOSEquipInvItems` · İzle
41 satır · SELECT×2 INSERT×1 DELETE×2 · 4 bağımlılık kaydı · ID 820250027 · son DDL 2023-04-06

Başvurular — `RII`, `_EquipInvCOS`, `_ItemPool`, `_RentItemInfo`

Yerel statik çağıran / başvuran (1) — `dbo._ClearInvalidCOS`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o868250198"></a>
### `dbo._ClearCOSInvItems` · İzle
41 satır · SELECT×2 INSERT×1 DELETE×2 · 4 bağımlılık kaydı · ID 868250198 · son DDL 2023-04-06

Başvurular — `RII`, `_InvCOS`, `_ItemPool`, `_RentItemInfo`

Yerel statik çağıran / başvuran (1) — `dbo._ClearInvalidCOS`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o884250255"></a>
### `dbo._ClearEngagedAllCOS_NoTX` · P3
43 satır · SELECT×1 UPDATE×1 DELETE×1 EXEC×1 · 3 bağımlılık kaydı · ID 884250255 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharCOS`, `_ClearCOSInvItems`

- **P3 DÖNGÜ** — L19 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L12 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o900250312"></a>
### `dbo._ClearEntryTicketOldWinnerList` · P3
27 satır · SELECT×2 DELETE×2 · 2 bağımlılık kaydı · ID 900250312 · son DDL 2023-04-06

Başvurular — `_EntryTicketCandidatesList`, `_EntryTicketWinnerList`

- **P3 YILDIZ** — L6 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L5 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o916250369"></a>
### `dbo._ClearInvalidCOS` · P3
49 satır · SELECT×5 INSERT×1 DELETE×1 EXEC×2 · 6 bağımlılık kaydı · ID 916250369 · son DDL 2023-04-06

Başvurular — `CC`, `_Char`, `_CharCOS`, `dbo._CharCOS`, `dbo._ClearCOSEquipInvItems`, `dbo._ClearCOSInvItems`

- **P3 DÖNGÜ** — L30 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L24 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o932250426"></a>
### `dbo._ClearInvalidGuildMember` · P3
10 satır · SELECT×1 DELETE×1 · 3 bağımlılık kaydı · ID 932250426 · son DDL 2023-04-06

Başvurular — `GM`, `_Char`, `_GuildMember`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o948250483"></a>
### `dbo._ConvertPremiumExpTime` · P3
38 satır · SELECT×3 UPDATE×1 · 3 bağımlılık kaydı · ID 948250483 · son DDL 2023-04-06

Başvurular — `_refobjcommon`, `_refobjitem`, `_timedjob`

- **P3 DÖNGÜ** — L18 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L14 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o980250597"></a>
### `dbo._CopyNotice` · P3
48 satır · SELECT×7 INSERT×1 UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 980250597 · son DDL 2023-04-06

Başvurular — `_Notice`, `_Notice_Detail`

- **P3 OKUMA** — L21 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o964250540"></a>
### `dbo._COS_Naming` · İzle
14 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 964250540 · son DDL 2023-04-06

Başvurular — `_CharCOS`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o996250654"></a>
### `dbo._Delete_ConsignmentTrade_Invest_Rewareded` · İzle
6 satır · DELETE×1 · 1 bağımlılık kaydı · ID 996250654 · son DDL 2023-04-06

Başvurular — `_ConsignmentTrade_Invest`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1012250711"></a>
### `dbo._Delete_PathPositionRememberPathPatrol` · İzle
6 satır · DELETE×1 · 1 bağımlılık kaydı · ID 1012250711 · son DDL 2023-04-06

Başvurular — `_PathPositionRememberPathPatrol`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1044250825"></a>
### `dbo._DeleteCharCOS` · P3
50 satır · SELECT×2 UPDATE×1 EXEC×1 · 4 bağımlılık kaydı · ID 1044250825 · son DDL 2023-04-06

Başvurular — `DBO._CharCOS`, `DBO._RefObjCommon`, `_DeleteCharCOS_NoTX`, `_Items`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L29 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1028250768"></a>
### `dbo._DeleteCharCOS_NoTX` · İzle
23 satır · DELETE×1 EXEC×2 · 3 bağımlılık kaydı · ID 1028250768 · son DDL 2023-04-06

Başvurular — `DBO._CharCOS`, `_ClearCOSEquipInvItems`, `_ClearCOSInvItems`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1060250882"></a>
### `dbo._DeleteCharData_NoTX` · P2
173 satır · SELECT×5 INSERT×2 UPDATE×1 DELETE×14 EXEC×2 · 20 bağımlılık kaydı · ID 1060250882 · son DDL 2023-04-06

Başvurular — `DBO._Char`, `DBO._CharNameList`, `DBO._CharQuest`, `DBO._CharSkill`, `DBO._CharSkillMastery`, `DBO._DeletedChar`, `DBO._Friend`, `DBO._Inventory`, `DBO._Memo`, `DBO._TimedJob`, `DBO._User`, `DBO._staticavatar`, `F`, `_CharCOS`, `_DeleteCharCOS_NoTX`, `_Guild`, `_Guild_DelMember_NoTX`, `_Inventory`, `_InventoryForAvatar`, `_ItemPool`

- **P2 SQL137** — L138 · `Must declare the scalar variable "@charid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 DÖNGÜ** — L53 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L47 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1076250939"></a>
### `dbo._DeleteCharFestivalBalloonLevel` · P3
19 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1076250939 · son DDL 2023-04-06

Başvurular — `_CharFestivalBalloonLevel`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L6 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L4 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1092250996"></a>
### `dbo._DeleteCharPermanently` · P3
63 satır · SELECT×3 EXEC×1 · 4 bağımlılık kaydı · ID 1092250996 · son DDL 2023-04-06

Başvurular — `_Char`, `_DeleteCharPermanently_NoTX`, `_DeletedChar`, `_User`

- **P3 OKUMA** — L23 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L49 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1108251053"></a>
### `dbo._DeleteCharPermanently_Directly` · İzle
16 satır · SELECT×2 EXEC×2 · 4 bağımlılık kaydı · ID 1108251053 · son DDL 2023-04-06

Başvurular — `_Char`, `_DeleteCharPermanently`, `_DeleteCharTemporal`, `_User`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1124251110"></a>
### `dbo._DeleteCharPermanently_NoTX` · P2
334 satır · SELECT×10 INSERT×5 DELETE×35 EXEC×4 · 43 bağımlılık kaydı · ID 1124251110 · son DDL 2023-04-06

Başvurular — `DBO._Achievement`, `DBO._AchievementCondition`, `DBO._CharTitle`, `_BlockedPartyInviter`, `_BlockedWhisperers`, `_CharAlchemy_MK_Recipe`, `_CharCollectionBook`, `_CharCos`, `_CharFestivalBalloonLevel`, `_CharFestivalReceipt`, `_CharNewTrade`, `_CharQuest`, `_CharSkill`, `_CharSkillMastery`, `_CharTradeConflictJob`, `_CharTradeConflictJob_Kill`, `_CharTrijob`, `_CharTrijobSafeTrade`, `_DeletedChar`, `_Friend`, `_FriendGroup`, `_Guild`, `_Guild_DelMember_NoTX`, `_InvCos`, `_Inventory`, `_InventoryForAvatar`, `_ItemPool`, `_Items`, `_Memo`, `_MemoBlock`, `_RefObjCommon`, `_RemoveClientConfig`, `_STRG_DEL_ITEM_NoTX`, `_TRAINING_CAMP_DELMEMBER_NoTX`, `_TimedJob`, `_TradeBagInventory`, `_TradeEquipInventory`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`, `_User`, `_char`, `_staticavatar`

- **P2 SQL137** — L227 · `Must declare the scalar variable "@charid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 DÖNGÜ** — L23 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L45 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L12 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1140251167"></a>
### `dbo._DeleteCharTemporal` · P3
62 satır · SELECT×1 INSERT×1 UPDATE×2 · 7 bağımlılık kaydı · ID 1140251167 · son DDL 2023-04-06

Başvurular — `CC`, `_Char`, `_CharCOS`, `_DeletedChar`, `_Inventory`, `_Items`, `_RefObjCommon`

- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L23 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1156251224"></a>
### `dbo._DeleteCharTitle` · P3
20 satır · DELETE×1 · 1 bağımlılık kaydı · ID 1156251224 · son DDL 2023-04-06

Başvurular — `_CharTitle`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1172251281"></a>
### `dbo._DeleteCharTrijobSafeTradeData` · İzle
13 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1172251281 · son DDL 2023-04-06

Başvurular — `_CharTrijobSafeTrade`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1204251395"></a>
### `dbo._DeleteChestItem` · P3
45 satır · SELECT×6 DELETE×1 EXEC×2 · 3 bağımlılık kaydı · ID 1204251395 · son DDL 2023-04-06

Başvurular — `_Chest`, `_GETJID_BY_CHARNAME`, `_STRG_FREE_ITEM_NoTX`

- **P3 İŞLEM** — L21 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1188251338"></a>
### `dbo._DeleteClientConfig` · İzle
7 satır · DELETE×1 · 1 bağımlılık kaydı · ID 1188251338 · son DDL 2023-04-06

Başvurular — `_ClientConfig`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1220251452"></a>
### `dbo._DeletedCharNameForReuse` · İzle
64 satır · SELECT×3 DELETE×4 · 4 bağımlılık kaydı · ID 1220251452 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharNameList`, `_KeepDelCharName`, `_RefShardContentConfig`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1252251566"></a>
### `dbo._DeletedCharNameForReuse_1` · İzle
53 satır · SELECT×3 DELETE×3 · 4 bağımlılık kaydı · ID 1252251566 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharNameList`, `_KeepDelCharName`, `_RefShardContentConfig`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1268251623"></a>
### `dbo._DeleteEventBuffReceipt` · P3
9 satır · DML işareti yok · 1 bağımlılık kaydı · ID 1268251623 · son DDL 2023-04-06

Başvurular — `_EventBuffReceipt`

- **P3 SATIR** — L5 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.

<a id="o1236251509"></a>
### `dbo._DeleteGPHistory` · P3
15 satır · SELECT×2 DELETE×1 · 2 bağımlılık kaydı · ID 1236251509 · son DDL 2023-04-06

Başvurular — `_GPHistory`, `_Guild`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1284251680"></a>
### `dbo._DeleteInventoryItem` · P3
17 satır · SELECT×3 EXEC×1 · 2 bağımlılık kaydı · ID 1284251680 · son DDL 2023-04-06

Başvurular — `_Char`, `_STRG_DEL_ITEM`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1300251737"></a>
### `dbo._DeleteItemChest` · P3
68 satır · SELECT×10 INSERT×2 UPDATE×1 DELETE×2 · 8 bağımlılık kaydı · ID 1300251737 · son DDL 2023-04-06

Başvurular — `_Char`, `_Chest`, `_ChestInfo`, `_DeleteItemChestLog`, `_ItemPool`, `_Items`, `_RefObjCommon`, `_User`

- **P3 YILDIZ** — L5 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1316251794"></a>
### `dbo._DeleteMemoBlock` · İzle
13 satır · DELETE×1 · 1 bağımlılık kaydı · ID 1316251794 · son DDL 2023-04-06

Başvurular — `_MemoBlock`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1348251908"></a>
### `dbo._DeleteNotice` · P3
38 satır · SELECT×6 DELETE×1 EXEC×1 · 2 bağımlılık kaydı · ID 1348251908 · son DDL 2023-04-06

Başvurular — `_DeleteNotice_Detail`, `_Notice`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L6 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1332251851"></a>
### `dbo._DeleteNotice_Detail` · P3
59 satır · SELECT×7 UPDATE×1 DELETE×2 · 1 bağımlılık kaydı · ID 1332251851 · son DDL 2023-04-06

Başvurular — `_Notice_Detail`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1380252022"></a>
### `dbo._DeleteOldTrijobData` · P3
7 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1380252022 · son DDL 2023-04-06

Başvurular — `_OldTrijob`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1396252079"></a>
### `dbo._DeleteServerEventReward` · İzle
19 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1396252079 · son DDL 2023-04-06

Başvurular — `_ServerEventReward`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1412252136"></a>
### `dbo._DelExpiredRentItemInStorage` · P2
228 satır · SELECT×21 INSERT×10 UPDATE×1 DELETE×9 · 12 bağımlılık kaydı · ID 1412252136 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._LogEventItem`, `_Chest`, `_EquipInvCos`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_InventoryForAvatar`, `_ItemPool`, `_Items`, `_RentItemInfo`, `_TempChest`, `_TradeEquipInventory`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._LogEventItem` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L144 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1428252193"></a>
### `dbo._EditCharPK` · P3
16 satır · SELECT×3 UPDATE×1 · 1 bağımlılık kaydı · ID 1428252193 · son DDL 2023-04-06

Başvurular — `_Char`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1444252250"></a>
### `dbo._EditCharStat` · P3
35 satır · SELECT×3 UPDATE×2 · 2 bağımlılık kaydı · ID 1444252250 · son DDL 2023-04-06

Başvurular — `_Char`, `_GuildMember`

- **P3 OKUMA** — L18 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1460252307"></a>
### `dbo._EditGMChar` · P3
77 satır · SELECT×5 UPDATE×1 EXEC×14 · 7 bağımlılık kaydı · ID 1460252307 · son DDL 2023-04-06

Başvurular — `_ADD_ITEM_EXTERN`, `_AccountJID`, `_Char`, `_InitCharStat`, `_Inventory`, `_SMC_DEL_ITEM`, `_User`

- **P3 DÖNGÜ** — L36 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L30 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1476252364"></a>
### `dbo._EditGuildStat` · İzle
18 satır · SELECT×2 UPDATE×1 · 1 bağımlılık kaydı · ID 1476252364 · son DDL 2023-04-06

Başvurular — `_guild`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1492252421"></a>
### `dbo._EditItemUpgradeNReinforceRatio` · P3
62 satır · SELECT×6 INSERT×1 UPDATE×2 · 3 bağımlılık kaydı · ID 1492252421 · son DDL 2023-04-06

Başvurular — `_OffsetItemUpgradeNReinforceRatio`, `_OffsetItemUpgradeNReinforceRatio_Backup`, `_RefItemUpgradeNReinforceRatio`

- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1524252535"></a>
### `dbo._EXCHANGE_ITEM_BY_COUPON` · P3
316 satır · SELECT×15 INSERT×21 UPDATE×4 DELETE×2 MERGE×1 EXEC×2 · 11 bağımlılık kaydı · ID 1524252535 · son DDL 2023-04-06

Başvurular — `_Char`, `_ExchangeItem_Payment_Data`, `_Inventory`, `_Items`, `_RefGift_ExchangeCoupon`, `_RefGift_ExchangeItem`, `_RefObjCommon`, `_RefRentItem`, `_RentIteminfo`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_DEL_ITEM_NoTX`

- **P3 DÖNGÜ** — L179 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L32 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L306 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L165 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L29 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1508252478"></a>
### `dbo._ExchangeTestClientData` · P3
195 satır · SELECT×5 UPDATE×4 EXEC×2 · 6 bağımlılık kaydı · ID 1508252478 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharStorage`, `_FindRefObjCommonID`, `_RefObjChar`, `_RefObjCommon`, `_SelectRandomEquip`

- **P3 DÖNGÜ** — L98 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1556252649"></a>
### `dbo._ExistsServiceOffRentItem` · P3
13 satır · SELECT×1 · 2 bağımlılık kaydı · ID 1556252649 · son DDL 2023-04-06

Başvurular — `_Items`, `_RefRentItem`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1540252592"></a>
### `dbo._ExpandChestSlot` · P3
26 satır · SELECT×4 INSERT×2 · 2 bağımlılık kaydı · ID 1540252592 · son DDL 2023-04-06

Başvurular — `_Chest`, `_RefDummySlot`

- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L18 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1572252706"></a>
### `dbo._FillTestClientData` · P3
135 satır · SELECT×12 EXEC×4 · 3 bağımlılık kaydı · ID 1572252706 · son DDL 2023-04-06

Başvurular — `Tab_RefNest`, `_Char`, `_ExchangeTestClientData`

- **P3 DÖNGÜ** — L31 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L62 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L16 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1588252763"></a>
### `dbo._FIND_FIRST_EMPTY_SLOTINDEX_INVENTORY` · İzle
20 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1588252763 · son DDL 2023-04-06

Başvurular — `_Inventory`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1620252877"></a>
### `dbo._FIND_FIRST_EMPTY_SLOTINDEX_INVENTORY_COS` · İzle
20 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1620252877 · son DDL 2023-04-06

Başvurular — `_Invcos`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1604252820"></a>
### `dbo._FindRefObjCommonID` · İzle
37 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1604252820 · son DDL 2023-04-06

Başvurular — `_RefObjCommon`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1636252934"></a>
### `dbo._FindRefShopTab` · İzle
8 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1636252934 · son DDL 2023-07-13

Başvurular — `_RefShopTab`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1652252991"></a>
### `dbo._FindString` · P3
32 satır · DML işareti yok · 0 bağımlılık kaydı · ID 1652252991 · son DDL 2023-04-06

- **P3 DÖNGÜ** — L22 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o1668253048"></a>
### `dbo._FleaMarketNetworkDeleteCharAll` · P3
17 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1668253048 · son DDL 2023-04-06

Başvurular — `_FleaMarketNetwork`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1684253105"></a>
### `dbo._FleaMarketNetworkDeleteOne` · P3
18 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1684253105 · son DDL 2023-04-06

Başvurular — `_FleaMarketNetwork`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1700253162"></a>
### `dbo._FleaMarketNetworkInsert` · P3
30 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1700253162 · son DDL 2023-04-06

Başvurular — `_FleaMarketNetwork`

- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L14 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1716253219"></a>
### `dbo._FleaMarketNetworkUpdateCash` · P3
19 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1716253219 · son DDL 2023-04-06

Başvurular — `_FleaMarketNetwork`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1732253276"></a>
### `dbo._FleaMarketNetworkUpdateState` · P3
19 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1732253276 · son DDL 2023-04-06

Başvurular — `_FleaMarketNetwork`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1748253333"></a>
### `dbo._FN_ADD_INITIAL_AVATAR` · İzle
36 satır · SELECT×1 INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 1748253333 · son DDL 2023-04-06

Başvurular — `_InventoryForAvatar`, `_STRG_ALLOC_ITEM_NoTX`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1764253390"></a>
### `dbo._FN_ADD_INITIAL_COS_EQUIP` · P3
42 satır · SELECT×1 INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 1764253390 · son DDL 2023-04-06

Başvurular — `_EquipInvCos`, `_STRG_ALLOC_ITEM_NoTX`

- **P3 YILDIZ** — L12 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1780253447"></a>
### `dbo._FN_ADD_INITIAL_EQUIP` · İzle
35 satır · SELECT×1 INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 1780253447 · son DDL 2023-04-06

Başvurular — `_Inventory`, `_STRG_ALLOC_ITEM_NoTX`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1812253561"></a>
### `dbo._FN_ADD_INITIAL_INVENTORY_ITEM` · P3
97 satır · SELECT×4 INSERT×1 EXEC×1 · 4 bağımlılık kaydı · ID 1812253561 · son DDL 2023-04-06

Başvurular — `_Inventory`, `_RefObjCommon`, `_RefObjItem`, `_STRG_ALLOC_ITEM_NoTX`

- **P3 OKUMA** — L29 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L14 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1796253504"></a>
### `dbo._ForceDeleteCharacter` · P3
40 satır · SELECT×7 EXEC×1 · 4 bağımlılık kaydı · ID 1796253504 · son DDL 2023-04-06

Başvurular — `_DeleteCharPermanently_NoTX`, `_GuildMember`, `_User`, `_char`

- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L28 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1828253618"></a>
### `dbo._FortressOccupyCountUpdate` · İzle
14 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1828253618 · son DDL 2023-04-06

Başvurular — `_SiegeFortress`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1844253675"></a>
### `dbo._FortressOccupyRewardFlagUpdate` · P3
22 satır · UPDATE×2 · 1 bağımlılık kaydı · ID 1844253675 · son DDL 2023-04-06

Başvurular — `_SiegeFortress`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1860253732"></a>
### `dbo._FortressOccupyRewardForSMC` · P3
50 satır · SELECT×6 INSERT×1 DELETE×1 · 2 bağımlılık kaydı · ID 1860253732 · son DDL 2023-04-06

Başvurular — `_SiegeFortressOccupyReward`, `dbo._SiegeFortressOccupyReward`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L14 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1876253789"></a>
### `dbo._Friend_Add` · P3
56 satır · SELECT×6 INSERT×2 · 2 bağımlılık kaydı · ID 1876253789 · son DDL 2023-04-06

Başvurular — `_Char`, `_Friend`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L39 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1892253846"></a>
### `dbo._Friend_Remove` · P3
24 satır · DELETE×2 · 1 bağımlılık kaydı · ID 1892253846 · son DDL 2023-04-06

Başvurular — `_Friend`

- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1908253903"></a>
### `dbo._FriendGroupAdd` · P3
25 satır · SELECT×3 INSERT×1 · 1 bağımlılık kaydı · ID 1908253903 · son DDL 2023-04-06

Başvurular — `_FriendGroup`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1940254017"></a>
### `dbo._FriendGroupAddMember` · P3
16 satır · SELECT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 1940254017 · son DDL 2023-04-06

Başvurular — `_Friend`, `_FriendGroup`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1924253960"></a>
### `dbo._FriendGroupDel` · P3
26 satır · UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 1924253960 · son DDL 2023-04-06

Başvurular — `_Friend`, `_FriendGroup`

- **P3 İŞLEM** — L10 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1956254074"></a>
### `dbo._GameWorldInitialize` · P3
6 satır · DML işareti yok · 1 bağımlılık kaydı · ID 1956254074 · son DDL 2023-04-06

Başvurular — `_CharInstanceworldData`

- **P3 SATIR** — L6 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.

<a id="o1972254131"></a>
### `dbo._GameWorldInstanceCreate` · P3
41 satır · UPDATE×1 DELETE×1 · 1 bağımlılık kaydı · ID 1972254131 · son DDL 2023-04-06

Başvurular — `_CharInstanceworldData`

- **P3 İŞLEM** — L14 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1988254188"></a>
### `dbo._GameWorldInstanceEntrance` · İzle
21 satır · SELECT×2 UPDATE×2 · 1 bağımlılık kaydı · ID 1988254188 · son DDL 2023-04-06

Başvurular — `_CharInstanceworldData`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2004254245"></a>
### `dbo._GameWorldInstanceLeave` · İzle
5 satır · DELETE×1 · 1 bağımlılık kaydı · ID 2004254245 · son DDL 2023-04-06

Başvurular — `_CharInstanceworldData`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2020254302"></a>
### `dbo._GET_GUILD_GOLD` · P3
9 satır · SELECT×1 · 1 bağımlılık kaydı · ID 2020254302 · son DDL 2023-04-06

Başvurular — `_Guild`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2036254359"></a>
### `dbo._GET_REMAIN_SILK` · P2
9 satır · EXEC×1 · 1 bağımlılık kaydı · ID 2036254359 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.dbo._GETSILKDATAFORGAMESERVER`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.dbo._GETSILKDATAFORGAMESERVER` için ortam eşlemesini doğrula.

<a id="o2052254416"></a>
### `dbo._GET_USER_GOLD` · P3
9 satır · SELECT×1 · 1 bağımlılık kaydı · ID 2052254416 · son DDL 2023-04-06

Başvurular — `_AccountJID`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2068254473"></a>
### `dbo._GetAllFreeAccessBanLvl` · P3
15 satır · SELECT×2 DELETE×1 · 1 bağımlılık kaydı · ID 2068254473 · son DDL 2023-04-06

Başvurular — `_FreeAccessBanLvl`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2084254530"></a>
### `dbo._GetAvatarInventoryItem` · P3
17 satır · SELECT×2 · 3 bağımlılık kaydı · ID 2084254530 · son DDL 2023-04-06

Başvurular — `_Char`, `_InventoryForAvatar`, `_Items`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2100254587"></a>
### `dbo._GetAvatarInventoryItemBySerial` · İzle
6 satır · SELECT×1 · 0 bağımlılık kaydı · ID 2100254587 · son DDL 2023-04-06

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2116254644"></a>
### `dbo._GetCharIDByName` · P3
9 satır · SELECT×1 · 1 bağımlılık kaydı · ID 2116254644 · son DDL 2023-04-06

Başvurular — `_Char`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o771110"></a>
### `dbo._GetCharIDByNonDeleteName` · P3
14 satır · SELECT×1 · 2 bağımlılık kaydı · ID 771110 · son DDL 2023-04-06

Başvurular — `_Char`, `_DeletedChar`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o32771224"></a>
### `dbo._GetCharTrainingCamp` · P3
16 satır · SELECT×2 · 2 bağımlılık kaydı · ID 32771224 · son DDL 2023-04-06

Başvurular — `_Char`, `_TrainingCampMember`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GetCharTrainingCamp_ISROR` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o48771281"></a>
### `dbo._GetCharTrainingCamp_ISROR` · P3
16 satır · SELECT×2 · 2 bağımlılık kaydı · ID 48771281 · son DDL 2023-04-06

Başvurular — `_Char`, `_TrainingCampMember`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GetCharTrainingCamp` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o64771338"></a>
### `dbo._GetChestItem` · P3
63 satır · SELECT×4 INSERT×1 · 5 bağımlılık kaydı · ID 64771338 · son DDL 2023-04-06

Başvurular — `DBO._AccountJID`, `DBO._Char`, `DBO._Chest`, `DBO._Items`, `DBO._User`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L63 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o80771395"></a>
### `dbo._GetChestItemBySerial` · İzle
5 satır · SELECT×1 · 0 bağımlılık kaydı · ID 80771395 · son DDL 2023-04-06

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o96771452"></a>
### `dbo._GetCrestInitFlag` · İzle
15 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 96771452 · son DDL 2023-04-06

Başvurular — `_CrestInitFlag`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o112771509"></a>
### `dbo._GetEngagedCOSID` · P3
14 satır · SELECT×2 · 2 bağımlılık kaydı · ID 112771509 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharCOS`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o128771566"></a>
### `dbo._GetFatigueForShard` · İzle
17 satır · SELECT×2 INSERT×1 · 1 bağımlılık kaydı · ID 128771566 · son DDL 2023-04-06

Başvurular — `_Fatigue_For_Shard`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o144771623"></a>
### `dbo._GetFlagWorldTotalCoins` · P3
21 satır · SELECT×3 · 1 bağımlılık kaydı · ID 144771623 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_SHARD.dbo._FlagWorld_CoinRewardLog`

- **P3 YILDIZ** — L8 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o160771680"></a>
### `dbo._GetFortressOccupyReward` · P3
19 satır · SELECT×2 · 2 bağımlılık kaydı · ID 160771680 · son DDL 2023-04-06

Başvurular — `dbo._SiegeFortress`, `dbo._SiegeFortressOccupyReward`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o176771737"></a>
### `dbo._GetGoldTraceOffset` · P3
16 satır · SELECT×1 · 2 bağımlılık kaydı · ID 176771737 · son DDL 2023-04-06

Başvurular — `_GoldTrace`, `dbo._GetSumTotalGold_`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o192771794"></a>
### `dbo._GetGuildChestItem` · P3
21 satır · SELECT×3 · 3 bağımlılık kaydı · ID 192771794 · son DDL 2023-04-06

Başvurular — `DBO._Guild`, `DBO._GuildChest`, `DBO._Items`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o208771851"></a>
### `dbo._GetGuildChestItemBySerial` · İzle
7 satır · SELECT×1 · 0 bağımlılık kaydı · ID 208771851 · son DDL 2023-04-06

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o224771908"></a>
### `dbo._GETGUILDID_BY_GUILDNAME` · P3
11 satır · SELECT×1 · 1 bağımlılık kaydı · ID 224771908 · son DDL 2023-04-06

Başvurular — `_Guild`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o240771965"></a>
### `dbo._GetGuildLogForType` · P3
105 satır · SELECT×6 · 3 bağımlılık kaydı · ID 240771965 · son DDL 2023-04-06

Başvurular — `_GuildLogGuildChest`, `_GuildLogGuildMain`, `_GuildLogGuildPoint`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o288772136"></a>
### `dbo._GetInventoryItem` · P3
15 satır · SELECT×2 · 3 bağımlılık kaydı · ID 288772136 · son DDL 2023-04-06

Başvurular — `_Char`, `_Inventory`, `_Items`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o256772022"></a>
### `dbo._GetInventoryItemBySerial` · İzle
6 satır · SELECT×1 · 0 bağımlılık kaydı · ID 256772022 · son DDL 2023-04-06

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o304772193"></a>
### `dbo._GetItemList` · P3
29 satır · SELECT×3 · 2 bağımlılık kaydı · ID 304772193 · son DDL 2023-04-06

Başvurular — `_Inventory`, `_char`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o272772079"></a>
### `dbo._GETJID_BY_CHARNAME` · P3
26 satır · SELECT×5 · 2 bağımlılık kaydı · ID 272772079 · son DDL 2023-04-06

Başvurular — `_User`, `_char`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o336772307"></a>
### `dbo._GetLatestItemSerial` · İzle
4 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 336772307 · son DDL 2023-04-06

Başvurular — `_LatestItemSerial`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o368772421"></a>
### `dbo._GetLatestOpenMarketPersnalID` · P3
16 satır · SELECT×3 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 368772421 · son DDL 2023-04-06

Başvurular — `_LastestOpenMarketPesnalID`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o352772364"></a>
### `dbo._GetLatestRegionID` · P3
7 satır · SELECT×1 · 1 bağımlılık kaydı · ID 352772364 · son DDL 2023-04-06

Başvurular — `_Char`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o400772535"></a>
### `dbo._GetNeededSlotCountByBuyPackageItem` · P3
72 satır · SELECT×2 EXEC×1 · 3 bağımlılık kaydı · ID 400772535 · son DDL 2023-07-13

Başvurular — `_GetScrapItemCount`, `_RefObjCommon`, `_RefScrapOfPackageItem`

- **P3 OKUMA** — L29 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o432772649"></a>
### `dbo._GetNPCPosByCodeName` · İzle
51 satır · SELECT×4 · 4 bağımlılık kaydı · ID 432772649 · son DDL 2023-04-06

Başvurular — `Tab_RefHive`, `Tab_RefNest`, `Tab_RefTactics`, `_RefObjCommon`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o416772592"></a>
### `dbo._GetObjCountry` · İzle
17 satır · SELECT×1 · 1 bağımlılık kaydı · ID 416772592 · son DDL 2023-04-06

Başvurular — `_RefObjCommon`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o448772706"></a>
### `dbo._GetOldTrijobData` · P3
25 satır · SELECT×2 · 1 bağımlılık kaydı · ID 448772706 · son DDL 2023-04-06

Başvurular — `_OldTrijob`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o464772763"></a>
### `dbo._GetRankForType` · P3
29 satır · SELECT×3 · 3 bağımlılık kaydı · ID 464772763 · son DDL 2023-04-06

Başvurular — `DBO._RankingForGold`, `DBO._RankingForGuild`, `DBO._RankingForLevel`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L9 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o480772820"></a>
### `dbo._GetRechargeSystemTimedJob` · P3
6 satır · SELECT×1 · 1 bağımlılık kaydı · ID 480772820 · son DDL 2023-04-06

Başvurular — `_TimedJob`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o496772877"></a>
### `dbo._GetRecvWebCashItemHistory` · P2
55 satır · SELECT×6 · 2 bağımlılık kaydı · ID 496772877 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.DBO.WEB_ITEM_GIVE_LIST`, `SILKROAD_R_SHARD.dbo._Char`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.DBO.WEB_ITEM_GIVE_LIST` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L52 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o512772934"></a>
### `dbo._GetRecvWebCashItemHistory_ISROR` · P2
55 satır · SELECT×3 INSERT×1 EXEC×1 · 3 bağımlılık kaydı · ID 512772934 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.DBO._GetRecvWebCashItemHistory`, `SILKROAD_R_ACCOUNT.DBO._RecvWebCashItemHistory`, `SILKROAD_R_SHARD.dbo._Char`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.DBO._GetRecvWebCashItemHistory`, `SILKROAD_R_ACCOUNT.DBO._RecvWebCashItemHistory` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o528772991"></a>
### `dbo._GetRecvWebCashItemHistory_NEW` · P2
55 satır · SELECT×3 INSERT×1 EXEC×1 · 3 bağımlılık kaydı · ID 528772991 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.DBO._GetRecvWebCashItemHistory`, `SILKROAD_R_ACCOUNT.DBO._RecvWebCashItemHistory`, `dbo._Char`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.DBO._GetRecvWebCashItemHistory`, `SILKROAD_R_ACCOUNT.DBO._RecvWebCashItemHistory` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o576773162"></a>
### `dbo._GetRefShopsLinkage` · İzle
20 satır · SELECT×2 · 8 bağımlılık kaydı · ID 576773162 · son DDL 2023-04-06

Başvurular — `_RefMappingShopGroup`, `_RefMappingShopWithTab`, `_RefObjCommon`, `_RefScrapOfPackageItem`, `_RefShop`, `_RefShopGoods`, `_RefShopGroup`, `_RefShopTab`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o560773105"></a>
### `dbo._GetRefSkillGroupID` · İzle
6 satır · SELECT×1 · 1 bağımlılık kaydı · ID 560773105 · son DDL 2023-04-06

Başvurular — `_RefSkillGroup`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o544773048"></a>
### `dbo._GetRefSkillID` · İzle
7 satır · SELECT×1 · 1 bağımlılık kaydı · ID 544773048 · son DDL 2023-04-06

Başvurular — `_RefSkill`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o592773219"></a>
### `dbo._GetReward_ConsignmentTrade` · P3
106 satır · SELECT×7 · 2 bağımlılık kaydı · ID 592773219 · son DDL 2023-04-06

Başvurular — `_ConsignmentTrade_Invest`, `_ConsignmentTrade_Progress`

- **P3 YILDIZ** — L40 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o608773276"></a>
### `dbo._GetScrapItemCount` · P3
13 satır · SELECT×1 · 1 bağımlılık kaydı · ID 608773276 · son DDL 2023-04-06

Başvurular — `_RefScrapOfPackageItem`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o640773390"></a>
### `dbo._GetSilkHistory` · P3
54 satır · EXEC×1 · 0 bağımlılık kaydı · ID 640773390 · son DDL 2023-04-06

- **P3 DİNAMİK** — L54 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.

<a id="o624773333"></a>
### `dbo._GetSroMacroData_Hunting` · İzle
10 satır · SELECT×2 · 2 bağımlılık kaydı · ID 624773333 · son DDL 2023-04-06

Başvurular — `_Char`, `_sroMacroconfigHunting`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o672773504"></a>
### `dbo._GetSroMacroData_Potion` · İzle
10 satır · SELECT×2 · 2 bağımlılık kaydı · ID 672773504 · son DDL 2023-04-06

Başvurular — `_Char`, `_SroMacroconfigPotion`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o688773561"></a>
### `dbo._GetSroMacroData_Skill` · İzle
92 satır · SELECT×15 · 5 bağımlılık kaydı · ID 688773561 · son DDL 2023-04-06

Başvurular — `_Char`, `_Inventory`, `_Items`, `_RefObjCommon`, `_SroMacroConfigSkill`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o704773618"></a>
### `dbo._GetStyria_Statistics` · P2
14 satır · SELECT×1 · 4 bağımlılık kaydı · ID 704773618 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._LogEventChar`, `_Char`, `_User`, `_UserTradeConflictJob`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._LogEventChar` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o720773675"></a>
### `dbo._GetSurvivalPVPHallOfFame_LastSurviving` · P3
35 satır · SELECT×3 INSERT×2 · 2 bağımlılık kaydı · ID 720773675 · son DDL 2023-04-06

Başvurular — `dbo._Char`, `dbo._SurvivalPVPHallOfFame_LastSurviving`

- **P3 OKUMA** — L22 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L34 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o736773732"></a>
### `dbo._GetSurvivalPVPHallOfFame_LastSurviving_ALL` · P3
7 satır · SELECT×1 · 1 bağımlılık kaydı · ID 736773732 · son DDL 2023-04-06

Başvurular — `dbo._SurvivalPVPHallOfFame_LastSurviving`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o752773789"></a>
### `dbo._GetSurvivalPVPHallOfFame_LastSurviving_Char_SMC` · P3
66 satır · SELECT×7 INSERT×1 · 2 bağımlılık kaydı · ID 752773789 · son DDL 2023-04-06

Başvurular — `DBO._Char`, `dbo._SurvivalPVPHallOfFame_LastSurviving`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L39 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o768773846"></a>
### `dbo._GetSurvivalPVPHallOfFame_PartyMatching` · P3
35 satır · SELECT×3 INSERT×2 · 2 bağımlılık kaydı · ID 768773846 · son DDL 2023-04-06

Başvurular — `dbo._Char`, `dbo._SurvivalPVPHallOfFame_PartyMatching`

- **P3 OKUMA** — L22 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L34 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o784773903"></a>
### `dbo._GetSurvivalPVPHallOfFame_PartyMatching_ALL` · P3
7 satır · SELECT×1 · 1 bağımlılık kaydı · ID 784773903 · son DDL 2023-04-06

Başvurular — `dbo._SurvivalPVPHallOfFame_PartyMatching`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o800773960"></a>
### `dbo._GetSurvivalPVPHallOfFame_PartyMatching_Char_SMC` · P3
66 satır · SELECT×7 INSERT×1 · 2 bağımlılık kaydı · ID 800773960 · son DDL 2023-04-06

Başvurular — `DBO._Char`, `dbo._SurvivalPVPHallOfFame_PartyMatching`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L39 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o816774017"></a>
### `dbo._GetSurvivalPVPRecord_LastSurviving` · P3
37 satır · SELECT×2 INSERT×1 · 2 bağımlılık kaydı · ID 816774017 · son DDL 2023-04-06

Başvurular — `dbo._Char`, `dbo._SurvivalPVPRecord_LastSurviving`

- **P3 OKUMA** — L24 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L36 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o848774131"></a>
### `dbo._GetSurvivalPVPRecord_LastSurviving_All` · İzle
7 satır · SELECT×1 · 1 bağımlılık kaydı · ID 848774131 · son DDL 2023-04-06

Başvurular — `DBO._SurvivalPVPRecord_LastSurviving`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o832774074"></a>
### `dbo._GetSurvivalPVPRecord_LastSurviving_Char` · P3
9 satır · SELECT×1 · 1 bağımlılık kaydı · ID 832774074 · son DDL 2023-04-06

Başvurular — `dbo._SurvivalPVPRecord_PartyMatching`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GetSurvivalPVPRecord_PartyMatching_Char` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o864774188"></a>
### `dbo._GetSurvivalPVPRecord_LastSurviving_Char_SMC` · P3
66 satır · SELECT×7 INSERT×1 · 2 bağımlılık kaydı · ID 864774188 · son DDL 2023-04-06

Başvurular — `DBO._Char`, `dbo._SurvivalPVPRecord_LastSurviving`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L39 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o880774245"></a>
### `dbo._GetSurvivalPVPRecord_PartyMatching` · P3
39 satır · SELECT×3 INSERT×2 · 2 bağımlılık kaydı · ID 880774245 · son DDL 2023-04-06

Başvurular — `dbo._Char`, `dbo._SurvivalPVPRecord_PartyMatching`

- **P3 OKUMA** — L24 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L38 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o912774359"></a>
### `dbo._GetSurvivalPVPRecord_PartyMatching_All` · İzle
7 satır · SELECT×1 · 1 bağımlılık kaydı · ID 912774359 · son DDL 2023-04-06

Başvurular — `DBO._SurvivalPVPRecord_PartyMatching`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o896774302"></a>
### `dbo._GetSurvivalPVPRecord_PartyMatching_Char` · P3
9 satır · SELECT×1 · 1 bağımlılık kaydı · ID 896774302 · son DDL 2023-04-06

Başvurular — `dbo._SurvivalPVPRecord_PartyMatching`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GetSurvivalPVPRecord_LastSurviving_Char` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o928774416"></a>
### `dbo._GetSurvivalPVPRecord_PartyMatching_Char_SMC` · P3
66 satır · SELECT×7 INSERT×1 · 2 bağımlılık kaydı · ID 928774416 · son DDL 2023-04-06

Başvurular — `DBO._Char`, `dbo._SurvivalPVPRecord_PartyMatching`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L39 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o976774587"></a>
### `dbo._GetTradeConflictJobCount` · İzle
9 satır · SELECT×1 · 1 bağımlılık kaydı · ID 976774587 · son DDL 2023-04-06

Başvurular — `_UserTradeConflictJob`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o944774473"></a>
### `dbo._GetTradeConflictUserJob` · İzle
11 satır · SELECT×1 · 1 bağımlılık kaydı · ID 944774473 · son DDL 2023-04-06

Başvurular — `_UserTradeConflictJob`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o960774530"></a>
### `dbo._GetTradeInventoryItem` · P3
28 satır · SELECT×3 · 4 bağımlılık kaydı · ID 960774530 · son DDL 2023-04-06

Başvurular — `_Char`, `_Items`, `_TradeBagInventory`, `_TradeEquipInventory`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o992774644"></a>
### `dbo._GetTradeInventoryItemBySerial` · P2
74 satır · SELECT×5 · 4 bağımlılık kaydı · ID 992774644 · son DDL 2023-04-06

Başvurular — `_Char`, `_Items`, `_TradeBagInventory`, `_TradeEquipInventory`

- **P2 SQL137** — L72 · `Must declare the scalar variable "@itemid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L36 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1008774701"></a>
### `dbo._GetUserFestivalMaxScore` · P3
9 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1008774701 · son DDL 2023-04-06

Başvurular — `_UserFestivalScore`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L6 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1024774758"></a>
### `dbo._GetWebInventoryItemData_By_ReqIndex` · P3
24 satır · SELECT×5 · 1 bağımlılık kaydı · ID 1024774758 · son DDL 2023-04-06

Başvurular — `_BuyCashItemList_By_Web`

- **P3 OKUMA** — L16 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1040774815"></a>
### `dbo._GetWebInventoryItemData_By_ReqPage` · P3
67 satır · SELECT×8 · 1 bağımlılık kaydı · ID 1040774815 · son DDL 2023-04-06

Başvurular — `_BuyCashItemList_By_Web`

- **P3 OKUMA** — L31 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L36 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1056774872"></a>
### `dbo._GoldTracePerMin` · P3
30 satır · SELECT×5 INSERT×1 · 5 bağımlılık kaydı · ID 1056774872 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Char`, `_GoldTrace`, `_Guild`, `_GuildWar`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1088774986"></a>
### `dbo._Guild_AddMember` · P3
39 satır · SELECT×1 EXEC×2 · 3 bağımlılık kaydı · ID 1088774986 · son DDL 2023-04-06

Başvurular — `_Guild`, `_Guild_CanAddMember`, `_Guild_FnAddMember`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L25 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1072774929"></a>
### `dbo._Guild_CanAddMember` · P3
32 satır · SELECT×2 · 2 bağımlılık kaydı · ID 1072774929 · son DDL 2023-04-06

Başvurular — `_Char`, `_GuildMember`

- **P3 OKUMA** — L23 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1104775043"></a>
### `dbo._Guild_Create` · P3
52 satır · SELECT×1 INSERT×1 EXEC×3 · 5 bağımlılık kaydı · ID 1104775043 · son DDL 2023-04-06

Başvurular — `_Guild`, `_GuildMember`, `_Guild_CanAddMember`, `_Guild_FnAddMember`, `_Guild_IsExistingGuildName`

- **P3 KİMLİK** — L34 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L27 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1120775100"></a>
### `dbo._Guild_Delegate_Master` · P3
49 satır · SELECT×2 UPDATE×2 · 1 bağımlılık kaydı · ID 1120775100 · son DDL 2023-04-06

Başvurular — `_GuildMember`

- **P3 İŞLEM** — L29 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1152775214"></a>
### `dbo._Guild_DeleteChest_NoTX` · P3
35 satır · SELECT×1 DELETE×1 EXEC×1 · 2 bağımlılık kaydı · ID 1152775214 · son DDL 2023-04-06

Başvurular — `_GuildChest`, `_STRG_FREE_ITEM_NoTX`

- **P3 DÖNGÜ** — L15 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L10 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1136775157"></a>
### `dbo._Guild_DeleteGuild` · P3
36 satır · SELECT×1 EXEC×2 · 3 bağımlılık kaydı · ID 1136775157 · son DDL 2023-04-06

Başvurular — `_Guild_DeleteChest_NoTX`, `_Guild_DeleteGuild_NoTX`, `_SiegeFortressRequest`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1184775328"></a>
### `dbo._Guild_DeleteGuild_NoTX` · İzle
43 satır · SELECT×2 UPDATE×1 DELETE×3 · 5 bağımlılık kaydı · ID 1184775328 · son DDL 2023-04-06

Başvurular — `C`, `_Char`, `_Guild`, `_GuildCrest`, `_GuildMember`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1168775271"></a>
### `dbo._Guild_DelMember` · P3
30 satır · SELECT×2 EXEC×1 · 3 bağımlılık kaydı · ID 1168775271 · son DDL 2023-04-06

Başvurular — `_Guild`, `_GuildMember`, `_Guild_DelMember_NoTX`

- **P3 İŞLEM** — L19 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1216775442"></a>
### `dbo._Guild_DelMember_NoTX` · İzle
15 satır · UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 1216775442 · son DDL 2023-04-06

Başvurular — `_Char`, `_GuildMember`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1200775385"></a>
### `dbo._Guild_FnAddMember` · İzle
50 satır · INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 1200775385 · son DDL 2023-04-06

Başvurular — `_Char`, `_GuildMember`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1248775556"></a>
### `dbo._Guild_Is_Master_Candidators` · İzle
19 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1248775556 · son DDL 2023-04-06

Başvurular — `_char`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1232775499"></a>
### `dbo._Guild_IsExistingGuildName` · P3
21 satır · SELECT×2 · 2 bağımlılık kaydı · ID 1232775499 · son DDL 2023-04-06

Başvurular — `_Guild`, `_PreoccupancyName`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1264775613"></a>
### `dbo._Guild_Master_Election_Available` · İzle
21 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1264775613 · son DDL 2023-04-06

Başvurular — `_char`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1280775670"></a>
### `dbo._Guild_MatchHostileGuild` · P3
21 satır · INSERT×2 · 1 bağımlılık kaydı · ID 1280775670 · son DDL 2023-04-06

Başvurular — `_HostileGuild`

- **P3 İŞLEM** — L5 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1296775727"></a>
### `dbo._Guild_RefreshMemberStatus` · İzle
35 satır · UPDATE×5 · 1 bağımlılık kaydı · ID 1296775727 · son DDL 2023-04-06

Başvurular — `_GuildMember`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1312775784"></a>
### `dbo._Guild_ResetSiegeAuthority` · İzle
10 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1312775784 · son DDL 2023-04-06

Başvurular — `_GuildMember`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1328775841"></a>
### `dbo._GuildLog_DeleteLog` · P3
75 satır · SELECT×6 DELETE×3 · 4 bağımlılık kaydı · ID 1328775841 · son DDL 2023-04-06

Başvurular — `A`, `DBO._GuildLogGuildChest`, `DBO._GuildLogGuildMain`, `DBO._GuildLogGuildPoint`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1344775898"></a>
### `dbo._GuildWar_AccountCombatResult` · P3
47 satır · SELECT×1 UPDATE×4 · 2 bağımlılık kaydı · ID 1344775898 · son DDL 2023-04-06

Başvurular — `_GuildMember`, `_GuildWar`

- **P3 KİMLİK** — L47 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L15 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1392776069"></a>
### `dbo._GuildWar_Begin` · P3
28 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1392776069 · son DDL 2023-04-06

Başvurular — `_GuildWar`

- **P3 KİMLİK** — L28 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L17 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1360775955"></a>
### `dbo._GuildWar_EndOfWar` · P3
30 satır · SELECT×1 UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 1360775955 · son DDL 2023-04-06

Başvurular — `_Guild`, `_GuildWar`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1408776126"></a>
### `dbo._HLP_RemoveForeignkey` · P3
50 satır · SELECT×8 EXEC×2 · 0 bağımlılık kaydı · ID 1408776126 · son DDL 2023-04-06

- **P3 DÖNGÜ** — L14 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 DİNAMİK** — L21 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 İMLEÇ** — L8 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1376776012"></a>
### `dbo._IncreaseExploitCount` · P3
21 satır · SELECT×2 INSERT×2 UPDATE×2 · 2 bağımlılık kaydı · ID 1376776012 · son DDL 2023-04-06

Başvurular — `_Shuffle_Exploiters`, `_Shuffle_ExploitersByIP`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1456776297"></a>
### `dbo._InitCharStat` · İzle
20 satır · SELECT×1 UPDATE×2 · 2 bağımlılık kaydı · ID 1456776297 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharSkillMastery`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1424776183"></a>
### `dbo._InitDailyQuestStatus` · P3
18 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1424776183 · son DDL 2023-04-06

Başvurular — `_charquest`

- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1472776354"></a>
### `dbo._Initialize_All_Skill` · P2
227 satır · SELECT×23 INSERT×3 UPDATE×3 DELETE×1 EXEC×2 · 16 bağımlılık kaydı · ID 1472776354 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.DBO._LogInitializeCharSkill`, `SILKROAD_R_LOG.DBO._LogInitializeCharSkillMastery`, `SILKROAD_R_LOG.DBO._LogUseInitializeSkillItem`, `_Char`, `_CharSkill`, `_CharSkillMastery`, `_ClientConfig`, `_GetObjCountry`, `_Inventory`, `_Items`, `_RefCharDefault_Skill`, `_RefLevel`, `_RefObjCommon`, `_RefObjItem`, `_RefSkill`, `_STRG_DEL_ITEM_NoTX`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.DBO._LogInitializeCharSkill`, `SILKROAD_R_LOG.DBO._LogInitializeCharSkillMastery`, `SILKROAD_R_LOG.DBO._LogUseInitializeSkillItem` için ortam eşlemesini doğrula.
- **P3 KİMLİK** — L211 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L27 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L69 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L55 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1440776240"></a>
### `dbo._InitializeCharSkill_Invest_n_Withdraw` · P3
45 satır · SELECT×3 INSERT×1 UPDATE×2 DELETE×1 EXEC×2 · 6 bağımlılık kaydı · ID 1440776240 · son DDL 2023-04-06

Başvurular — `_CalcCharWithdrawSkill_n_Mastery`, `_CalcInvestedSP_Skill_n_Mastery`, `_Char`, `_CharSkill`, `_CharSkillMastery`, `_RefCharDefault_Skill`

- **P3 DÖNGÜ** — L24 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 YILDIZ** — L42 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L21 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1488776411"></a>
### `dbo._InitializeFreeAccessBanLvl` · P3
94 satır · SELECT×8 INSERT×1 DELETE×1 · 6 bağımlılık kaydı · ID 1488776411 · son DDL 2023-04-06

Başvurular — `_FreeAccessBanLvl`, `_TimedJob`, `_User`, `_refobjcommon`, `_refobjitem`, `dbo._DiffTime_CRTTIME_SQLTIME`

- **P3 DÖNGÜ** — L66 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L20 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L54 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1520776525"></a>
### `dbo._InitializeOffsetItemUpgradeNReinforceRatio` · P3
17 satır · SELECT×12 INSERT×1 · 1 bağımlılık kaydı · ID 1520776525 · son DDL 2023-04-06

Başvurular — `_OffsetItemUpgradeNReinforceRatio`

- **P3 SATIR** — L3 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.

<a id="o1504776468"></a>
### `dbo._InitializeServerEvent` · P3
43 satır · SELECT×3 INSERT×1 DELETE×2 · 3 bağımlılık kaydı · ID 1504776468 · son DDL 2023-04-06

Başvurular — `_RefServerEvent`, `_ServerEvent`, `_ServerEventReward`

- **P3 DÖNGÜ** — L26 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L20 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1536776582"></a>
### `dbo._InitializeSiegeFortressStruct` · P3
76 satır · SELECT×6 INSERT×1 DELETE×1 · 8 bağımlılık kaydı · ID 1536776582 · son DDL 2023-04-06

Başvurular — `_RefEventZone`, `_RefGame_World`, `_RefGame_World_Config`, `_RefObjChar`, `_RefObjCommon`, `_RefSiegeFortress`, `dbo._SiegeFortress`, `dbo._SiegeFortressStruct`

- **P3 DÖNGÜ** — L40 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L17 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L22 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1552776639"></a>
### `dbo._InitSiegeFortressStruct` · P3
48 satır · SELECT×3 UPDATE×1 · 3 bağımlılık kaydı · ID 1552776639 · son DDL 2023-04-06

Başvurular — `_RefObjChar`, `_RefObjCommon`, `_SiegeFortressStruct`

- **P3 DÖNGÜ** — L20 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L15 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1584776753"></a>
### `dbo._Insert_ClientConfig_ForPet` · P3
34 satır · SELECT×7 INSERT×5 · 1 bağımlılık kaydı · ID 1584776753 · son DDL 2023-04-06

Başvurular — `_ClientConfig`

- **P3 DÖNGÜ** — L18 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o1568776696"></a>
### `dbo._Insert_ConsignmentTrade` · P3
12 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1568776696 · son DDL 2023-04-06

Başvurular — `_ConsignmentTrade_Progress`

- **P3 KİMLİK** — L12 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o1600776810"></a>
### `dbo._Insert_PathPositionRememberPathPatrol` · P3
37 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1600776810 · son DDL 2023-04-06

Başvurular — `_PathPositionRememberPathPatrol`

- **P3 YILDIZ** — L16 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1616776867"></a>
### `dbo._InsertCharLevelSupportItem` · İzle
5 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1616776867 · son DDL 2023-04-06

Başvurular — `dbo._CharSupportItemByLevel`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1632776924"></a>
### `dbo._InsertCharTeleport` · P3
43 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1632776924 · son DDL 2023-04-06

Başvurular — `DBO._CharTeleport`

- **P3 İŞLEM** — L14 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1648776981"></a>
### `dbo._InsertCharTitle` · P2
60 satır · SELECT×5 INSERT×3 EXEC×1 · 5 bağımlılık kaydı · ID 1648776981 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.dbo.TB_User`, `SILKROAD_R_ACCOUNT.dbo._Rigid_AddSilk_By_PortalJID`, `_CharTitle`, `_RefTitle`, `_User`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.dbo.TB_User`, `SILKROAD_R_ACCOUNT.dbo._Rigid_AddSilk_By_PortalJID` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L14 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1664777038"></a>
### `dbo._InsertCharTrijobSafeTradeData` · İzle
34 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1664777038 · son DDL 2023-04-06

Başvurular — `_CharTrijobSafeTrade`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1680777095"></a>
### `dbo._InsertCreateNewSroMacro_Hunting` · P3
11 satır · SELECT×2 INSERT×1 · 2 bağımlılık kaydı · ID 1680777095 · son DDL 2023-04-06

Başvurular — `_Char`, `_SroMacroConfigHunting`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1712777209"></a>
### `dbo._InsertCreateNewSroMacro_Potion` · P3
11 satır · SELECT×2 INSERT×1 · 2 bağımlılık kaydı · ID 1712777209 · son DDL 2023-04-06

Başvurular — `_Char`, `_SroMacroConfigPotion`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1696777152"></a>
### `dbo._InsertCreateNewSroMacro_Skill` · P3
11 satır · SELECT×2 INSERT×1 · 2 bağımlılık kaydı · ID 1696777152 · son DDL 2023-04-06

Başvurular — `_Char`, `_SroMacroConfigSkill`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1744777323"></a>
### `dbo._InsertDefaultScheduleSetting` · İzle
233 satır · SELECT×24 INSERT×87 DELETE×1 · 2 bağımlılık kaydı · ID 1744777323 · son DDL 2023-04-06

Başvurular — `_RefScheduleDefine`, `_Schedule`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1728777266"></a>
### `dbo._InsertDummySlotForExtention` · P3
46 satır · SELECT×2 INSERT×1 DELETE×1 · 3 bağımlılık kaydı · ID 1728777266 · son DDL 2023-04-06

Başvurular — `_Char`, `_Inventory`, `_RefDummySlot`

- **P3 İŞLEM** — L28 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1776777437"></a>
### `dbo._InsertEndQuestinCharByName` · P3
19 satır · SELECT×5 INSERT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 1776777437 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharQuest`, `_RefQuest`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1760777380"></a>
### `dbo._InsertEntryTicketCandidatesList` · P3
19 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1760777380 · son DDL 2023-04-06

Başvurular — `_EntryTicketCandidatesList`

- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1792777494"></a>
### `dbo._InsertEntryTicketDrawingList` · P3
21 satır · SELECT×1 INSERT×1 · 2 bağımlılık kaydı · ID 1792777494 · son DDL 2023-04-06

Başvurular — `_EntryTicketDrawingList`, `_RefEntryTicket`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L5 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1856777722"></a>
### `dbo._InsertEntryTicketWinnerList` · P3
39 satır · SELECT×3 INSERT×1 · 4 bağımlılık kaydı · ID 1856777722 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_EntryTicketWinnerList`, `_RefEntryTicket`, `_RefObjCommon`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1840777665"></a>
### `dbo._InsertFreeAccessBanLvl_CashItemUsed` · P2
25 satır · SELECT×1 INSERT×2 · 2 bağımlılık kaydı · ID 1840777665 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.DBO._FreeAccess`, `_FreeAccessBanLvl`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.DBO._FreeAccess` için ortam eşlemesini doğrula.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o1808777551"></a>
### `dbo._InsertFreeAccessBanLvl_SilkPurchased` · İzle
10 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1808777551 · son DDL 2023-04-06

Başvurular — `_FreeAccessBanLvl`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1824777608"></a>
### `dbo._InsertKeepDelCharName` · P3
22 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1824777608 · son DDL 2023-04-06

Başvurular — `_KeepDelCharName`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1904777893"></a>
### `dbo._InsertMemoBlock` · P3
30 satır · SELECT×4 INSERT×1 · 3 bağımlılık kaydı · ID 1904777893 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharNameList`, `_MemoBlock`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1888777836"></a>
### `dbo._InsertNotice` · P3
33 satır · SELECT×4 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1888777836 · son DDL 2023-04-06

Başvurular — `_Notice`

- **P3 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1920777950"></a>
### `dbo._InsertNotice_Detail` · P3
86 satır · SELECT×11 INSERT×3 UPDATE×2 · 1 bağımlılık kaydı · ID 1920777950 · son DDL 2023-04-06

Başvurular — `_Notice_Detail`

- **P3 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1872777779"></a>
### `dbo._InsertQuestinCharByName` · P3
18 satır · SELECT×5 INSERT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 1872777779 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharQuest`, `_RefQuest`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1984778178"></a>
### `dbo._InsertQuotation` · P2
51 satır · SELECT×3 INSERT×1 UPDATE×1 EXEC×1 · 3 bağımlılık kaydı · ID 1984778178 · son DDL 2023-04-06

Başvurular — `_FindRefObjCommonID`, `_ItemQuotation`, `_RefShop`

- **P2 SQL207** — L23 · `Invalid column name 'NPCID'.` Canlı tablo sütunlarını prosedürle eşleştir.
- **P3 YILDIZ** — L18 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1968778121"></a>
### `dbo._InsertRefClassUpgradeEquipItem` · P3
51 satır · SELECT×3 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 1968778121 · son DDL 2023-04-06

Başvurular — `_RefClassUpgradeEquipItem`, `_RefObjCommon`

- **P3 YILDIZ** — L33 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1952778064"></a>
### `dbo._InsertRefItemUpgradeNReinforceRatio` · P3
72 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1952778064 · son DDL 2023-04-06

Başvurular — `_RefItemUpgradeNReinforceRatio`

- **P3 YILDIZ** — L54 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1936778007"></a>
### `dbo._InsertRefSroMacro` · P3
18 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1936778007 · son DDL 2023-04-06

Başvurular — `_RefSroMacro`

- **P3 YILDIZ** — L6 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o2032778349"></a>
### `dbo._InsertSchedule` · İzle
27 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 2032778349 · son DDL 2023-04-06

Başvurular — `_Schedule`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2048778406"></a>
### `dbo._InsertSchedule_AllShard` · İzle
32 satır · SELECT×2 INSERT×1 · 2 bağımlılık kaydı · ID 2048778406 · son DDL 2023-04-06

Başvurular — `_RefScheduleDefine`, `_Schedule`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2016778292"></a>
### `dbo._InsertServerEvent` · P3
43 satır · SELECT×4 INSERT×1 · 2 bağımlılık kaydı · ID 2016778292 · son DDL 2023-04-06

Başvurular — `_RefServerEvent`, `_ServerEvent`

- **P3 DÖNGÜ** — L18 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 YILDIZ** — L21 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L12 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2000778235"></a>
### `dbo._InsertServerEventReward` · P3
12 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 2000778235 · son DDL 2023-04-06

Başvurular — `_ServerEventReward`

- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o2064778463"></a>
### `dbo._InsertSiegeFortress` · P3
29 satır · SELECT×2 INSERT×1 EXEC×1 · 4 bağımlılık kaydı · ID 2064778463 · son DDL 2023-04-06

Başvurular — `_InsertSiegeFortressStruct`, `_RefSiegeFortress`, `_SiegeFortress`, `dbo._SiegeFortress`

- **P3 DÖNGÜ** — L13 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L8 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2080778520"></a>
### `dbo._InsertSiegeFortressStruct` · P3
72 satır · SELECT×6 INSERT×1 · 8 bağımlılık kaydı · ID 2080778520 · son DDL 2023-04-06

Başvurular — `_RefEventZone`, `_RefGame_World`, `_RefGame_World_Config`, `_RefObjChar`, `_RefObjCommon`, `_RefSiegeFortress`, `_SiegeFortressStruct`, `dbo._SiegeFortressStruct`

- **P3 DÖNGÜ** — L36 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L16 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L18 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2096778577"></a>
### `dbo._InsertToChestInfo` · P3
19 satır · SELECT×5 INSERT×2 · 3 bağımlılık kaydı · ID 2096778577 · son DDL 2023-04-06

Başvurular — `_Chest`, `_ChestInfo`, `_User`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L16 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o2144778748"></a>
### `dbo._Invest_ConsignmentTrade` · İzle
20 satır · SELECT×2 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 2144778748 · son DDL 2023-04-06

Başvurular — `_ConsignmentTrade_Invest`, `_ConsignmentTrade_Progress`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2112778634"></a>
### `dbo._IsExistingCharName` · P3
24 satır · SELECT×3 · 3 bağımlılık kaydı · ID 2112778634 · son DDL 2023-04-06

Başvurular — `_CharNameList`, `_CharNickNameList`, `_PreoccupancyName`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2128778691"></a>
### `dbo._IsValidPaymentDeviceOfPackageItemCost` · İzle
23 satır · SELECT×1 · 1 bağımlılık kaydı · ID 2128778691 · son DDL 2023-04-06

Başvurular — `_RefPricePolicyOfItem`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o13295157"></a>
### `dbo._LinkRefRegions` · P2
142 satır · SELECT×8 UPDATE×8 EXEC×2 · 2 bağımlılık kaydı · ID 13295157 · son DDL 2023-04-06

Başvurular — `_RefRegion`, `_RefRegionBindAssocServer`

- **P2 İŞLEM** — L29 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 DÖNGÜ** — L43 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 DİNAMİK** — L46 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 İMLEÇ** — L51 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o61295328"></a>
### `dbo._LoadItemUpgradeNReinforceRatio` · İzle
6 satır · SELECT×1 · 2 bağımlılık kaydı · ID 61295328 · son DDL 2023-04-06

Başvurular — `_OffsetItemUpgradeNReinforceRatio`, `_RefItemUpgradeNReinforceRatio`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o45295271"></a>
### `dbo._Log_SEEK_N_DESTROY_ITEM_SELECT` · P3
14 satır · SELECT×1 · 1 bağımlılık kaydı · ID 45295271 · son DDL 2023-04-06

Başvurular — `_Log_SEEK_N_DESTROY_ITEM_FAST`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o29295214"></a>
### `dbo._MaintainanceGPHistory` · P3
23 satır · SELECT×2 DELETE×1 · 1 bağımlılık kaydı · ID 29295214 · son DDL 2023-04-06

Başvurular — `_GPHistory`

- **P3 DÖNGÜ** — L14 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L5 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o77295385"></a>
### `dbo._MakeResultItem_By_Recipe` · P3
637 satır · SELECT×81 INSERT×5 UPDATE×5 EXEC×3 · 12 bağımlılık kaydı · ID 77295385 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharAlchemy_MK_Recipe`, `_Inventory`, `_Items`, `_RefAlchemy_MK_MaterialGroup`, `_RefAlchemy_MK_Recipe`, `_RefAlchemy_MK_ResultGroup`, `_RefLearnRecipeByReqType`, `_RefObjCommon`, `_RefObjItem`, `_STRG_ADD_ITEM_INVENTORY_NoTX`, `_STRG_DEL_ITEM_NoTX`

- **P3 DÖNGÜ** — L243 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L29 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L629 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L90 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o125295556"></a>
### `dbo._MakeResurrectAbuserList` · P2
96 satır · SELECT×10 INSERT×2 UPDATE×1 DELETE×1 · 3 bağımlılık kaydı · ID 125295556 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._LogEventChar`, `_Char`, `_TempSuspiciousUser`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._LogEventChar` için ortam eşlemesini doğrula.
- **P3 DÖNGÜ** — L36 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L30 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SATIR** — L8 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L6 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L28 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o109295499"></a>
### `dbo._MakeupGMChar` · P3
64 satır · SELECT×4 UPDATE×2 EXEC×13 · 5 bağımlılık kaydı · ID 109295499 · son DDL 2023-04-06

Başvurular — `_ADD_ITEM_EXTERN`, `_AccountJID`, `_Char`, `_InitCharStat`, `_User`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o93295442"></a>
### `dbo._ManageCharTradeConflictJob_Kill` · İzle
30 satır · SELECT×1 INSERT×1 DELETE×1 · 1 bağımlılık kaydı · ID 93295442 · son DDL 2023-04-06

Başvurular — `_CharTradeConflictJob_Kill`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o141295613"></a>
### `dbo._ManageSecondaryPassword` · P2
11 satır · EXEC×1 · 1 bağımlılık kaydı · ID 141295613 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.dbo._ManageSecondaryPassword`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.dbo._ManageSecondaryPassword` için ortam eşlemesini doğrula.

<a id="o633821370"></a>
### `dbo._Memo_Add` · P3
46 satır · SELECT×4 INSERT×1 · 3 bağımlılık kaydı · ID 633821370 · son DDL 2023-04-06

Başvurular — `_Char`, `_Memo`, `_MemoBlock`

- **P3 KİMLİK** — L46 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L20 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o157295670"></a>
### `dbo._Memo_Delete` · İzle
10 satır · DELETE×1 · 1 bağımlılık kaydı · ID 157295670 · son DDL 2023-04-06

Başvurular — `_Memo`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o189295784"></a>
### `dbo._ModifyCharPos` · İzle
26 satır · SELECT×4 UPDATE×1 · 1 bağımlılık kaydı · ID 189295784 · son DDL 2023-04-06

Başvurular — `_char`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o173295727"></a>
### `dbo._MoveRegionCoordSpace` · P3
26 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 173295727 · son DDL 2023-04-06

Başvurular — `_RefRegion`

- **P3 DÖNGÜ** — L16 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L9 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o205295841"></a>
### `dbo._NewPet_Evolution` · P3
140 satır · SELECT×7 UPDATE×4 EXEC×1 · 5 bağımlılık kaydı · ID 205295841 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharCOS`, `_Items`, `_RefObjCharGrow`, `_STRG_DEL_ITEM_NoTX`

- **P3 OKUMA** — L35 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L74 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o253296012"></a>
### `dbo._NewPet_LevelMove` · P3
125 satır · SELECT×6 UPDATE×4 EXEC×1 · 4 bağımlılık kaydı · ID 253296012 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharCOS`, `_Items`, `_STRG_DEL_ITEM_NoTX`

- **P3 İŞLEM** — L61 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o221295898"></a>
### `dbo._OPEN_MARKET_STATISTIC` · P2
12 satır · SELECT×1 · 2 bağımlılık kaydı · ID 221295898 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._LogEventItem`, `_RefObjCommon`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._LogEventItem` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o237295955"></a>
### `dbo._OpenMarket_Cancel` · P3
49 satır · SELECT×3 INSERT×1 UPDATE×2 MERGE×1 · 3 bağımlılık kaydı · ID 237295955 · son DDL 2023-04-06

Başvurular — `_Inventory`, `_Items`, `_OpenMarket`

- **P3 İŞLEM** — L24 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o269296069"></a>
### `dbo._OpenMarket_Insert` · P3
61 satır · SELECT×2 INSERT×1 DELETE×1 EXEC×1 · 5 bağımlılık kaydı · ID 269296069 · son DDL 2023-04-06

Başvurular — `_Char`, `_GetLatestOpenMarketPersnalID`, `_Inventory`, `_Items`, `_OpenMarket`

- **P3 OKUMA** — L36 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L40 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o317296240"></a>
### `dbo._OpenMarket_Purchase` · P3
96 satır · SELECT×5 INSERT×1 UPDATE×3 MERGE×1 · 3 bağımlılık kaydı · ID 317296240 · son DDL 2023-04-06

Başvurular — `_Char`, `_Inventory`, `_OpenMarket`

- **P3 OKUMA** — L59 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L61 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o285296126"></a>
### `dbo._OpenMarket_Receipt` · İzle
41 satır · UPDATE×2 · 1 bağımlılık kaydı · ID 285296126 · son DDL 2023-04-06

Başvurular — `_OpenMarket`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o301296183"></a>
### `dbo._OpenMarket_Update` · P3
55 satır · SELECT×1 UPDATE×2 EXEC×1 · 2 bağımlılık kaydı · ID 301296183 · son DDL 2023-04-06

Başvurular — `_OpenMarket`, `_STRG_DEL_ITEM_OPENMARKET_NoTX`

- **P3 İŞLEM** — L21 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o333296297"></a>
### `dbo._Prison_UpdateTime` · İzle
54 satır · INSERT×1 UPDATE×1 DELETE×1 · 1 bağımlılık kaydı · ID 333296297 · son DDL 2023-04-06

Başvurular — `_charimprisonment`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o381296468"></a>
### `dbo._ProcessCraftedMacroUser` · P2
34 satır · SELECT×2 INSERT×1 EXEC×1 · 3 bağımlılık kaydı · ID 381296468 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.dbo._PushCraftedMarcoPunishment`, `dbo._Char`, `dbo._CraftedMacroUser`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.dbo._PushCraftedMarcoPunishment` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L20 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o365296411"></a>
### `dbo._Query_Statistics_AbnormalChar` · İzle
7 satır · SELECT×2 · 1 bağımlılık kaydı · ID 365296411 · son DDL 2023-04-06

Başvurular — `__Statistics_AbnormalChar`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o349296354"></a>
### `dbo._Query_Statistics_Gacha` · İzle
6 satır · SELECT×2 · 1 bağımlılık kaydı · ID 349296354 · son DDL 2023-04-06

Başvurular — `__Statistics_Gacha`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o397296525"></a>
### `dbo._Query_Statistics_Gacha_AllShard` · P2
54 satır · SELECT×12 INSERT×5 · 5 bağımlılık kaydı · ID 397296525 · son DDL 2023-04-06

Başvurular — `_RefGachaItemSet`, `_RefObjCommon`, `_TempStatisticsForGacha`, `__Statistics_Gacha`, `dbo._TempStatisticsForGacha`

- **P2 SQL137** — L16 · `Must declare the scalar variable "@ChoosenIndex".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 YILDIZ** — L19 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o461296753"></a>
### `dbo._Query_Statistics_Gacha_AllShard_Channeling` · P2
55 satır · SELECT×12 INSERT×5 · 6 bağımlılık kaydı · ID 461296753 · son DDL 2023-04-06

Başvurular — `_RefGachaItemSet`, `_RefObjCommon`, `_TempStatisticsForGacha`, `__StatisticsGachaByChanneling`, `__Statistics_Gacha`, `dbo._TempStatisticsForGacha`

- **P2 SQL137** — L17 · `Must declare the scalar variable "@ChoosenIndex".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 YILDIZ** — L20 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o445296696"></a>
### `dbo._Query_Statistics_Gacha_WithChanneling` · İzle
16 satır · SELECT×4 · 2 bağımlılık kaydı · ID 445296696 · son DDL 2023-04-06

Başvurular — `__StatisticsGachaByChanneling`, `__Statistics_Gacha`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o429296639"></a>
### `dbo._Query_Statistics_ItemsAboveOpt8` · İzle
7 satır · SELECT×2 · 1 bağımlılık kaydı · ID 429296639 · son DDL 2023-04-06

Başvurular — `__Statistics_ItemsAboveOpt8`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o413296582"></a>
### `dbo._Query_Statistics_ItemsCountInMall` · İzle
7 satır · SELECT×2 · 1 bağımlılık kaydı · ID 413296582 · son DDL 2023-04-06

Başvurular — `__Statistics_ItemsCountInMall`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o525296981"></a>
### `dbo._Query_Statistics_ItemsGradeOptLevelRare` · İzle
7 satır · SELECT×2 · 1 bağımlılık kaydı · ID 525296981 · son DDL 2023-04-06

Başvurular — `__Statistics_ItemsGradeOptLevelRare`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o509296924"></a>
### `dbo._Query_Statistics_ItemsOptLevel_Normal` · İzle
8 satır · SELECT×2 · 1 bağımlılık kaydı · ID 509296924 · son DDL 2023-04-06

Başvurular — `__Statistics_ItemsOptLevel`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o493296867"></a>
### `dbo._Query_Statistics_ItemsOptLevel_Rare` · İzle
8 satır · SELECT×2 · 1 bağımlılık kaydı · ID 493296867 · son DDL 2023-04-06

Başvurular — `__Statistics_ItemsOptLevel`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o477296810"></a>
### `dbo._Query_Statistics_PetCount` · İzle
7 satır · SELECT×2 · 1 bağımlılık kaydı · ID 477296810 · son DDL 2023-04-06

Başvurular — `__Statistics_PetCount`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o573297152"></a>
### `dbo._Query_Statistics_RentItem` · İzle
19 satır · SELECT×4 · 1 bağımlılık kaydı · ID 573297152 · son DDL 2023-04-06

Başvurular — `__Statistics_RentItem`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o557297095"></a>
### `dbo._Query_Statistics_SystemExchageCoupon` · İzle
8 satır · SELECT×2 · 1 bağımlılık kaydı · ID 557297095 · son DDL 2023-04-06

Başvurular — `__Statistics_SystemExchageCoupon`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o541297038"></a>
### `dbo._QueryCharName` · P3
22 satır · SELECT×1 · 2 bağımlılık kaydı · ID 541297038 · son DDL 2023-04-06

Başvurular — `_Char`, `_User`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o589297209"></a>
### `dbo._QueryOldTrijobInfo` · P3
30 satır · SELECT×3 · 1 bağımlılık kaydı · ID 589297209 · son DDL 2023-04-06

Başvurular — `_OldTrijob`

- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o653297437"></a>
### `dbo._QuerySecondaryPassword` · P2
20 satır · EXEC×1 · 1 bağımlılık kaydı · ID 653297437 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.dbo._QuerySecondaryPassword`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.dbo._QuerySecondaryPassword` için ortam eşlemesini doğrula.

<a id="o621297323"></a>
### `dbo._QueryServerGoldStatistics` · P3
14 satır · SELECT×3 · 1 bağımlılık kaydı · ID 621297323 · son DDL 2023-04-06

Başvurular — `_ServerGoldStatistics`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o637297380"></a>
### `dbo._QueryServerGoldStatistics2` · İzle
31 satır · SELECT×2 · 1 bağımlılık kaydı · ID 637297380 · son DDL 2023-04-06

Başvurular — `_ServerGoldStatistics`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o605297266"></a>
### `dbo._QueryStatics_CharDistribution` · P3
7 satır · SELECT×1 · 2 bağımlılık kaydı · ID 605297266 · son DDL 2023-04-06

Başvurular — `_Char`, `_DeletedChar`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o701297608"></a>
### `dbo._QueryStatics_CharGoldRanking` · P3
11 satır · EXEC×1 · 0 bağımlılık kaydı · ID 701297608 · son DDL 2023-04-06

- **P3 DİNAMİK** — L11 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o669297494"></a>
### `dbo._QueryStatics_CharLastLogout` · P3
18 satır · SELECT×1 · 1 bağımlılık kaydı · ID 669297494 · son DDL 2023-04-06

Başvurular — `__Statistics_CharLastLogout`

- **P3 OKUMA** — L16 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o717297665"></a>
### `dbo._QueryStatics_CharLastLogoutRealTime` · P3
121 satır · SELECT×5 INSERT×1 · 2 bağımlılık kaydı · ID 717297665 · son DDL 2023-04-06

Başvurular — `_Char`, `_RefObjCommon`

- **P3 DÖNGÜ** — L67 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L80 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L120 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o685297551"></a>
### `dbo._QueryStatics_EventFestivalScore` · P3
21 satır · EXEC×1 · 0 bağımlılık kaydı · ID 685297551 · son DDL 2023-04-06

- **P3 DİNAMİK** — L21 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.

<a id="o733297722"></a>
### `dbo._QueryStatics_GetLevelRank` · P3
24 satır · SELECT×2 · 2 bağımlılık kaydı · ID 733297722 · son DDL 2023-04-06

Başvurular — `dbo._Char`, `dbo._RefObjCommon`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o781297893"></a>
### `dbo._QueryStatics_GoldAmount` · P3
39 satır · SELECT×7 · 6 bağımlılık kaydı · ID 781297893 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Guild`, `_GuildWar`, `_OpenMarket`, `_SiegeFortress`, `dbo._Char`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o765297836"></a>
### `dbo._QueryStatics_GoldAmount_Level` · P3
18 satır · SELECT×1 · 3 bağımlılık kaydı · ID 765297836 · son DDL 2023-04-06

Başvurular — `dbo._Char`, `dbo._GetMaxLevelValueForRange`, `dbo._GetMinLevelValueForRange`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o749297779"></a>
### `dbo._QueryStatics_GoldChange` · P3
37 satır · SELECT×2 EXEC×1 · 1 bağımlılık kaydı · ID 749297779 · son DDL 2023-04-06

Başvurular — `_LogEventGold`

- **P3 DİNAMİK** — L33 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 OKUMA** — L22 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o797297950"></a>
### `dbo._QueryStatics_Guild` · P3
10 satır · SELECT×1 · 2 bağımlılık kaydı · ID 797297950 · son DDL 2023-04-06

Başvurular — `_Guild`, `_GuildMember`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o813298007"></a>
### `dbo._QueryStatics_LevelDistribution` · P3
19 satır · SELECT×1 · 4 bağımlılık kaydı · ID 813298007 · son DDL 2023-04-06

Başvurular — `dbo._Char`, `dbo._GetMaxLevelValueForRange`, `dbo._GetMinLevelValueForRange`, `dbo._RefObjCommon`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o829298064"></a>
### `dbo._QueryStatics_TradeConflictJobStatus` · İzle
29 satır · SELECT×3 · 1 bağımlılık kaydı · ID 829298064 · son DDL 2023-04-06

Başvurular — `_UserTradeConflictJob`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o845298121"></a>
### `dbo._QueryStatics_TrijobRewards` · P3
4 satır · SELECT×1 · 1 bağımlılık kaydı · ID 845298121 · son DDL 2023-04-06

Başvurular — `_TrijobRewards`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L4 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o893298292"></a>
### `dbo._QueryStatics_UserGoldRanking` · P3
15 satır · SELECT×3 · 4 bağımlılık kaydı · ID 893298292 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Char`, `_DeletedChar`, `_User`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o877298235"></a>
### `dbo._QueryStatistic_LogEventGold` · P3
23 satır · SELECT×1 · 1 bağımlılık kaydı · ID 877298235 · son DDL 2023-04-06

Başvurular — `_LogEventGold_new`

- **P3 YILDIZ** — L14 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o909298349"></a>
### `dbo._QueryStatistics_ResultChargeGold` · P2
12 satır · SELECT×1 · 1 bağımlılık kaydı · ID 909298349 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._LogEventItem`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._LogEventItem` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o861298178"></a>
### `dbo._QueryStatistics_ResultMutateEquipItem` · P2
13 satır · SELECT×1 · 1 bağımlılık kaydı · ID 861298178 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_SHARD_LOG.DBO._LogEventItem`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_SHARD_LOG.DBO._LogEventItem` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o957298520"></a>
### `dbo._QueryUserCharByCharName` · P3
32 satır · SELECT×3 · 3 bağımlılık kaydı · ID 957298520 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Char`, `_User`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o941298463"></a>
### `dbo._QueryUserCharByJID` · P3
26 satır · SELECT×2 · 3 bağımlılık kaydı · ID 941298463 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Char`, `_User`

- **P3 OKUMA** — L24 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o973298577"></a>
### `dbo._QueryUserCharByNickName` · P3
49 satır · SELECT×5 · 4 bağımlılık kaydı · ID 973298577 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Char`, `_CharNickNameList`, `_User`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o925298406"></a>
### `dbo._QueryUserCharByUserID` · P3
26 satır · SELECT×1 · 3 bağımlılık kaydı · ID 925298406 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_SHARD.dbo._AccountJID`, `SILKROAD_R_SHARD.dbo._Char`, `SILKROAD_R_SHARD.dbo._User`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1037298805"></a>
### `dbo._QueryUserTradeConflictJob` · P3
100 satır · SELECT×5 INSERT×1 · 7 bağımlılık kaydı · ID 1037298805 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Char`, `_CharTradeConflictJob`, `_ConsignmentTrade_Invest`, `_ConsignmentTrade_Progress`, `_User`, `_UserTradeConflictJob`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o989298634"></a>
### `dbo._quest_manage` · İzle
13 satır · INSERT×1 DELETE×1 · 1 bağımlılık kaydı · ID 989298634 · son DDL 2023-04-06

Başvurular — `_CharQuest`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o649821427"></a>
### `dbo._RankRefresh` · P2
161 satır · SELECT×11 INSERT×6 · 23 bağımlılık kaydı · ID 649821427 · son DDL 2023-04-06

Başvurular — `DBO._AccountJID`, `DBO._Char`, `DBO._CharSkillMastery`, `DBO._Guild`, `DBO._GuildMember`, `DBO._RankingForChar`, `DBO._RankingForGold`, `DBO._RankingForGuild`, `DBO._RankingForLevel`, `DBO._RefObjChar`, `DBO._RefObjCommon`, `SILKROAD_R_ACCOUNT.dbo.TB_User`, `_AccountJID`, `_Char`, `_CharTradeConflictJob`, `_GuildMember`, `_RankingForChar`, `_RankingForGold`, `_RankingForGuild`, `_RankingForLevel`, `_User`, `dbo._GetCharItemPoints`, `dbo._User`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.dbo.TB_User` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SATIR** — L6 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o1021298748"></a>
### `dbo._RecordLoginWithCharID` · İzle
91 satır · SELECT×9 INSERT×7 · 8 bağımlılık kaydı · ID 1021298748 · son DDL 2023-04-06

Başvurular — `_ActiveUser_1`, `_ActiveUser_2`, `_ActiveUser_3`, `_ActiveUser_4`, `_ActiveUser_5`, `_ActiveUser_6`, `_ActiveUser_7`, `_User`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1005298691"></a>
### `dbo._RecordLoginWithUserJID` · İzle
83 satır · SELECT×8 INSERT×7 · 7 bağımlılık kaydı · ID 1005298691 · son DDL 2023-04-06

Başvurular — `_ActiveUser_1`, `_ActiveUser_2`, `_ActiveUser_3`, `_ActiveUser_4`, `_ActiveUser_5`, `_ActiveUser_6`, `_ActiveUser_7`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1069298919"></a>
### `dbo._RecordLoginWithUserJIDAndLoginTime` · P3
22 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1069298919 · son DDL 2023-04-06

Başvurular — `_ActiveUser`

- **P3 YILDIZ** — L17 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1101299033"></a>
### `dbo._RecordLoginWithUserJIDWithSchedule` · İzle
86 satır · SELECT×8 INSERT×7 · 7 bağımlılık kaydı · ID 1101299033 · son DDL 2023-04-06

Başvurular — `_ActiveUser_1`, `_ActiveUser_2`, `_ActiveUser_3`, `_ActiveUser_4`, `_ActiveUser_5`, `_ActiveUser_6`, `_ActiveUser_7`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1085298976"></a>
### `dbo._RecoverDeletedChar` · İzle
307 satır · SELECT×1 · 0 bağımlılık kaydı · ID 1085298976 · son DDL 2023-04-06

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1053298862"></a>
### `dbo._RefreshGuildMemberLevel` · P3
8 satır · UPDATE×1 · 3 bağımlılık kaydı · ID 1053298862 · son DDL 2023-04-06

Başvurular — `GM`, `_Char`, `_GuildMember`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1117299090"></a>
### `dbo._REMOVE_ALL_CHAR_DATA` · İzle
4 satır · SELECT×1 · 0 bağımlılık kaydı · ID 1117299090 · son DDL 2023-04-06

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1149299204"></a>
### `dbo._RemoveAllInvalidData` · İzle
48 satır · SELECT×4 UPDATE×1 DELETE×1 EXEC×2 · 6 bağımlılık kaydı · ID 1149299204 · son DDL 2023-04-06

Başvurular — `_Char`, `_ClearAllStaleCharacters`, `_ClearInvalidCOS`, `_DeletedChar`, `_Guild`, `_GuildWar`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1165299261"></a>
### `dbo._RemoveClientConfig` · İzle
6 satır · DELETE×1 · 1 bağımlılık kaydı · ID 1165299261 · son DDL 2023-04-06

Başvurular — `_ClientConfig`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1133299147"></a>
### `dbo._RenameCharName` · İzle
27 satır · SELECT×4 EXEC×1 · 2 bağımlılık kaydı · ID 1133299147 · son DDL 2023-04-06

Başvurular — `_RenameCharNameByID`, `_char`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1197299375"></a>
### `dbo._RenameCharNameByID` · P3
108 satır · SELECT×1 INSERT×2 UPDATE×7 EXEC×1 · 9 bağımlılık kaydı · ID 1197299375 · son DDL 2023-04-06

Başvurular — `_BlockedWhisperers`, `_Char`, `_CharNameList`, `_Friend`, `_GuildMember`, `_IsExistingCharName`, `_Memo`, `_RenameLog_Char`, `_TrainingCampMember`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1181299318"></a>
### `dbo._RenameGuildName` · P3
50 satır · INSERT×1 UPDATE×1 EXEC×1 · 3 bağımlılık kaydı · ID 1181299318 · son DDL 2023-04-06

Başvurular — `_Guild`, `_Guild_IsExistingGuildName`, `_RenameLog_Guild`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L31 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1213299432"></a>
### `dbo._Rent_Info_Manager` · P2
49 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1213299432 · son DDL 2023-04-06

Başvurular — `_RentItemInfo`

- **P2 SQL137** — L25 · `Must declare the scalar variable "@itemid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 İŞLEM** — L15 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1229299489"></a>
### `dbo._RentItemRepair` · P3
70 satır · SELECT×5 INSERT×2 UPDATE×2 · 4 bağımlılık kaydı · ID 1229299489 · son DDL 2023-04-06

Başvurular — `_Items`, `_RentItemInfo`, `_RentItemRepairedLog`, `_refobjcommon`

- **P3 OKUMA** — L21 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1277299660"></a>
### `dbo._ReportCharLastLogout` · P3
44 satır · SELECT×3 INSERT×1 · 1 bağımlılık kaydı · ID 1277299660 · son DDL 2023-04-06

Başvurular — `_Char`

- **P3 DÖNGÜ** — L29 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L34 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L43 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1245299546"></a>
### `dbo._ReportCharLevel` · P3
32 satır · SELECT×2 INSERT×1 · 1 bağımlılık kaydı · ID 1245299546 · son DDL 2023-04-06

Başvurular — `_Char`

- **P3 DÖNGÜ** — L21 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L25 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L31 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1261299603"></a>
### `dbo._ReportDailyLog_All` · İzle
13 satır · SELECT×3 EXEC×3 · 3 bağımlılık kaydı · ID 1261299603 · son DDL 2023-04-06

Başvurular — `_ReportDailyLog_ConcurrentUser`, `_ReportDailyLog_Connection`, `_ReportDailyLog_Level`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1293299717"></a>
### `dbo._ReportDailyLog_ConcurrentUser` · P3
102 satır · SELECT×9 INSERT×2 UPDATE×1 DELETE×2 · 4 bağımlılık kaydı · ID 1293299717 · son DDL 2023-04-06

Başvurular — `_LogChar`, `_LogEventChar`, `_TempConcurrentUser`, `_TempConnectedChar`

- **P3 DÖNGÜ** — L53 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L16 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L66 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1357299945"></a>
### `dbo._ReportDailyLog_Connection` · P3
94 satır · SELECT×7 INSERT×1 UPDATE×3 DELETE×1 · 3 bağımlılık kaydı · ID 1357299945 · son DDL 2023-04-06

Başvurular — `_CharNameList`, `_LogEventChar`, `_TempConnectionLog`

- **P3 DÖNGÜ** — L40 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L5 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L34 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1325299831"></a>
### `dbo._ReportDailyLog_Level` · P3
68 satır · SELECT×8 INSERT×2 UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 1325299831 · son DDL 2023-04-06

Başvurular — `_Char`, `_TempLevelDistribution`

- **P3 DÖNGÜ** — L34 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L5 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L47 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1341299888"></a>
### `dbo._ReportDailyLog_TotalUser` · P3
50 satır · SELECT×4 INSERT×1 DELETE×1 · 2 bağımlılık kaydı · ID 1341299888 · son DDL 2023-04-06

Başvurular — `_LogEventChar`, `_TempConnectedChar`

- **P3 DÖNGÜ** — L34 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L36 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L15 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L28 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1309299774"></a>
### `dbo._ReportGoldAmount` · P3
10 satır · SELECT×4 · 2 bağımlılık kaydı · ID 1309299774 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Char`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1405300116"></a>
### `dbo._RequestNameChange` · P3
52 satır · SELECT×2 EXEC×2 · 4 bağımlılık kaydı · ID 1405300116 · son DDL 2023-04-06

Başvurular — `_Guild`, `_PreoccupancyName`, `_RenameCharNameByID`, `_RenameGuildName`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1421300173"></a>
### `dbo._RequestNameOfPreccupancy` · P3
64 satır · SELECT×6 INSERT×1 UPDATE×2 · 4 bağımlılık kaydı · ID 1421300173 · son DDL 2023-04-06

Başvurular — `_CharNameList`, `_CharNickNameList`, `_Guild`, `_PreoccupancyName`

- **P3 OKUMA** — L16 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L27 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1320443828"></a>
### `dbo._ResetAllSkill` · P2
125 satır · SELECT×10 UPDATE×4 DELETE×1 EXEC×1 · 8 bağımlılık kaydı · ID 1320443828 · son DDL 2023-04-06

Başvurular — `_CharSkill`, `_CharSkillMastery`, `_ClientConfig`, `_GetObjCountry`, `_char`, `_refLevel`, `_refchardefault_skill`, `_refskill`

- **P2 SQL137** — L20 · `Must declare the scalar variable "@RefobjID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L33 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L69 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L66 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o697821598"></a>
### `dbo._ResetAllSkillByCountry` · P3
19 satır · SELECT×2 EXEC×1 · 3 bağımlılık kaydı · ID 697821598 · son DDL 2023-04-06

Başvurular — `_Char`, `_RefObjCommon`, `_ResetAllSkill`

- **P3 DÖNGÜ** — L13 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L6 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o713821655"></a>
### `dbo._ResetCharPos` · P3
43 satır · SELECT×3 UPDATE×2 · 3 bağımlılık kaydı · ID 713821655 · son DDL 2023-04-06

Başvurular — `_Char`, `_RefObjCommon`, `_RefTeleport`

- **P3 DÖNGÜ** — L23 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L17 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o665821484"></a>
### `dbo._ResetFlagWorldTotalCoins` · İzle
5 satır · DELETE×1 · 1 bağımlılık kaydı · ID 665821484 · son DDL 2023-04-06

Başvurular — `_FlagWorld_CoinRewardLog`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o681821541"></a>
### `dbo._ResetQuestByCharName` · P3
25 satır · SELECT×1 DELETE×1 EXEC×1 · 3 bağımlılık kaydı · ID 681821541 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharQuest`, `_InsertQuestinCharByName`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o729821712"></a>
### `dbo._ResetSecondaryPassword` · P3
41 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 729821712 · son DDL 2023-04-06

Başvurular — `DBO._SecondaryPassword`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L14 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o777821883"></a>
### `dbo._ResetSiegeFortressStruct` · P3
69 satır · SELECT×6 INSERT×1 UPDATE×1 · 8 bağımlılık kaydı · ID 777821883 · son DDL 2023-04-06

Başvurular — `_RefEventZone`, `_RefGame_World`, `_RefGame_World_Config`, `_RefObjChar`, `_RefObjCommon`, `_RefSiegeFortress`, `_SiegeFortressStruct`, `dbo._SiegeFortressStruct`

- **P3 DÖNGÜ** — L26 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L49 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L15 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o761821826"></a>
### `dbo._ResolveFellowPetState_Chest_GuildChest` · P3
111 satır · SELECT×10 UPDATE×2 · 8 bağımlılık kaydı · ID 761821826 · son DDL 2023-04-06

Başvurular — `DBO._Char`, `DBO._CharCos`, `DBO._Chest`, `DBO._GuildChest`, `DBO._GuildMember`, `DBO._Items`, `DBO._RefObjCommon`, `DBO._User`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o745821769"></a>
### `dbo._RestoreCharNameTable` · P3
41 satır · SELECT×2 EXEC×2 · 2 bağımlılık kaydı · ID 745821769 · son DDL 2023-04-06

Başvurular — `_Char`, `_User`

- **P3 DÖNGÜ** — L25 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 DİNAMİK** — L14 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 OKUMA** — L30 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L20 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o889822282"></a>
### `dbo._ReviveChar` · P3
73 satır · SELECT×2 UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 889822282 · son DDL 2023-04-06

Başvurular — `_Char`, `_deletedchar`

- **P3 İŞLEM** — L48 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o825822054"></a>
### `dbo._Reward_3Job_Related_Item` · P3
225 satır · SELECT×22 INSERT×2 UPDATE×2 DELETE×1 EXEC×4 · 10 bağımlılık kaydı · ID 825822054 · son DDL 2023-04-06

Başvurular — `_CharCOS`, `_ClearInvalidCOS`, `_DeleteCharCOS_NoTX`, `_InvCOS`, `_Inventory`, `_Items`, `_LogRepairList_Reward_3Job_Related_Item`, `_RefObjCommon`, `_STRG_FREE_ITEM_NoTX`, `_char`

- **P3 DÖNGÜ** — L31 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L26 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o793821940"></a>
### `dbo._RIGID_ADD_GOLD_BY_CHARNAME` · P3
39 satır · SELECT×3 UPDATE×1 · 3 bağımlılık kaydı · ID 793821940 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `dbo._Char`, `dbo._User`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L14 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o809821997"></a>
### `dbo._RIGID_ADD_ITEM_BY_CHARNAME` · P2
78 satır · SELECT×8 EXEC×1 · 9 bağımlılık kaydı · ID 809821997 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.dbo._Rigid_ItemNameDesc`, `_ADD_ITEM_EXTERN`, `_Char`, `_Inventory`, `_RefDummySlot`, `_RefObjCommon`, `_RefObjItem`, `dbo._Char`, `dbo._RefObjCommon`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.dbo._Rigid_ItemNameDesc` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L27 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L27 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o857822168"></a>
### `dbo._RIGID_ADD_ITEM_BY_CHARNAME_CASH` · P3
69 satır · SELECT×5 INSERT×1 · 8 bağımlılık kaydı · ID 857822168 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_SHARD.dbo._BuyCashItemList_By_Web`, `_Char`, `_RefObjCommon`, `_RefObjItem`, `_User`, `dbo._BuyCashItemList_By_Web`, `dbo._Char`, `dbo._RefObjCommon`

- **P3 OKUMA** — L22 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L22 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L58 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o873822225"></a>
### `dbo._RIGID_ADD_SILK_BY_CHARNAME` · P2
41 satır · SELECT×4 EXEC×1 · 4 bağımlılık kaydı · ID 873822225 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.dbo.TB_User`, `SILKROAD_R_ACCOUNT.dbo._Rigid_AddSilk_By_PortalJID`, `dbo._Char`, `dbo._User`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.dbo.TB_User`, `SILKROAD_R_ACCOUNT.dbo._Rigid_AddSilk_By_PortalJID` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L18 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L18 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o841822111"></a>
### `dbo._RollbackItemUpgradeNReinforceRatio` · P3
18 satır · SELECT×4 INSERT×1 EXEC×1 · 3 bağımlılık kaydı · ID 841822111 · son DDL 2023-04-06

Başvurular — `_LoadItemUpgradeNReinforceRatio`, `_OffsetItemUpgradeNReinforceRatio`, `_OffsetItemUpgradeNReinforceRatio_Backup`

- **P3 SATIR** — L9 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.
- **P3 YILDIZ** — L3 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o937822453"></a>
### `dbo._RptGuildMemberLv` · P3
85 satır · SELECT×3 INSERT×1 EXEC×1 · 3 bağımlılık kaydı · ID 937822453 · son DDL 2023-04-06

Başvurular — `_Char`, `_Guild`, `_GuildMember`

- **P3 DÖNGÜ** — L53 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 DİNAMİK** — L84 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 İMLEÇ** — L39 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o905822339"></a>
### `dbo._SaveClientConfig` · İzle
11 satır · INSERT×1 · 1 bağımlılık kaydı · ID 905822339 · son DDL 2023-04-06

Başvurular — `_ClientConfig`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o921822396"></a>
### `dbo._SearchBuyCashItemList_By_WebItemMall` · P3
32 satır · SELECT×3 INSERT×1 DELETE×1 · 7 bağımlılık kaydı · ID 921822396 · son DDL 2023-04-06

Başvurular — `DBO._Result_BuyCashItemList`, `WEB_ITEM_GIVE_LIST`, `WEB_ITEM_GIVE_LIST_DETAIL`, `WEB_ITEM_GIVE_NOTICE`, `WEB_ITEM_RENT_INFO`, `_RefObjCommon`, `_Result_BuyCashItemList`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o953822510"></a>
### `dbo._SEEK_N_DESTROY_ITEM` · P3
196 satır · SELECT×35 INSERT×3 UPDATE×1 DELETE×9 · 12 bağımlılık kaydı · ID 953822510 · son DDL 2023-04-06

Başvurular — `_Chest`, `_DeleteEventItemList`, `_EquipInvCos`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_InventoryForAvatar`, `_ItemPool`, `_Items`, `_Log_SEEK_N_DESTROY_ITEM_FAST`, `_OpenMarket`, `_RentItemInfo`

- **P3 OKUMA** — L20 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SATIR** — L181 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.
- **P3 YILDIZ** — L6 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L37 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o969822567"></a>
### `dbo._SEEK_N_DESTROY_ITEM_FAST` · P3
84 satır · SELECT×16 INSERT×2 UPDATE×5 DELETE×1 · 8 bağımlılık kaydı · ID 969822567 · son DDL 2023-04-06

Başvurular — `_Chest`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_ItemPool`, `_Items`, `_Log_SEEK_N_DESTROY_ITEM_FAST`, `_RefObjCommon`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L26 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1001822681"></a>
### `dbo._SEEK_N_DESTROY_ITEM_N_PAY_GOLD` · P3
278 satır · SELECT×38 INSERT×3 UPDATE×12 DELETE×1 · 13 bağımlılık kaydı · ID 1001822681 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Char`, `_Chest`, `_DeleteEventItemList`, `_Guild`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_InventoryForAvatar`, `_ItemPool`, `_Items`, `_Log_SEEK_N_DESTROY_ITEM_FAST`, `_RefObjCommon`

- **P3 OKUMA** — L26 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SATIR** — L265 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.
- **P3 YILDIZ** — L12 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L42 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1017822738"></a>
### `dbo._SEEK_N_DESTROY_ITEM_N_REWARD` · P3
421 satır · SELECT×66 INSERT×7 UPDATE×6 DELETE×9 EXEC×1 · 21 bağımlılık kaydı · ID 1017822738 · son DDL 2023-04-06

Başvurular — `GB_SilkroadR.DBO.SK_GiftSilkSaveAdmin2`, `_AccountJID`, `_Char`, `_CharCos`, `_Chest`, `_DelItem_N_RewardList`, `_Guild`, `_GuildChest`, `_InvCos`, `_Inventory`, `_InventoryForAvatar`, `_ItemPool`, `_Items`, `_LOG_DEL_ITEM_N_REWARD_AMOUNT`, `_LOG_RESULT_REWARD_SILK`, `_OpenMarket`, `_RefObjCommon`, `_RefObjItem`, `_SiegeFortress`, `_SiegeFortressItemForge`, `_User`

- **P3 DÖNGÜ** — L350 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L25 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L6 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L333 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L51 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o985822624"></a>
### `dbo._SelectRandomEquip` · P3
72 satır · SELECT×4 · 2 bağımlılık kaydı · ID 985822624 · son DDL 2023-04-06

Başvurular — `_RefObjCommon`, `_RefObjItem`

- **P3 DÖNGÜ** — L22 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L13 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1033822795"></a>
### `dbo._SetExpOffsetRatio` · İzle
7 satır · SELECT×2 UPDATE×1 · 2 bağımlılık kaydı · ID 1033822795 · son DDL 2023-04-06

Başvurular — `_Char`, `_RefLevel`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1049822852"></a>
### `dbo._SetGuildLog_GuildChest` · P3
16 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1049822852 · son DDL 2023-04-06

Başvurular — `_GuildLogGuildChest`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1065822909"></a>
### `dbo._SetGuildLog_GuildMain` · P3
10 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1065822909 · son DDL 2023-04-06

Başvurular — `_GuildLogGuildMain`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1081822966"></a>
### `dbo._SetGuildLog_GuildPoint` · P3
11 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1081822966 · son DDL 2023-04-06

Başvurular — `_GuildLogGuildPoint`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1113823080"></a>
### `dbo._SiegeFortressCollectForgedItem` · P3
198 satır · SELECT×6 UPDATE×1 DELETE×1 EXEC×1 · 6 bağımlılık kaydı · ID 1113823080 · son DDL 2023-04-06

Başvurular — `_Char`, `_Inventory`, `_RefDummySlot`, `_RefObjCommon`, `_SiegeFortressItemForge`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`

- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L102 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1097823023"></a>
### `dbo._SiegeFortressEngageBlessBuff` · P3
60 satır · SELECT×3 UPDATE×2 · 3 bağımlılık kaydı · ID 1097823023 · son DDL 2023-04-06

Başvurular — `_Char`, `_Guild`, `_RefSiegeBlessBuff`

- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L44 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1129823137"></a>
### `dbo._SiegeFortressEntryDungeon` · P3
59 satır · SELECT×3 UPDATE×2 · 3 bağımlılık kaydı · ID 1129823137 · son DDL 2023-04-06

Başvurular — `_Char`, `_Guild`, `_RefSiegeDungeon`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L43 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1145823194"></a>
### `dbo._SiegeFortressFinished` · P3
150 satır · SELECT×1 UPDATE×2 DELETE×7 EXEC×3 · 13 bağımlılık kaydı · ID 1145823194 · son DDL 2023-04-06

Başvurular — `SFO`, `SFS`, `_Guild_ResetSiegeAuthority`, `_RefObjCommon`, `_SiegeFortress`, `_SiegeFortressBattleRecord`, `_SiegeFortressItemForge`, `_SiegeFortressObject`, `_SiegeFortressRequest`, `_SiegeFortressResetStructUpgradeLevel_NoTx`, `_SiegeFortressResetStruct_NoTx`, `_SiegeFortressStoneState`, `_SiegeFortressStruct`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L20 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1177823308"></a>
### `dbo._SiegeFortressHireNPC` · P3
64 satır · SELECT×2 UPDATE×3 · 3 bağımlılık kaydı · ID 1177823308 · son DDL 2023-04-06

Başvurular — `_Char`, `_Guild`, `_SiegeFortress`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L41 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1161823251"></a>
### `dbo._SiegeFortressRequestSiege` · P3
57 satır · SELECT×2 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 1161823251 · son DDL 2023-04-06

Başvurular — `_Char`, `_SiegeFortressRequest`

- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L34 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1193823365"></a>
### `dbo._SiegeFortressResetStruct_NoTx` · P3
57 satır · SELECT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 1193823365 · son DDL 2023-04-06

Başvurular — `_RefObjChar`, `_RefObjCommon`, `_SiegeFortressStruct`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1209823422"></a>
### `dbo._SiegeFortressResetStructUpgradeLevel_NoTx` · P3
32 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1209823422 · son DDL 2023-04-06

Başvurular — `_SiegeFortressResetStruct_NoTx`

- **P3 DÖNGÜ** — L21 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o1241823536"></a>
### `dbo._SiegeFortressResetTempStruct_NoTx` · P3
150 satır · SELECT×5 UPDATE×3 · 5 bağımlılık kaydı · ID 1241823536 · son DDL 2023-04-06

Başvurular — `SFS`, `_RefObjChar`, `_RefObjCommon`, `_RefSiegeStructUpgrade`, `_SiegeFortressStruct`

- **P3 DÖNGÜ** — L47 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L22 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o64107369"></a>
### `dbo._SiegeFortressResetTempStructAll_NoTx` · P3
33 satır · EXEC×1 · 1 bağımlılık kaydı · ID 64107369 · son DDL 2023-04-06

Başvurular — `_SiegeFortressResetTempStruct_NoTx`

- **P3 DÖNGÜ** — L22 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o1981302168"></a>
### `dbo._SiegeFortressStatusUpdateForWeb` · P2
99 satır · SELECT×12 EXEC×1 · 6 bağımlılık kaydı · ID 1981302168 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.dbo._UpdateSiegeFortressStatus`, `_AlliedClans`, `_Guild`, `_GuildMember`, `_RefSiegeFortress`, `_SiegeFortress`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.dbo._UpdateSiegeFortressStatus` için ortam eşlemesini doğrula.
- **P3 DÖNGÜ** — L27 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L23 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L22 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1997302225"></a>
### `dbo._SiegeFortressStructInsert` · P3
30 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1997302225 · son DDL 2023-04-06

Başvurular — `_SiegeFortressStruct`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2013302282"></a>
### `dbo._SiegeFortressTaxCollect` · P3
38 satır · SELECT×1 UPDATE×2 · 2 bağımlılık kaydı · ID 2013302282 · son DDL 2023-04-06

Başvurular — `_Char`, `_SiegeFortress`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L22 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2029302339"></a>
### `dbo._SiegeFortressTempFinished` · P3
85 satır · SELECT×2 INSERT×1 UPDATE×1 DELETE×3 EXEC×2 · 8 bağımlılık kaydı · ID 2029302339 · son DDL 2023-04-06

Başvurular — `SFS`, `_RefObjCommon`, `_SiegeFortress`, `_SiegeFortressObject`, `_SiegeFortressResetStruct_NoTx`, `_SiegeFortressResetTempStructAll_NoTx`, `_SiegeFortressStoneState`, `_SiegeFortressStruct`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L28 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2045302396"></a>
### `dbo._SilkItemRepair_Exp_N_Pet_For_Global` · P3
265 satır · SELECT×18 INSERT×2 UPDATE×5 EXEC×2 · 12 bağımlılık kaydı · ID 2045302396 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Char`, `_CharCOS`, `_InitializeFreeAccessBanLvl`, `_Items`, `_RefObjChar`, `_RefSkill`, `_SilkItemRepairedLog`, `_SilkRentItemRepair`, `_TimedJob`, `_User`, `_refobjcommon`

- **P3 DÖNGÜ** — L186 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L22 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L181 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2061302453"></a>
### `dbo._SilkRentItemRepair` · İzle
61 satır · SELECT×4 INSERT×2 UPDATE×2 · 4 bağımlılık kaydı · ID 2061302453 · son DDL 2023-04-06

Başvurular — `_Items`, `_RefObjCommon`, `_RentItemInfo`, `_RentItemRepairedLog`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2077302510"></a>
### `dbo._skill_manage` · İzle
42 satır · SELECT×1 INSERT×2 UPDATE×2 DELETE×2 · 2 bağımlılık kaydı · ID 2077302510 · son DDL 2023-04-06

Başvurular — `_CharSkill`, `_CharSkillMastery`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2109302624"></a>
### `dbo._SMC_ADD_ITEM` · P2
355 satır · SELECT×43 INSERT×4 UPDATE×6 MERGE×4 EXEC×1 · 12 bağımlılık kaydı · ID 2109302624 · son DDL 2023-04-06

Başvurular — `_Chest`, `_GuildChest`, `_Inventory`, `_InventoryForAvatar`, `_Items`, `_RefDummySlot`, `_RefObjCommon`, `_RefObjItem`, `_STRG_ALLOC_ITEM_NoTX`, `_User`, `_char`, `_guild`

- **P2 SQL137** — L300 · `Must declare the scalar variable "@OwnerID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L52 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L52 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o2093302567"></a>
### `dbo._SMC_CASHITEM_PERLEVEL` · P2
11 satır · SELECT×1 · 3 bağımlılık kaydı · ID 2093302567 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._LogCashItem`, `_CHAR`, `_RefPackageItem`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._LogCashItem` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o2125302681"></a>
### `dbo._SMC_CASHITEM_PERLEVEL_OLD` · P2
11 satır · SELECT×1 · 3 bağımlılık kaydı · ID 2125302681 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._LogCashItem_Old`, `_CHAR`, `_RefObjCommon`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._LogCashItem_Old` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o2141302738"></a>
### `dbo._SMC_DEL_ITEM` · P2
218 satır · SELECT×32 DELETE×7 EXEC×1 · 11 bağımlılık kaydı · ID 2141302738 · son DDL 2023-04-06

Başvurular — `_Char`, `_Chest`, `_Guild`, `_GuildChest`, `_Inventory`, `_InventoryForAvatar`, `_RentItemInfo`, `_STRG_FREE_ITEM_NoTX`, `_TradeBagInventory`, `_TradeEquipInventory`, `_User`

- **P2 SQL137** — L133 · `Must declare the scalar variable "@ownerid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L190 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L126 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o9819147"></a>
### `dbo._SMC_DEL_TRAINING_CAMP` · P3
21 satır · SELECT×3 EXEC×1 · 2 bağımlılık kaydı · ID 9819147 · son DDL 2023-04-06

Başvurular — `_TRAINING_CAMP_DELCAMP`, `_TrainingCampMember`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o25819204"></a>
### `dbo._SMC_DEL_TRAINING_CAMP_MEMBER` · P3
22 satır · SELECT×3 EXEC×1 · 2 bağımlılık kaydı · ID 25819204 · son DDL 2023-04-06

Başvurular — `_Char`, `_TRAINING_CAMP_DELMEMBER`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o41819261"></a>
### `dbo._SMC_EDIT_GUILDGOLD` · İzle
20 satır · SELECT×4 UPDATE×1 · 1 bağımlılık kaydı · ID 41819261 · son DDL 2023-04-06

Başvurular — `_Guild`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o57819318"></a>
### `dbo._SMC_EDIT_GUILDNICK` · P3
29 satır · SELECT×6 UPDATE×1 · 3 bağımlılık kaydı · ID 57819318 · son DDL 2023-04-06

Başvurular — `_Char`, `_Guild`, `_GuildMember`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o73819375"></a>
### `dbo._SMC_EDIT_ITEM` · P2
153 satır · SELECT×21 UPDATE×2 · 9 bağımlılık kaydı · ID 73819375 · son DDL 2023-04-06

Başvurular — `_InventoryForAvatar`, `_Items`, `_RefObjCommon`, `_User`, `_char`, `_chest`, `_guild`, `_guildchest`, `_inventory`

- **P2 SQL137** — L88 · `Must declare the scalar variable "@itemID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.

<a id="o89819432"></a>
### `dbo._SMC_EDIT_NEWPET` · P3
30 satır · SELECT×4 UPDATE×1 · 1 bağımlılık kaydı · ID 89819432 · son DDL 2023-04-06

Başvurular — `_CharCOS`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o105819489"></a>
### `dbo._SMC_EDIT_TRADE_CONFLICT_JOB` · P3
27 satır · SELECT×4 UPDATE×1 · 2 bağımlılık kaydı · ID 105819489 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharTradeConflictJob`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o121819546"></a>
### `dbo._SMC_EDIT_TRAINING_CAMP` · İzle
20 satır · SELECT×2 UPDATE×1 · 1 bağımlılık kaydı · ID 121819546 · son DDL 2023-04-06

Başvurular — `_TrainingCamp`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o137819603"></a>
### `dbo._SMC_EDIT_TRAINING_CAMP_MEMBER` · P3
27 satır · SELECT×4 UPDATE×1 · 2 bağımlılık kaydı · ID 137819603 · son DDL 2023-04-06

Başvurular — `_Char`, `_TrainingCampMember`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o153819660"></a>
### `dbo._SMC_EDIT_USERGOLD` · İzle
27 satır · SELECT×5 UPDATE×1 · 3 bağımlılık kaydı · ID 153819660 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Char`, `_User`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o169819717"></a>
### `dbo._SMC_GOLD_INCREMENT_BY_TRADE` · P2
9 satır · EXEC×1 · 1 bağımlılık kaydı · ID 169819717 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._Statistics_Gold_Increment_By_Trade`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._Statistics_Gold_Increment_By_Trade` için ortam eşlemesini doğrula.

<a id="o185819774"></a>
### `dbo._SMC_UPDATE_COLLECTION_BOOK` · İzle
51 satır · SELECT×6 DELETE×3 EXEC×1 · 3 bağımlılık kaydı · ID 185819774 · son DDL 2023-04-06

Başvurular — `_AddCollectionBook_Item`, `_Char`, `_CharCollectionBook`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o201819831"></a>
### `dbo._StatisticsForGacha_Temp` · P3
181 satır · SELECT×9 INSERT×6 EXEC×9 · 5 bağımlılık kaydı · ID 201819831 · son DDL 2023-04-06

Başvurular — `_FindString`, `__Statistics_Gacha_Temp`, `_refobjcommon`, `dbo._RefObjCommon`, `dbo._TempStatisticsForGacha`

- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.
- **P3 DÖNGÜ** — L94 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 DİNAMİK** — L22 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L26 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o217819888"></a>
### `dbo._STRG_ADD_ALCHEMYSTONE` · P3
47 satır · EXEC×2 · 2 bağımlılık kaydı · ID 217819888 · son DDL 2023-04-06

Başvurular — `dbo._STRG_ADD_ITEM_INVCOS_NoTX`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`

- **P3 İŞLEM** — L30 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o233819945"></a>
### `dbo._STRG_ADD_ALCHEMYSTONE_NoTX` · P3
140 satır · SELECT×4 INSERT×2 UPDATE×3 MERGE×2 EXEC×2 · 5 bağımlılık kaydı · ID 233819945 · son DDL 2023-04-06

Başvurular — `_InvCOS`, `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

- **P3 OKUMA** — L46 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o249820002"></a>
### `dbo._STRG_ADD_EQUIP_NORMAL` · P3
48 satır · EXEC×2 · 2 bağımlılık kaydı · ID 249820002 · son DDL 2023-04-06

Başvurular — `dbo._STRG_ADD_ITEM_INVCOS_NoTX`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`

- **P3 İŞLEM** — L31 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o281820116"></a>
### `dbo._STRG_ADD_EQUIP_NORMAL_NoTX` · P3
159 satır · SELECT×4 INSERT×2 UPDATE×3 MERGE×2 EXEC×2 · 5 bağımlılık kaydı · ID 281820116 · son DDL 2023-04-06

Başvurular — `_InvCos`, `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

- **P3 OKUMA** — L50 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o265820059"></a>
### `dbo._STRG_ADD_EXPENDABLE` · P3
46 satır · EXEC×2 · 2 bağımlılık kaydı · ID 265820059 · son DDL 2023-04-06

Başvurular — `dbo._STRG_ADD_ITEM_INVCOS_NoTX`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`

- **P3 İŞLEM** — L29 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o297820173"></a>
### `dbo._STRG_ADD_EXPENDABLE_NoTX` · P3
152 satır · SELECT×4 INSERT×2 UPDATE×3 MERGE×2 EXEC×2 · 5 bağımlılık kaydı · ID 297820173 · son DDL 2023-04-06

Başvurular — `_InvCOS`, `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

- **P3 OKUMA** — L49 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o313820230"></a>
### `dbo._STRG_ADD_ITEM_INVCOS_NoTX` · İzle
68 satır · SELECT×1 INSERT×1 EXEC×2 · 3 bağımlılık kaydı · ID 313820230 · son DDL 2023-04-06

Başvurular — `_InvCOS`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

Yerel statik çağıran / başvuran (10) — `dbo._STRG_ADD_ALCHEMYSTONE`, `dbo._STRG_ADD_EQUIP_NORMAL`, `dbo._STRG_ADD_EXPENDABLE`, `dbo._STRG_ADD_ITEM_MAGIC`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_ADD_SPECIALTY`, `dbo._STRG_RESTORE_SOLDITEM_ALCHEMYSTONE`, `dbo._STRG_RESTORE_SOLDITEM_EQUIP_NORMAL`, `dbo._STRG_RESTORE_SOLDITEM_EXPENDABLE`, `dbo._STRG_RESTORE_SOLDITEM_ITEM_MAGIC`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o329820287"></a>
### `dbo._STRG_ADD_ITEM_INVENTORY_NoTX` · İzle
68 satır · SELECT×1 INSERT×1 EXEC×2 · 3 bağımlılık kaydı · ID 329820287 · son DDL 2023-04-06

Başvurular — `_Inventory`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

Yerel statik çağıran / başvuran (15) — `dbo._ADD_ITEM_EXTERN`, `dbo._ADD_ITEM_EXTERN_FOR_EVENT`, `dbo._STRG_ADD_ALCHEMYSTONE`, `dbo._STRG_ADD_EQUIP_NORMAL`, `dbo._STRG_ADD_EXPENDABLE`, `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA`, `dbo._STRG_ADD_ITEM_MAGIC`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_BUY_CASHITEM_EQUIP_NORMAL`, `dbo._STRG_BUY_CASHITEM_EXP`, `dbo._STRG_RESTORE_SOLDITEM_ALCHEMYSTONE`, `dbo._STRG_RESTORE_SOLDITEM_EQUIP_NORMAL`, `dbo._STRG_RESTORE_SOLDITEM_EXPENDABLE`, `dbo._STRG_RESTORE_SOLDITEM_ITEM_MAGIC`, `dbo._SiegeFortressCollectForgedItem`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o345820344"></a>
### `dbo._STRG_ADD_ITEM_MAGIC` · P3
64 satır · EXEC×2 · 2 bağımlılık kaydı · ID 345820344 · son DDL 2023-04-06

Başvurular — `dbo._STRG_ADD_ITEM_INVCOS_NoTX`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`

- **P3 İŞLEM** — L43 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o361820401"></a>
### `dbo._STRG_ADD_ITEM_MAGIC_NoTX` · P3
159 satır · SELECT×4 INSERT×2 UPDATE×5 MERGE×2 EXEC×2 · 5 bağımlılık kaydı · ID 361820401 · son DDL 2023-04-06

Başvurular — `_InvCOS`, `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

- **P3 OKUMA** — L51 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o377820458"></a>
### `dbo._STRG_ADD_ITEM_TRADEBAG_INVENTORY_NoTX` · İzle
68 satır · SELECT×1 INSERT×1 EXEC×2 · 3 bağımlılık kaydı · ID 377820458 · son DDL 2023-04-06

Başvurular — `_STRG_ALLOC_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`, `_TradeBagInventory`

Yerel statik çağıran / başvuran (1) — `dbo._STRG_ADD_SPECIALTY`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o393820515"></a>
### `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA` · P2
433 satır · SELECT×23 INSERT×5 UPDATE×2 DELETE×2 EXEC×6 · 10 bağımlılık kaydı · ID 393820515 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.dbo._UpdateWebItemGiveListFromShard`, `_BuyCashItemList_By_Web`, `_Char`, `_Inventory`, `_ItemPool`, `_RefDummySlot`, `_RefObjCommon`, `_RefObjItem`, `_Rent_Info_Manager`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.dbo._UpdateWebItemGiveListFromShard` için ortam eşlemesini doğrula.
- **P3 DÖNGÜ** — L164 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L18 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L217 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L156 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L113 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o409820572"></a>
### `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA_test` · P2
435 satır · SELECT×27 INSERT×6 UPDATE×4 DELETE×1 EXEC×7 · 12 bağımlılık kaydı · ID 409820572 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.dbo._UpdateWebItemGiveListFromShard`, `_BuyCashItemList_By_Web`, `_Char`, `_Find_First_Empty_Slotindex_Inventory`, `_Inventory`, `_ItemPool`, `_RefObjCommon`, `_RefObjItem`, `_Rent_Info_Manager`, `_STRG_ADD_ALCHEMYSTONE_NoTX`, `_STRG_ADD_EQUIP_NORMAL_NoTX`, `_STRG_ADD_EXPENDABLE_NoTX`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.dbo._UpdateWebItemGiveListFromShard` için ortam eşlemesini doğrula.
- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.
- **P3 DÖNGÜ** — L136 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L170 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L62 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L129 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L102 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o425820629"></a>
### `dbo._STRG_ADD_LINKED_STORAGE` · P3
64 satır · SELECT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 425820629 · son DDL 2023-04-06

Başvurular — `_Inventory`, `_Items`, `_RefObjCommon`

- **P3 OKUMA** — L25 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o441820686"></a>
### `dbo._STRG_ADD_PACKAGEITEM` · İzle
29 satır · EXEC×1 · 1 bağımlılık kaydı · ID 441820686 · son DDL 2023-04-06

Başvurular — `_STRG_ADD_PACKAGEITEM_CORE`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o473820800"></a>
### `dbo._STRG_ADD_PACKAGEITEM_CORE` · P2
580 satır · SELECT×23 INSERT×5 UPDATE×2 DELETE×5 EXEC×7 · 20 bağımlılık kaydı · ID 473820800 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._LogCashItem`, `_Char`, `_CharCos`, `_GetNeededSlotCountByBuyPackageItem`, `_GetScrapItemCount`, `_InvCos`, `_Inventory`, `_ItemPool`, `_Items`, `_RefDummySlot`, `_RefObjChar`, `_RefObjCommon`, `_RefPackageItem`, `_RefPricePolicyOfItem`, `_RefScrapOfPackageItem`, `_ResultOfPackageItemToMappingWithServerSide`, `_STRG_DEL_ITEM`, `_UPDATE_COST`, `dbo._STRG_ADD_ITEM_INVCOS_NoTX`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._LogCashItem` için ortam eşlemesini doğrula.
- **P3 DÖNGÜ** — L129 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L36 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İMLEÇ** — L116 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L114 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o457820743"></a>
### `dbo._STRG_ADD_PACKAGEITEM_WITH_STOCKQUANTITY` · P3
76 satır · SELECT×3 UPDATE×1 EXEC×3 · 6 bağımlılık kaydı · ID 457820743 · son DDL 2023-04-06

Başvurular — `_GetNeededSlotCountByBuyPackageItem`, `_GetScrapItemCount`, `_RefPackageItem`, `_RefShopGroup`, `_STRG_ADD_PACKAGEITEM_CORE`, `_ShopItemStockQuantity`

- **P3 OKUMA** — L25 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L41 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o489820857"></a>
### `dbo._STRG_ADD_SPECIALTY` · P3
46 satır · EXEC×2 · 2 bağımlılık kaydı · ID 489820857 · son DDL 2023-04-06

Başvurular — `dbo._STRG_ADD_ITEM_INVCOS_NoTX`, `dbo._STRG_ADD_ITEM_TRADEBAG_INVENTORY_NoTX`

- **P3 İŞLEM** — L29 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o505820914"></a>
### `dbo._STRG_ADD_SPECIALTY_NoTX` · P3
143 satır · SELECT×4 INSERT×2 UPDATE×3 MERGE×2 EXEC×1 · 4 bağımlılık kaydı · ID 505820914 · son DDL 2023-04-06

Başvurular — `_InvCOS`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`, `_TradeBagInventory`

- **P3 OKUMA** — L42 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o700685694"></a>
### `dbo._STRG_ALLOC_ITEM_NoTX` · P3
100 satır · SELECT×1 INSERT×1 UPDATE×1 DELETE×3 EXEC×1 · 5 bağımlılık kaydı · ID 700685694 · son DDL 2023-09-25

Başvurular — `_BindingOptionWithItem`, `_GetLatestItemSerial`, `_ItemPool`, `_Items`, `_RentItemInfo`

- **P3 KİMLİK** — L53 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o537821028"></a>
### `dbo._STRG_BUY_CASHITEM_EQUIP_NORMAL` · P2
53 satır · SELECT×1 EXEC×3 · 4 bağımlılık kaydı · ID 537821028 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.DBO._ConsumeSilkByGameServer`, `SILKROAD_R_ACCOUNT.DBO.sk_silk`, `_STRG_DEL_ITEM`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.DBO._ConsumeSilkByGameServer`, `SILKROAD_R_ACCOUNT.DBO.sk_silk` için ortam eşlemesini doğrula.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L37 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o553821085"></a>
### `dbo._STRG_BUY_CASHITEM_EXP` · P2
52 satır · SELECT×1 EXEC×3 · 4 bağımlılık kaydı · ID 553821085 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.DBO._ConsumeSilkByGameServer`, `SILKROAD_R_ACCOUNT.DBO.sk_silk`, `_STRG_DEL_ITEM`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.DBO._ConsumeSilkByGameServer`, `SILKROAD_R_ACCOUNT.DBO.sk_silk` için ortam eşlemesini doğrula.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L35 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o569821142"></a>
### `dbo._STRG_CHECKITEM_CANBE_EQUIPED` · P3
143 satır · SELECT×2 · 2 bağımlılık kaydı · ID 569821142 · son DDL 2023-04-06

Başvurular — `_Items`, `_RefObjCommon`

- **P3 OKUMA** — L21 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o585821199"></a>
### `dbo._STRG_DEL_COS_SKILL_ITEM` · P3
80 satır · SELECT×1 UPDATE×2 EXEC×2 · 4 bağımlılık kaydı · ID 585821199 · son DDL 2023-04-06

Başvurular — `_Char`, `_Inventory`, `_Items`, `_STRG_DEL_ITEM_NoTX`

- **P3 İŞLEM** — L35 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o601821256"></a>
### `dbo._STRG_DEL_ITEM` · P3
81 satır · SELECT×1 UPDATE×1 EXEC×1 · 3 bağımlılık kaydı · ID 601821256 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharCOS`, `_STRG_DEL_ITEM_NoTX`

- **P3 OKUMA** — L50 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L53 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o617821313"></a>
### `dbo._STRG_DEL_ITEM_BOUND_DATA_NoTX` · P3
86 satır · SELECT×3 EXEC×1 · 4 bağımlılık kaydı · ID 617821313 · son DDL 2023-04-06

Başvurular — `_CharCOS`, `_DeleteCharCOS_NoTX`, `_Items`, `_RefObjCommon`

- **P3 OKUMA** — L27 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o416108623"></a>
### `dbo._STRG_DEL_ITEM_NoTX` · P2
76 satır · SELECT×5 DELETE×7 EXEC×2 · 9 bağımlılık kaydı · ID 416108623 · son DDL 2023-04-06

Başvurular — `_BindingOptionWithItem`, `_EquipInvCos`, `_InvCOS`, `_Inventory`, `_RentItemInfo`, `_STRG_DEL_ITEM_BOUND_DATA_NoTX`, `_STRG_FREE_ITEM_NoTX`, `_TradeBagInventory`, `_TradeEquipInventory`

- **P2 SQL137** — L15 · `Must declare the scalar variable "@itemToDel".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.

<a id="o384108509"></a>
### `dbo._STRG_DEL_ITEM_OPENMARKET` · İzle
25 satır · SELECT×1 EXEC×1 · 2 bağımlılık kaydı · ID 384108509 · son DDL 2023-04-06

Başvurular — `_OpenMarket`, `_STRG_DEL_ITEM_OPENMARKET_NoTX`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o432108680"></a>
### `dbo._STRG_DEL_ITEM_OPENMARKET_NoTX` · İzle
51 satır · SELECT×1 UPDATE×1 DELETE×1 EXEC×2 · 4 bağımlılık kaydı · ID 432108680 · son DDL 2023-04-06

Başvurular — `_BindingOptionWithItem`, `_OpenMarket`, `_STRG_DEL_ITEM_BOUND_DATA_NoTX`, `_STRG_FREE_ITEM_NoTX`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o400108566"></a>
### `dbo._STRG_EQUIP_ITEM_UPGRADE` · P3
283 satır · SELECT×23 INSERT×15 UPDATE×2 DELETE×1 EXEC×1 · 7 bağımlılık kaydı · ID 400108566 · son DDL 2023-04-06

Başvurular — `_BindingOptionWithItem`, `_Char`, `_Inventory`, `_Items`, `_RefObjCommon`, `_RefObjItem`, `_STRG_DEL_ITEM_NoTX`

- **P3 DÖNGÜ** — L162 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L68 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L68 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L188 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o448108737"></a>
### `dbo._STRG_FREE_ITEM_LIST_NoTX` · İzle
21 satır · DELETE×3 · 3 bağımlılık kaydı · ID 448108737 · son DDL 2023-04-06

Başvurular — `dbo._BindingOptionWithItem`, `dbo._Items`, `dbo._RentItemInfo`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o464108794"></a>
### `dbo._STRG_FREE_ITEM_NoTX` · İzle
36 satır · INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 464108794 · son DDL 2023-04-06

Başvurular — `_ItemPool`, `_Items`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o512108965"></a>
### `dbo._STRG_ITEM_CLASS_UPGRADE` · P3
210 satır · SELECT×18 INSERT×12 UPDATE×2 DELETE×1 EXEC×1 · 6 bağımlılık kaydı · ID 512108965 · son DDL 2023-04-06

Başvurular — `_BindingOptionWithItem`, `_Char`, `_Inventory`, `_Items`, `_RefObjCommon`, `_STRG_DEL_ITEM_NoTX`

- **P3 OKUMA** — L70 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L73 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L112 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o528109022"></a>
### `dbo._STRG_MERGE_ITEM` · P3
140 satır · SELECT×10 UPDATE×2 DELETE×6 EXEC×1 · 8 bağımlılık kaydı · ID 528109022 · son DDL 2023-04-06

Başvurular — `_Chest`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_Items`, `_RentItemInfo`, `_STRG_FREE_ITEM_NoTX`, `_TradeBagInventory`

- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L77 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o480108851"></a>
### `dbo._STRG_MINIMAL_CHECK_VALIDITY` · İzle
78 satır · DML işareti yok · 0 bağımlılık kaydı · ID 480108851 · son DDL 2023-07-13

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o496108908"></a>
### `dbo._STRG_MOVE_ITEM` · P3
299 satır · SELECT×15 INSERT×7 UPDATE×2 DELETE×7 EXEC×2 · 10 bağımlılık kaydı · ID 496108908 · son DDL 2023-04-06

Başvurular — `_Chest`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_InventoryForAvatar`, `_Items`, `_STRG_CHECKITEM_CANBE_EQUIPED`, `_STRG_FREE_ITEM_NoTX`, `_TradeBagInventory`, `_TradeEquipInventory`

- **P3 İŞLEM** — L118 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o544109079"></a>
### `dbo._STRG_MOVEITEM_NEW` · P3
279 satır · SELECT×15 INSERT×6 UPDATE×3 DELETE×8 EXEC×2 · 10 bağımlılık kaydı · ID 544109079 · son DDL 2023-04-06

Başvurular — `_Chest`, `_EquipInvCos`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_InventoryForAvatar`, `_Items`, `_STRG_CHECKITEM_CANBE_EQUIPED`, `_STRG_FREE_ITEM_NoTX`, `_TradeBagInventory`

- **P3 İŞLEM** — L116 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o560109136"></a>
### `dbo._STRG_MOVEITEM_P2P` · P3
81 satır · SELECT×5 INSERT×1 UPDATE×1 DELETE×1 · 3 bağımlılık kaydı · ID 560109136 · son DDL 2023-04-06

Başvurular — `_Char`, `_Inventory`, `_Items`

- **P3 OKUMA** — L32 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L41 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o608109307"></a>
### `dbo._STRG_MOVEITEM_PC_PET` · P3
79 satır · SELECT×5 INSERT×1 UPDATE×1 DELETE×1 · 5 bağımlılık kaydı · ID 608109307 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharCOS`, `_InvCOS`, `_Inventory`, `_Items`

- **P3 OKUMA** — L30 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L39 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o624109364"></a>
### `dbo._STRG_MOVEITEM_PET_PC` · P3
80 satır · SELECT×5 INSERT×1 UPDATE×1 DELETE×1 · 5 bağımlılık kaydı · ID 624109364 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharCOS`, `_InvCOS`, `_Inventory`, `_Items`

- **P3 OKUMA** — L30 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L39 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o576109193"></a>
### `dbo._STRG_RESTORE_SOLDITEM_ALCHEMYSTONE` · P3
43 satır · UPDATE×1 EXEC×2 · 3 bağımlılık kaydı · ID 576109193 · son DDL 2023-04-06

Başvurular — `_Char`, `dbo._STRG_ADD_ITEM_INVCOS_NoTX`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`

- **P3 İŞLEM** — L14 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o592109250"></a>
### `dbo._STRG_RESTORE_SOLDITEM_EQUIP_NORMAL` · P3
57 satır · UPDATE×2 EXEC×2 · 4 bağımlılık kaydı · ID 592109250 · son DDL 2023-04-06

Başvurular — `_BindingOptionWithItem`, `_Char`, `dbo._STRG_ADD_ITEM_INVCOS_NoTX`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`

- **P3 İŞLEM** — L16 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o640109421"></a>
### `dbo._STRG_RESTORE_SOLDITEM_EXPENDABLE` · P3
42 satır · UPDATE×1 EXEC×2 · 3 bağımlılık kaydı · ID 640109421 · son DDL 2023-04-06

Başvurular — `_Char`, `dbo._STRG_ADD_ITEM_INVCOS_NoTX`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`

- **P3 İŞLEM** — L13 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o656109478"></a>
### `dbo._STRG_RESTORE_SOLDITEM_ITEM_MAGIC` · P3
73 satır · UPDATE×2 EXEC×2 · 4 bağımlılık kaydı · ID 656109478 · son DDL 2023-04-06

Başvurular — `_BindingOptionWithItem`, `_Char`, `dbo._STRG_ADD_ITEM_INVCOS_NoTX`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`

- **P3 İŞLEM** — L29 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o704109649"></a>
### `dbo._STRG_SPLIT_ITEM` · P3
124 satır · SELECT×3 INSERT×1 UPDATE×1 EXEC×1 · 3 bağımlılık kaydı · ID 704109649 · son DDL 2023-04-06

Başvurular — `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`

- **P3 İŞLEM** — L81 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o784109934"></a>
### `dbo._STRG_SPLIT_ITEM_BETWEEN_STORAGE` · P3
106 satır · SELECT×3 UPDATE×2 EXEC×1 · 4 bağımlılık kaydı · ID 784109934 · son DDL 2023-04-06

Başvurular — `_Inventory`, `_InventoryForLinkedStorage`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`

- **P3 OKUMA** — L45 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L75 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o688109592"></a>
### `dbo._STRG_SWAP_ITEM` · P3
230 satır · SELECT×14 UPDATE×14 EXEC×2 · 8 bağımlılık kaydı · ID 688109592 · son DDL 2023-04-06

Başvurular — `_Chest`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_Items`, `_STRG_CHECKITEM_CANBE_EQUIPED`, `_TradeBagInventory`, `_TradeEquipInventory`

- **P3 İŞLEM** — L108 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o672109535"></a>
### `dbo._STRG_WITHDRAW_OLDCHEST_ITEM` · P3
59 satır · SELECT×2 INSERT×1 DELETE×1 · 2 bağımlılık kaydı · ID 672109535 · son DDL 2023-04-06

Başvurular — `_Chest`, `_TempChest`

- **P3 İŞLEM** — L25 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o736109763"></a>
### `dbo._SurvivalPVPSeasonEndAndStart` · P3
69 satır · SELECT×4 INSERT×6 UPDATE×1 · 10 bağımlılık kaydı · ID 736109763 · son DDL 2023-04-06

Başvurular — `_SurvivalPVPHallOfFame_LastSurviving`, `_SurvivalPVPHallOfFame_PartyMatching`, `_SurvivalPVPRecord_LastSurviving`, `_SurvivalPVPRecord_LastSurvivingForReward`, `_SurvivalPVPRecord_PartyMatching`, `_SurvivalPVPRecord_PartyMatchingForReward`, `_SurvivalPVPSeasons`, `dbo._Char`, `dbo._SurvivalPVPRecord_LastSurviving`, `dbo._SurvivalPVPRecord_PartyMatching`

- **P3 OKUMA** — L20 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SATIR** — L65 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.
- **P3 YILDIZ** — L4 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o720109706"></a>
### `dbo._TEST_WHAT_THE` · P3
21 satır · SELECT×9 · 0 bağımlılık kaydı · ID 720109706 · son DDL 2023-04-06

- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.

<a id="o800109991"></a>
### `dbo._TRAINING_CAMP_ADDMEMBER` · P3
50 satır · SELECT×3 DELETE×1 EXEC×2 · 5 bağımlılık kaydı · ID 800109991 · son DDL 2023-04-06

Başvurular — `_TRAINING_CAMP_ADDMEMBER_NoTX`, `_TRAINING_CAMP_CAN_ADD_MEMBER`, `_TrainingCamp`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L29 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o752109820"></a>
### `dbo._TRAINING_CAMP_ADDMEMBER_ISROR` · P3
49 satır · SELECT×3 DELETE×1 EXEC×2 · 5 bağımlılık kaydı · ID 752109820 · son DDL 2023-04-06

Başvurular — `_TRAINING_CAMP_ADDMEMBER_NoTX`, `_TRAINING_CAMP_CAN_ADD_MEMBER`, `_TrainingCamp`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L28 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o768109877"></a>
### `dbo._TRAINING_CAMP_ADDMEMBER_NoTX` · P3
47 satır · SELECT×2 INSERT×4 · 3 bağımlılık kaydı · ID 768109877 · son DDL 2023-04-06

Başvurular — `_RefDummySlot`, `_TrainingCampBuffStatus`, `_TrainingCampMember`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_ADDMEMBER_NoTX_ISROR` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L32 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o832110105"></a>
### `dbo._TRAINING_CAMP_ADDMEMBER_NoTX_ISROR` · P3
47 satır · SELECT×2 INSERT×4 · 3 bağımlılık kaydı · ID 832110105 · son DDL 2023-04-06

Başvurular — `_RefDummySlot`, `_TrainingCampBuffStatus`, `_TrainingCampMember`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_ADDMEMBER_NoTX` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L32 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o816110048"></a>
### `dbo._TRAINING_CAMP_CAN_ADD_MEMBER` · P3
44 satır · SELECT×4 · 3 bağımlılık kaydı · ID 816110048 · son DDL 2023-04-06

Başvurular — `_Char`, `_TrainingCampBuffStatus`, `_TrainingCampMember`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_CAN_ADD_MEMBER_ISROR` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o848110162"></a>
### `dbo._TRAINING_CAMP_CAN_ADD_MEMBER_ISROR` · P3
44 satır · SELECT×4 · 3 bağımlılık kaydı · ID 848110162 · son DDL 2023-04-06

Başvurular — `_Char`, `_TrainingCampBuffStatus`, `_TrainingCampMember`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_CAN_ADD_MEMBER` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o896110333"></a>
### `dbo._TRAINING_CAMP_CLEANUP_MEMBER` · P3
57 satır · SELECT×6 INSERT×1 UPDATE×1 DELETE×2 · 3 bağımlılık kaydı · ID 896110333 · son DDL 2023-04-06

Başvurular — `_TrainingCamp`, `_TrainingCampHonorRank`, `_TrainingCampMember`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_CLEANUP_MEMBER_ISROR` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o880110276"></a>
### `dbo._TRAINING_CAMP_CLEANUP_MEMBER_ISROR` · P3
57 satır · SELECT×6 INSERT×1 UPDATE×1 DELETE×2 · 3 bağımlılık kaydı · ID 880110276 · son DDL 2023-04-06

Başvurular — `_TrainingCamp`, `_TrainingCampHonorRank`, `_TrainingCampMember`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_CLEANUP_MEMBER` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o864110219"></a>
### `dbo._TRAINING_CAMP_CREATE` · P3
64 satır · SELECT×2 INSERT×1 DELETE×1 EXEC×2 · 5 bağımlılık kaydı · ID 864110219 · son DDL 2023-04-06

Başvurular — `_TRAINING_CAMP_ADDMEMBER_NoTX`, `_TRAINING_CAMP_CAN_ADD_MEMBER`, `_TrainingCamp`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 KİMLİK** — L32 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L13 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o912110390"></a>
### `dbo._TRAINING_CAMP_CREATE_ISROR` · P3
63 satır · SELECT×2 INSERT×1 DELETE×1 EXEC×2 · 5 bağımlılık kaydı · ID 912110390 · son DDL 2023-04-06

Başvurular — `_TRAINING_CAMP_ADDMEMBER_NoTX`, `_TRAINING_CAMP_CAN_ADD_MEMBER`, `_TrainingCamp`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 KİMLİK** — L31 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L12 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o944110504"></a>
### `dbo._TRAINING_CAMP_DELCAMP` · P3
54 satır · SELECT×4 INSERT×2 DELETE×3 · 4 bağımlılık kaydı · ID 944110504 · son DDL 2023-04-06

Başvurular — `_TrainingCamp`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_DELCAMP_ISROR` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L19 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o960110561"></a>
### `dbo._TRAINING_CAMP_DELCAMP_ISROR` · P3
54 satır · SELECT×4 INSERT×2 DELETE×3 · 4 bağımlılık kaydı · ID 960110561 · son DDL 2023-04-06

Başvurular — `_TrainingCamp`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_DELCAMP` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L19 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o928110447"></a>
### `dbo._TRAINING_CAMP_DELMEMBER` · P3
65 satır · SELECT×2 INSERT×1 DELETE×2 · 4 bağımlılık kaydı · ID 928110447 · son DDL 2023-04-06

Başvurular — `_TrainingCamp`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_DELMEMBER_ISROR` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L20 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1008110732"></a>
### `dbo._TRAINING_CAMP_DELMEMBER_ISROR` · P3
65 satır · SELECT×2 INSERT×1 DELETE×2 · 4 bağımlılık kaydı · ID 1008110732 · son DDL 2023-04-06

Başvurular — `_TrainingCamp`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_DELMEMBER` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L20 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o976110618"></a>
### `dbo._TRAINING_CAMP_DELMEMBER_NoTX` · P3
52 satır · SELECT×2 INSERT×1 DELETE×2 · 4 bağımlılık kaydı · ID 976110618 · son DDL 2023-04-06

Başvurular — `_TrainingCamp`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_DELMEMBER_NoTX_ISROR` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o992110675"></a>
### `dbo._TRAINING_CAMP_DELMEMBER_NoTX_ISROR` · P3
52 satır · SELECT×2 INSERT×1 DELETE×2 · 4 bağımlılık kaydı · ID 992110675 · son DDL 2023-04-06

Başvurular — `_TrainingCamp`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_DELMEMBER_NoTX` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1024110789"></a>
### `dbo._TRAINING_CAMP_MEMBER_GRADUATE` · P3
108 satır · SELECT×2 INSERT×1 UPDATE×3 DELETE×2 · 4 bağımlılık kaydı · ID 1024110789 · son DDL 2023-04-06

Başvurular — `_TrainingCamp`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_MEMBER_GRADUATE_ISROR` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L21 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1072110960"></a>
### `dbo._TRAINING_CAMP_MEMBER_GRADUATE_ISROR` · P3
108 satır · SELECT×2 INSERT×1 UPDATE×3 DELETE×2 · 4 bağımlılık kaydı · ID 1072110960 · son DDL 2023-04-06

Başvurular — `_TrainingCamp`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_MEMBER_GRADUATE` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L21 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1056110903"></a>
### `dbo._TRAINING_CAMP_REFRESHMEMBERSTATUS` · P3
20 satır · UPDATE×2 · 1 bağımlılık kaydı · ID 1056110903 · son DDL 2023-04-06

Başvurular — `_TrainingCampMember`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_REFRESHMEMBERSTATUS_ISROR` için şema, çağıran ve yetkileri kıyasla.

<a id="o1040110846"></a>
### `dbo._TRAINING_CAMP_REFRESHMEMBERSTATUS_ISROR` · P3
20 satır · UPDATE×2 · 1 bağımlılık kaydı · ID 1040110846 · son DDL 2023-04-06

Başvurular — `_TrainingCampMember`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_REFRESHMEMBERSTATUS` için şema, çağıran ve yetkileri kıyasla.

<a id="o1088111017"></a>
### `dbo._TRAINING_CAMP_STARTUP_HONOR_UPDATE_NEEDED` · İzle
14 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1088111017 · son DDL 2023-04-06

Başvurular — `dbo._TrainingCampHonorRankUpdateDate`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1104111074"></a>
### `dbo._TRAINING_CAMP_STARTUP_HONOR_UPDATE_NEEDED_copy` · P3
23 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1104111074 · son DDL 2023-04-06

Başvurular — `_TrainingCampHonorRankUpdateDate`

- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.

<a id="o1120111131"></a>
### `dbo._TRAINING_CAMP_STARTUP_HONOR_UPDATE_NEEDED_ISROR` · İzle
13 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1120111131 · son DDL 2023-04-06

Başvurular — `_TrainingCampHonorRankUpdateDate`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1136111188"></a>
### `dbo._TRAINING_CAMP_UPDATEHONORRANK` · P3
87 satır · SELECT×3 INSERT×2 UPDATE×4 · 3 bağımlılık kaydı · ID 1136111188 · son DDL 2023-04-06

Başvurular — `_TrainingCamp`, `_TrainingCampHonorRank`, `_TrainingCampHonorRankUpdateDate`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_UPDATEHONORRANK_ISROR` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L27 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L31 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1152111245"></a>
### `dbo._TRAINING_CAMP_UPDATEHONORRANK_ISRO` · P3
105 satır · SELECT×1 INSERT×1 UPDATE×5 · 3 bağımlılık kaydı · ID 1152111245 · son DDL 2023-04-06

Başvurular — `_TrainingCamp`, `_TrainingCampHonorRank`, `_TrainingCampHonorRankUpdateDate`

- **P3 DÖNGÜ** — L41 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L14 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L12 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1200111416"></a>
### `dbo._TRAINING_CAMP_UPDATEHONORRANK_ISROR` · P3
87 satır · SELECT×3 INSERT×2 UPDATE×4 · 3 bağımlılık kaydı · ID 1200111416 · son DDL 2023-04-06

Başvurular — `_TrainingCamp`, `_TrainingCampHonorRank`, `_TrainingCampHonorRankUpdateDate`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TRAINING_CAMP_UPDATEHONORRANK` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L27 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L31 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1184111359"></a>
### `dbo._TrainingCampRanking` · P3
8 satır · SELECT×1 · 2 bağımlılık kaydı · ID 1184111359 · son DDL 2023-04-06

Başvurular — `_TrainingCampHonorRank`, `_TrainingCampMember`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TrainingCampRanking_ISROR` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1168111302"></a>
### `dbo._TrainingCampRanking_ISROR` · P3
8 satır · SELECT×1 · 2 bağımlılık kaydı · ID 1168111302 · son DDL 2023-04-06

Başvurular — `_TrainingCampHonorRank`, `_TrainingCampMember`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._TrainingCampRanking` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1216111473"></a>
### `dbo._UnregisterTradeConflict_UserJob` · P3
154 satır · SELECT×14 INSERT×1 UPDATE×5 DELETE×4 · 13 bağımlılık kaydı · ID 1216111473 · son DDL 2023-04-06

Başvurular — `_Char`, `_CharNewTrade`, `_CharQuest`, `_CharSkill`, `_CharTradeConflictJob`, `_ClientConfig`, `_ConsignmentTrade_Invest`, `_ItemPool`, `_RefQuestReward`, `_RefSkill`, `_TradeBagInventory`, `_User`, `_UserTradeConflictJob`

- **P3 OKUMA** — L66 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L16 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1232111530"></a>
### `dbo._UPDATE_CHAR_GOLD_FOR_GUILDCHEST` · P3
19 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1232111530 · son DDL 2023-04-06

Başvurular — `_Char`

- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1264111644"></a>
### `dbo._UPDATE_COST` · P2
169 satır · SELECT×4 INSERT×7 UPDATE×3 EXEC×1 · 8 bağımlılık kaydı · ID 1264111644 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.DBO._UsingSilkByUser`, `_Char`, `_CharCOS`, `_Guild`, `_GuildMember`, `_ResultOfPackageItemToMappingWithServerSide`, `_TrainingCampMember`, `_User`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.DBO._UsingSilkByUser` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1248111587"></a>
### `dbo._Update_Gold_Control` · P3
42 satır · SELECT×4 UPDATE×1 · 1 bağımlılık kaydı · ID 1248111587 · son DDL 2023-04-06

Başvurular — `_SupportGoldConfig`

- **P3 OKUMA** — L21 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L21 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L19 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1280111701"></a>
### `dbo._UPDATE_GUILD_N_CHAR_GOLD` · P3
29 satır · UPDATE×2 · 2 bağımlılık kaydı · ID 1280111701 · son DDL 2023-04-06

Başvurular — `_Char`, `_Guild`

- **P3 İŞLEM** — L13 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1312111815"></a>
### `dbo._UPDATE_MASTER_COMMENT` · P3
22 satır · UPDATE×2 · 2 bağımlılık kaydı · ID 1312111815 · son DDL 2023-04-06

Başvurular — `_Guild`, `_TrainingCamp`

- **P3 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1296111758"></a>
### `dbo._UPDATE_USER_N_CHAR_GOLD` · P3
30 satır · UPDATE×2 · 2 bağımlılık kaydı · ID 1296111758 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_Char`

- **P3 İŞLEM** — L14 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1328111872"></a>
### `dbo._UpdateAssociationReputation` · P3
43 satır · UPDATE×4 · 1 bağımlılık kaydı · ID 1328111872 · son DDL 2023-04-06

Başvurular — `_AssociationReputation`

- **P3 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1344111929"></a>
### `dbo._UpdateBuyCashItemList_By_WebItemMall` · P2
80 satır · SELECT×7 INSERT×1 DELETE×1 EXEC×2 · 6 bağımlılık kaydı · ID 1344111929 · son DDL 2023-04-06

Başvurular — `A`, `DBO._BuyCashItemList_By_Web`, `SILKROAD_R_ACCOUNT.DBO._DeleteSearchBuyCashItemList_By_WebItemMall`, `SILKROAD_R_ACCOUNT.DBO._Result_BuyCashItemList`, `SILKROAD_R_ACCOUNT.DBO._SearchBuyCashItemList_By_WebItemMall`, `_BuyCashItemList_By_Web`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.DBO._DeleteSearchBuyCashItemList_By_WebItemMall`, `SILKROAD_R_ACCOUNT.DBO._Result_BuyCashItemList`, `SILKROAD_R_ACCOUNT.DBO._SearchBuyCashItemList_By_WebItemMall` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L55 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1792113525"></a>
### `dbo._UpdateBuyCashItemList_By_WebItemMall_Old` · P2
133 satır · SELECT×14 INSERT×2 DELETE×3 · 6 bağımlılık kaydı · ID 1792113525 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.DBO.WEB_ITEM_GIVE_LIST`, `SILKROAD_R_ACCOUNT.DBO.WEB_ITEM_GIVE_LIST_DETAIL`, `SILKROAD_R_ACCOUNT.DBO.WEB_ITEM_GIVE_NOTICE`, `SILKROAD_R_ACCOUNT.dbo.WEB_ITEM_RENT_INFO`, `_BuyCashItemList_By_Web`, `_RefObjCommon`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.DBO.WEB_ITEM_GIVE_LIST`, `SILKROAD_R_ACCOUNT.DBO.WEB_ITEM_GIVE_LIST_DETAIL`, `SILKROAD_R_ACCOUNT.DBO.WEB_ITEM_GIVE_NOTICE`, `SILKROAD_R_ACCOUNT.dbo.WEB_ITEM_RENT_INFO` için ortam eşlemesini doğrula.
- **P3 DÖNGÜ** — L89 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L55 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1376112043"></a>
### `dbo._UpdateBuyCashItemList_By_WebItemMall_R` · P2
70 satır · SELECT×8 INSERT×1 DELETE×1 EXEC×2 · 4 bağımlılık kaydı · ID 1376112043 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.DBO._DeleteSearchBuyCashItemList_By_WebItemMall`, `SILKROAD_R_ACCOUNT.DBO._Result_BuyCashItemList`, `SILKROAD_R_ACCOUNT.DBO._SearchBuyCashItemList_By_WebItemMall`, `_BuyCashItemList_By_Web`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.DBO._DeleteSearchBuyCashItemList_By_WebItemMall`, `SILKROAD_R_ACCOUNT.DBO._Result_BuyCashItemList`, `SILKROAD_R_ACCOUNT.DBO._SearchBuyCashItemList_By_WebItemMall` için ortam eşlemesini doğrula.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L46 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1408112157"></a>
### `dbo._UpdateCharFestivalBalloonLevel` · P3
31 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1408112157 · son DDL 2023-04-06

Başvurular — `_CharFestivalBalloonLevel`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L8 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L6 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o362588480"></a>
### `dbo._UpdateCharFestivalReceipt` · P3
33 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 362588480 · son DDL 2023-05-04

Başvurular — `_CharFestivalReceipt`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L9 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1440112271"></a>
### `dbo._UpdateCharJobLevelOverCharacter` · P3
29 satır · SELECT×2 INSERT×1 UPDATE×1 · 7 bağımlılık kaydı · ID 1440112271 · son DDL 2023-04-06

Başvurular — `DBO._CharTradeConflictJob`, `_AccountJID`, `_Char`, `_CharTradeConflictJob`, `_RefTradeConflict_JobLevel`, `_TEMP_JOB_LEVEL_OVER_CHARACTER`, `_User`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1424112214"></a>
### `dbo._UpdateCharLevelSupportItem` · İzle
5 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1424112214 · son DDL 2023-04-06

Başvurular — `dbo._CharSupportItemByLevel`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1456112328"></a>
### `dbo._UpdateCharRemainGold` · İzle
6 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1456112328 · son DDL 2023-04-06

Başvurular — `dbo._Char`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1472112385"></a>
### `dbo._UpdateCharTitle` · P3
41 satır · SELECT×2 UPDATE×2 · 1 bağımlılık kaydı · ID 1472112385 · son DDL 2023-04-06

Başvurular — `_CharTitle`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L19 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1488112442"></a>
### `dbo._UpdateCrestData` · P3
95 satır · SELECT×4 INSERT×2 UPDATE×4 DELETE×4 · 4 bağımlılık kaydı · ID 1488112442 · son DDL 2023-04-06

Başvurular — `_AllianceCrest`, `_AlliedClans`, `_Guild`, `_GuildCrest`

- **P3 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1504112499"></a>
### `dbo._UpdateEntryTicketCandidatesList` · P3
19 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1504112499 · son DDL 2023-04-06

Başvurular — `_EntryTicketCandidatesList`

- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1520112556"></a>
### `dbo._UpdateEntryTicketWinnerList` · P3
17 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1520112556 · son DDL 2023-04-06

Başvurular — `_EntryTicketWinnerList`

- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1536112613"></a>
### `dbo._UpdateEventBuffReceipt` · P3
11 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1536112613 · son DDL 2023-04-06

Başvurular — `_EventBuffReceipt`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1552112670"></a>
### `dbo._UpdateEventForgottenWorld` · P3
12 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1552112670 · son DDL 2023-04-06

Başvurular — `_EventForgottenWorld`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1568112727"></a>
### `dbo._UpdateEventSurvivalReward` · P3
12 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1568112727 · son DDL 2023-04-06

Başvurular — `_EventSurvivalReward`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1584112784"></a>
### `dbo._UpdateFatigueForShard` · İzle
7 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1584112784 · son DDL 2023-04-06

Başvurular — `_Fatigue_For_Shard`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1600112841"></a>
### `dbo._UpdateProcessState_ConsignmentTrade_CONSIGNMENT_INFO` · İzle
11 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1600112841 · son DDL 2023-04-06

Başvurular — `_ConsignmentTrade_Progress`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1616112898"></a>
### `dbo._UpdateProcessState_ConsignmentTrade_CONSIGNMENT_STATE_ONLY` · İzle
7 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1616112898 · son DDL 2023-04-06

Başvurular — `_ConsignmentTrade_Progress`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1632112955"></a>
### `dbo._UpdateProcessState_ConsignmentTrade_PATH_PATROL_INFO` · İzle
11 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1632112955 · son DDL 2023-04-06

Başvurular — `_ConsignmentTrade_Progress`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1648113012"></a>
### `dbo._UpdateProcessState_ConsignmentTrade_REWARD_MAGNIFICATION_RATIO_INFO` · İzle
7 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1648113012 · son DDL 2023-04-06

Başvurular — `_ConsignmentTrade_Progress`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1664113069"></a>
### `dbo._UpdateRefShardContentConfig` · İzle
14 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1664113069 · son DDL 2023-04-06

Başvurular — `_ContentConfig`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1696113183"></a>
### `dbo._UpdateServerEvent` · P3
18 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1696113183 · son DDL 2023-04-06

Başvurular — `_ServerEvent`

- **P3 YILDIZ** — L8 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1680113126"></a>
### `dbo._UpdateServerEventReward` · P3
15 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1680113126 · son DDL 2023-04-06

Başvurular — `_ServerEventReward`

- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1712113240"></a>
### `dbo._UpdateSiegeFortressIntroduction` · P3
24 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1712113240 · son DDL 2023-04-06

Başvurular — `_SiegeFortress`

- **P3 İŞLEM** — L13 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1728113297"></a>
### `dbo._UpdateSiegeFortressTaxRatio` · P2
23 satır · SELECT×1 UPDATE×1 EXEC×1 · 3 bağımlılık kaydı · ID 1728113297 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.dbo._UpdateSiegeFortressTaxRatio`, `_RefSiegeFortress`, `_SiegeFortress`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.dbo._UpdateSiegeFortressTaxRatio` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1760113411"></a>
### `dbo._UpdateSkillMastery` · P3
6 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1760113411 · son DDL 2023-04-06

Başvurular — `Tab_CharSkillMastery`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o1744113354"></a>
### `dbo._UpdateTradeConflictJobWeekly` · P3
80 satır · SELECT×6 INSERT×2 DELETE×2 · 7 bağımlılık kaydı · ID 1744113354 · son DDL 2023-04-06

Başvurular — `Tab_RefRanking_HunterActivity`, `Tab_RefRanking_RobberActivity`, `_Char`, `_RefObjCommon`, `_chartradeconflictjob`, `_user`, `_usertradeconflictjob`

- **P3 DÖNGÜ** — L38 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L32 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L29 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1776113468"></a>
### `dbo._UpdateTriangleJobWeekly` · P3
352 satır · SELECT×26 INSERT×9 UPDATE×7 DELETE×6 · 10 bağımlılık kaydı · ID 1776113468 · son DDL 2023-04-06

Başvurular — `Tab_RefRanking_HunterActivity`, `Tab_RefRanking_HunterContribution`, `Tab_RefRanking_RobberActivity`, `Tab_RefRanking_RobberContribution`, `Tab_RefRanking_TraderActivity`, `Tab_RefRanking_TraderContribution`, `_Char`, `_CharTrijob`, `_RefObjCommon`, `_TrijobRewards`

- **P3 DÖNGÜ** — L47 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L32 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L42 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1840113696"></a>
### `dbo._UpdateTrijobRanking4Web` · P2
97 satır · SELECT×13 INSERT×8 UPDATE×3 DELETE×1 EXEC×2 · 12 bağımlılık kaydı · ID 1840113696 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_ACCOUNT.dbo._UpdateTrijobRankingStatus`, `SILKROAD_R_ACCOUNT.dbo.__TrijobRanking__`, `Tab_RefRanking_HunterActivity`, `Tab_RefRanking_HunterContribution`, `Tab_RefRanking_RobberActivity`, `Tab_RefRanking_RobberContribution`, `Tab_RefRanking_TraderActivity`, `Tab_RefRanking_TraderContribution`, `_Char`, `_CharNickNameList`, `_RefObjCommon`, `_TrijobRanking4WEB`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_ACCOUNT.dbo._UpdateTrijobRankingStatus`, `SILKROAD_R_ACCOUNT.dbo.__TrijobRanking__` için ortam eşlemesini doğrula.
- **P3 DÖNGÜ** — L48 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L44 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L87 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L43 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1824113639"></a>
### `dbo._UpdateUserFestivalScore` · P3
37 satır · SELECT×2 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 1824113639 · son DDL 2023-04-06

Başvurular — `_AccountJID`, `_UserFestivalScore`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L5 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1808113582"></a>
### `dbo._UpdateUserTradeConflictJob` · İzle
13 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1808113582 · son DDL 2023-04-06

Başvurular — `_UserTradeConflictJob`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1856113753"></a>
### `dbo._WeeklyStatistics` · P3
353 satır · SELECT×31 INSERT×29 DELETE×8 EXEC×5 · 30 bağımlılık kaydı · ID 1856113753 · son DDL 2023-04-06

Başvurular — `DBO.__Statistics_AbnormalChar`, `DBO.__Statistics_Gacha`, `DBO.__Statistics_ItemsAboveOpt8`, `DBO.__Statistics_ItemsCountInMall`, `DBO.__Statistics_ItemsGradeOptLevelRare`, `DBO.__Statistics_ItemsOptLevel`, `DBO.__Statistics_PetCount`, `_AccountJID`, `_Char`, `_Chest`, `_Guild`, `_GuildChest`, `_InvCos`, `_Inventory`, `_InventoryForAvatar`, `_Items`, `_RefDummySlot`, `_RefObjCommon`, `_RefObjItem`, `_RefScrapOfPackageItem`, `_RentItemInfo`, `_TempChest`, `_WeeklyStatistics_CharLastLogout`, `_WeeklyStatistics_Gacha`, `_WeeklyStatistics_GachaWithChanneling`, `_WeeklyStatistics_ItemsGradeOptLvRareMagOpt`, `_WeeklyStatistics_SystemItemExchange`, `__Statistics_RentItem`, `dbo.__Statistics_PerformanceLog`, `dbo.__Statistics_RentItem`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SATIR** — L9 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.

<a id="o684633582"></a>
### `dbo._WeeklyStatistics_CharLastLogout` · P2
37 satır · SELECT×1 INSERT×1 DELETE×1 · 4 bağımlılık kaydı · ID 684633582 · son DDL 2023-04-06

Başvurular — `dbo._Char`, `dbo._GetMaxLevelValueForRange`, `dbo._GetMinLevelValueForRange`, `dbo.__Statistics_CharLastLogout`

- **P2 SQL213** — L26 · `Column name or number of supplied values does not match table definition.` INSERT hedef sütunlarını açıkça yaz, değer sayısı ve türlerini kontrol et.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1904113924"></a>
### `dbo._WeeklyStatistics_Gacha` · P2
73 satır · SELECT×6 INSERT×7 · 5 bağımlılık kaydı · ID 1904113924 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._LogEventItem`, `__Statistics_Gacha`, `_refobjcommon`, `dbo._WeeklyStatistics_Gacha_Parsing_ItemID`, `dbo._WeeklyStatistics_Gacha_Parsing_SelectedGachaItemID`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._LogEventItem` için ortam eşlemesini doğrula.
- **P2 SQL207** — L59 · `Invalid column name 'itemid'.` Canlı tablo sütunlarını prosedürle eşleştir.
- **P3 DÖNGÜ** — L47 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1920113981"></a>
### `dbo._WeeklyStatistics_GachaWithChanneling` · P2
127 satır · SELECT×11 INSERT×13 DELETE×1 · 7 bağımlılık kaydı · ID 1920113981 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._LogEventItem`, `__StatisticsGachaByChanneling`, `__Statistics_Gacha`, `_refobjcommon`, `dbo._WeeklyStatistics_Gacha_Parsing_ItemID`, `dbo._WeeklyStatistics_Gacha_Parsing_SelectedGachaItemID`, `dbo.__StatisticsGachaByChanneling`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._LogEventItem` için ortam eşlemesini doğrula.
- **P2 SQL207** — L72 · `Invalid column name 'itemid'.` Canlı tablo sütunlarını prosedürle eşleştir.
- **P3 DÖNGÜ** — L60 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1984114209"></a>
### `dbo._WeeklyStatistics_ItemsGradeOptLvRareMagOpt` · P3
189 satır · SELECT×34 INSERT×3 · 5 bağımlılık kaydı · ID 1984114209 · son DDL 2023-04-06

Başvurular — `_Items`, `_RefMagicOpt`, `_RefObjCommon`, `_RefObjItem`, `dbo.__Statistics_ItemsGradeOptLvRareMagOpt`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1952114095"></a>
### `dbo._WeeklyStatistics_SystemItemExchange` · P2
41 satır · SELECT×4 INSERT×3 DELETE×1 · 4 bağımlılık kaydı · ID 1952114095 · son DDL 2023-04-06

Başvurular — `SILKROAD_R_LOG.dbo._LogEventItem`, `_Items`, `_RefObjCommon`, `dbo.__Statistics_SystemExchageCoupon`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_R_LOG.dbo._LogEventItem` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o2048114437"></a>
### `dbo.dt_addtosourcecontrol` · P2
86 satır · SELECT×10 EXEC×9 · 3 bağımlılık kaydı · ID 2048114437 · son DDL 2023-04-06

Başvurular — `dbo.dt_adduserobject_vcs`, `dbo.dt_displayoaerror`, `dbo.dt_setpropertybyid`

Yerel statik çağıran / başvuran (1) — `dbo.dt_addtosourcecontrol_u`

- **P2 İŞLEM** — L55 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2032114380"></a>
### `dbo.dt_addtosourcecontrol_u` · İzle
17 satır · EXEC×1 · 1 bağımlılık kaydı · ID 2032114380 · son DDL 2023-04-06

Başvurular — `dbo.dt_addtosourcecontrol`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2016114323"></a>
### `dbo.dt_adduserobject` · P2
12 satır · INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 2016114323 · son DDL 2023-04-06

Başvurular — `dbo.dtproperties`

- **P2 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 KİMLİK** — L9 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o2000114266"></a>
### `dbo.dt_adduserobject_vcs` · P2
22 satır · SELECT×2 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 2000114266 · son DDL 2023-04-06

Başvurular — `dbo.dtproperties`

Yerel statik çağıran / başvuran (1) — `dbo.dt_addtosourcecontrol`

- **P2 İŞLEM** — L12 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 KİMLİK** — L17 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o2096114608"></a>
### `dbo.dt_checkinobject` · P3
180 satır · SELECT×21 EXEC×14 · 3 bağımlılık kaydı · ID 2096114608 · son DDL 2023-04-06

Başvurular — `dbo.dt_displayoaerror`, `dbo.dt_getpropertiesbyid_vcs`, `dbo.dtproperties`

Yerel statik çağıran / başvuran (1) — `dbo.dt_checkinobject_u`

- **P3 DÖNGÜ** — L82 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 DİNAMİK** — L55 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 İŞLEM** — L52 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2080114551"></a>
### `dbo.dt_checkinobject_u` · İzle
27 satır · EXEC×1 · 1 bağımlılık kaydı · ID 2080114551 · son DDL 2023-04-06

Başvurular — `dbo.dt_checkinobject`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2112114665"></a>
### `dbo.dt_checkoutobject` · P3
95 satır · SELECT×10 INSERT×1 EXEC×9 · 3 bağımlılık kaydı · ID 2112114665 · son DDL 2023-04-06

Başvurular — `dbo.dt_displayoaerror`, `dbo.dt_getpropertiesbyid_vcs`, `dbo.dtproperties`

Yerel statik çağıran / başvuran (1) — `dbo.dt_checkoutobject_u`

- **P3 DÖNGÜ** — L76 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o2064114494"></a>
### `dbo.dt_checkoutobject_u` · İzle
22 satır · EXEC×1 · 1 bağımlılık kaydı · ID 2064114494 · son DDL 2023-04-06

Başvurular — `dbo.dt_checkoutobject`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o12631188"></a>
### `dbo.dt_displayoaerror` · İzle
18 satır · SELECT×1 EXEC×1 · 0 bağımlılık kaydı · ID 12631188 · son DDL 2023-04-06

Yerel statik çağıran / başvuran (7) — `dbo.dt_addtosourcecontrol`, `dbo.dt_checkinobject`, `dbo.dt_checkoutobject`, `dbo.dt_displayoaerror_u`, `dbo.dt_isundersourcecontrol`, `dbo.dt_validateloginparams`, `dbo.dt_whocheckedout`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2128114722"></a>
### `dbo.dt_displayoaerror_u` · İzle
10 satır · EXEC×1 · 1 bağımlılık kaydı · ID 2128114722 · son DDL 2023-04-06

Başvurular — `dbo.dt_displayoaerror`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2144114779"></a>
### `dbo.dt_droppropertiesbyid` · İzle
11 satır · DELETE×2 · 1 bağımlılık kaydı · ID 2144114779 · son DDL 2023-04-06

Başvurular — `dbo.dtproperties`

Yerel statik çağıran / başvuran (1) — `dbo.dt_removefromsourcecontrol`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o28631245"></a>
### `dbo.dt_dropuserobjectbyid` · İzle
5 satır · DELETE×1 · 1 bağımlılık kaydı · ID 28631245 · son DDL 2023-04-06

Başvurular — `dbo.dtproperties`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o44631302"></a>
### `dbo.dt_generateansiname` · P3
30 satır · SELECT×1 · 1 bağımlılık kaydı · ID 44631302 · son DDL 2023-04-06

Başvurular — `dtproperties`

Yerel statik çağıran / başvuran (1) — `dbo.dt_setpropertybyid_u`

- **P3 DÖNGÜ** — L10 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o76631416"></a>
### `dbo.dt_getobjwithprop` · İzle
19 satır · SELECT×2 · 1 bağımlılık kaydı · ID 76631416 · son DDL 2023-04-06

Başvurular — `dbo.dtproperties`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o60631359"></a>
### `dbo.dt_getobjwithprop_u` · İzle
19 satır · SELECT×2 · 1 bağımlılık kaydı · ID 60631359 · son DDL 2023-04-06

Başvurular — `dbo.dtproperties`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o92631473"></a>
### `dbo.dt_getpropertiesbyid` · İzle
14 satır · SELECT×2 · 1 bağımlılık kaydı · ID 92631473 · son DDL 2023-04-06

Başvurular — `dbo.dtproperties`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o108631530"></a>
### `dbo.dt_getpropertiesbyid_u` · İzle
14 satır · SELECT×2 · 1 bağımlılık kaydı · ID 108631530 · son DDL 2023-04-06

Başvurular — `dbo.dtproperties`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o124631587"></a>
### `dbo.dt_getpropertiesbyid_vcs` · İzle
14 satır · SELECT×2 · 1 bağımlılık kaydı · ID 124631587 · son DDL 2023-04-06

Başvurular — `dbo.dtproperties`

Yerel statik çağıran / başvuran (6) — `dbo.dt_checkinobject`, `dbo.dt_checkoutobject`, `dbo.dt_getpropertiesbyid_vcs_u`, `dbo.dt_isundersourcecontrol`, `dbo.dt_validateloginparams`, `dbo.dt_whocheckedout`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o156631701"></a>
### `dbo.dt_getpropertiesbyid_vcs_u` · İzle
14 satır · EXEC×1 · 1 bağımlılık kaydı · ID 156631701 · son DDL 2023-04-06

Başvurular — `dbo.dt_getpropertiesbyid_vcs`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o140631644"></a>
### `dbo.dt_isundersourcecontrol` · P3
91 satır · SELECT×9 INSERT×1 EXEC×9 · 3 bağımlılık kaydı · ID 140631644 · son DDL 2023-04-06

Başvurular — `dbo.dt_displayoaerror`, `dbo.dt_getpropertiesbyid_vcs`, `dbo.dtproperties`

Yerel statik çağıran / başvuran (1) — `dbo.dt_isundersourcecontrol_u`

- **P3 DÖNGÜ** — L74 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o172631758"></a>
### `dbo.dt_isundersourcecontrol_u` · İzle
13 satır · EXEC×1 · 1 bağımlılık kaydı · ID 172631758 · son DDL 2023-04-06

Başvurular — `dbo.dt_isundersourcecontrol`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o220631929"></a>
### `dbo.dt_removefromsourcecontrol` · İzle
15 satır · SELECT×2 EXEC×1 · 2 bağımlılık kaydı · ID 220631929 · son DDL 2023-04-06

Başvurular — `dbo.dt_droppropertiesbyid`, `dbo.dtproperties`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o204631872"></a>
### `dbo.dt_setpropertybyid` · P3
26 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 204631872 · son DDL 2023-04-06

Başvurular — `dbo.dtproperties`

Yerel statik çağıran / başvuran (1) — `dbo.dt_addtosourcecontrol`

- **P3 YILDIZ** — L10 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o188631815"></a>
### `dbo.dt_setpropertybyid_u` · P3
44 satır · SELECT×1 INSERT×1 UPDATE×1 EXEC×1 · 2 bağımlılık kaydı · ID 188631815 · son DDL 2023-04-06

Başvurular — `dbo.dt_generateansiname`, `dbo.dtproperties`

- **P3 YILDIZ** — L28 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o252632043"></a>
### `dbo.dt_validateloginparams` · İzle
37 satır · SELECT×4 EXEC×4 · 3 bağımlılık kaydı · ID 252632043 · son DDL 2023-04-06

Başvurular — `dbo.dt_displayoaerror`, `dbo.dt_getpropertiesbyid_vcs`, `dbo.dtproperties`

Yerel statik çağıran / başvuran (1) — `dbo.dt_validateloginparams_u`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o284632157"></a>
### `dbo.dt_validateloginparams_u` · İzle
11 satır · EXEC×1 · 1 bağımlılık kaydı · ID 284632157 · son DDL 2023-04-06

Başvurular — `dbo.dt_validateloginparams`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o268632100"></a>
### `dbo.dt_vcsenabled` · İzle
15 satır · SELECT×2 EXEC×1 · 0 bağımlılık kaydı · ID 268632100 · son DDL 2023-04-06

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o236631986"></a>
### `dbo.dt_verstamp006` · İzle
3 satır · SELECT×1 · 0 bağımlılık kaydı · ID 236631986 · son DDL 2023-04-06

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o316632271"></a>
### `dbo.dt_verstamp007` · İzle
3 satır · SELECT×1 · 0 bağımlılık kaydı · ID 316632271 · son DDL 2023-04-06

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o332632328"></a>
### `dbo.dt_whocheckedout` · İzle
62 satır · SELECT×6 EXEC×7 · 3 bağımlılık kaydı · ID 332632328 · son DDL 2023-04-06

Başvurular — `dbo.dt_displayoaerror`, `dbo.dt_getpropertiesbyid_vcs`, `dbo.dtproperties`

Yerel statik çağıran / başvuran (1) — `dbo.dt_whocheckedout_u`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o348632385"></a>
### `dbo.dt_whocheckedout_u` · İzle
16 satır · EXEC×1 · 1 bağımlılık kaydı · ID 348632385 · son DDL 2023-04-06

Başvurular — `dbo.dt_whocheckedout`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o476632841"></a>
### `dbo.OnlinePlayers` · P3
24 satır · SELECT×3 · 1 bağımlılık kaydı · ID 476632841 · son DDL 2023-04-06

Başvurular — `dbo._ActiveUser_Rigid`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o508632955"></a>
### `dbo.QUERY_EXTRACT_EU_CHARACTER_MASTERY` · P3
16 satır · SELECT×1 · 3 bağımlılık kaydı · ID 508632955 · son DDL 2023-04-06

Başvurular — `_CHAR`, `_CharSkillMastery`, `_RefObjcommon`

- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o540633069"></a>
### `dbo.S_GetGoldTrace` · P3
29 satır · SELECT×3 · 3 bağımlılık kaydı · ID 540633069 · son DDL 2023-04-06

Başvurular — `_GoldTrace`, `master.dbo.S_Copy`, `master.dbo.fn_convert_number_to_won_i`

- **P3 OKUMA** — L22 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o524633012"></a>
### `dbo.S_SetShuffleCharList_Shuffle_Exploiters_backup` · P2
41 satır · SELECT×2 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 524633012 · son DDL 2023-04-06

Başvurular — `_Shuffle_Exploiters`, `_Shuffle_Exploiters_backup`

- **P2 SQL137** — L19 · `Must declare the scalar variable "@JID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.
- **P3 DÖNGÜ** — L17 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SATIR** — L34 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.
- **P3 İMLEÇ** — L10 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o572633183"></a>
### `dbo.sp_alterdiagram` · İzle
63 satır · SELECT×6 UPDATE×3 EXEC×2 · 1 bağımlılık kaydı · ID 572633183 · son DDL 2023-04-06

Başvurular — `dbo.sysdiagrams`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o556633126"></a>
### `dbo.sp_creatediagram` · P3
56 satır · SELECT×6 INSERT×1 EXEC×2 · 1 bağımlılık kaydı · ID 556633126 · son DDL 2023-04-06

Başvurular — `dbo.sysdiagrams`

- **P3 KİMLİK** — L54 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o588633240"></a>
### `dbo.SP_DeleteRefHive` · P2
20 satır · SELECT×4 DELETE×1 · 2 bağımlılık kaydı · ID 588633240 · son DDL 2023-04-06

Başvurular — `Tab_RefHive`, `Tab_RefNest`

- **P2 İŞLEM** — L16 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o604633297"></a>
### `dbo.SP_DeleteRefNest` · P2
14 satır · SELECT×2 DELETE×1 · 1 bağımlılık kaydı · ID 604633297 · son DDL 2023-04-06

Başvurular — `Tab_RefNest`

- **P2 İŞLEM** — L10 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o620633354"></a>
### `dbo.SP_DeleteRefTactics` · P2
14 satır · SELECT×2 DELETE×1 · 1 bağımlılık kaydı · ID 620633354 · son DDL 2023-04-06

Başvurular — `Tab_RefTactics`

- **P2 İŞLEM** — L10 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o636633411"></a>
### `dbo.sp_dropdiagram` · İzle
39 satır · SELECT×4 DELETE×1 EXEC×2 · 1 bağımlılık kaydı · ID 636633411 · son DDL 2023-04-06

Başvurular — `dbo.sysdiagrams`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o652633468"></a>
### `dbo.sp_helpdiagramdefinition` · İzle
38 satır · SELECT×5 EXEC×2 · 1 bağımlılık kaydı · ID 652633468 · son DDL 2023-04-06

Başvurular — `dbo.sysdiagrams`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o668633525"></a>
### `dbo.sp_helpdiagrams` · İzle
29 satır · SELECT×1 EXEC×2 · 1 bağımlılık kaydı · ID 668633525 · son DDL 2023-04-06

Başvurular — `sysdiagrams`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1052634893"></a>
### `dbo.SP_InsertRefAISkill` · P2
29 satır · SELECT×5 INSERT×1 · 3 bağımlılık kaydı · ID 1052634893 · son DDL 2023-04-06

Başvurular — `Tab_RefAISkill`, `_refskill`, `tab_reftactics`

- **P2 SQL213** — L25 · `Column name or number of supplied values does not match table definition.` INSERT hedef sütunlarını açıkça yaz, değer sayısı ve türlerini kontrol et.

<a id="o924634437"></a>
### `dbo.SP_InsertRefClimate` · İzle
22 satır · SELECT×2 INSERT×1 · 1 bağımlılık kaydı · ID 924634437 · son DDL 2023-04-06

Başvurular — `_RefClimate`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o892634323"></a>
### `dbo.SP_InsertRefHive` · P2
22 satır · SELECT×2 INSERT×1 · 1 bağımlılık kaydı · ID 892634323 · son DDL 2023-04-06

Başvurular — `Tab_RefHive`

- **P2 SQL213** — L13 · `Column name or number of supplied values does not match table definition.` INSERT hedef sütunlarını açıkça yaz, değer sayısı ve türlerini kontrol et.
- **P3 KİMLİK** — L21 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o876634266"></a>
### `dbo.SP_RefSpawnToolLogin` · İzle
16 satır · SELECT×3 UPDATE×1 · 1 bağımlılık kaydı · ID 876634266 · son DDL 2023-04-06

Başvurular — `Tab_DBSafe_CheckState`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o908634380"></a>
### `dbo.SP_RefSpawnToolLogOff` · İzle
18 satır · SELECT×3 UPDATE×1 · 1 bağımlılık kaydı · ID 908634380 · son DDL 2023-04-06

Başvurular — `Tab_DBSafe_CheckState`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o940634494"></a>
### `dbo.sp_renamediagram` · İzle
60 satır · SELECT×7 UPDATE×2 EXEC×2 · 1 bağımlılık kaydı · ID 940634494 · son DDL 2023-04-06

Başvurular — `dbo.sysdiagrams`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o956634551"></a>
### `dbo.sp_ssis_addlogentry` · İzle
1 satır · INSERT×1 · 1 bağımlılık kaydı · ID 956634551 · son DDL 2023-04-06

Başvurular — `sysssislog`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o972634608"></a>
### `dbo.SP_UpdateRefHive` · İzle
20 satır · SELECT×2 UPDATE×1 · 1 bağımlılık kaydı · ID 972634608 · son DDL 2023-04-06

Başvurular — `Tab_RefHive`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o988634665"></a>
### `dbo.SP_UpdateRefNest` · İzle
53 satır · SELECT×7 UPDATE×1 · 3 bağımlılık kaydı · ID 988634665 · son DDL 2023-04-06

Başvurular — `Tab_RefHive`, `Tab_RefNest`, `_RefRegion`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1004634722"></a>
### `dbo.sp_upgraddiagrams` · İzle
58 satır · SELECT×1 INSERT×1 · 2 bağımlılık kaydı · ID 1004634722 · son DDL 2023-04-06

Başvurular — `dbo.dtproperties`, `dbo.sysdiagrams`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1020634779"></a>
### `dbo.STATISTICS_COUNT_OPT_GRADE_RARE_ITEM` · P3
62 satır · SELECT×2 INSERT×1 · 2 bağımlılık kaydı · ID 1020634779 · son DDL 2023-04-06

Başvurular — `_Items`, `_RefObjCommon`

- **P3 DÖNGÜ** — L30 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L38 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L62 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1036634836"></a>
### `dbo.STATISTICS_ITEM_COUNT` · P3
64 satır · SELECT×4 INSERT×2 · 2 bağımlılık kaydı · ID 1036634836 · son DDL 2023-04-06

Başvurular — `_Items`, `_RefObjCommon`

- **P3 DÖNGÜ** — L20 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L25 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L63 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

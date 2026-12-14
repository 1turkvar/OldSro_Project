# SR_R_Shard1 · Prosedür incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o1566628624"></a>
### `dbo._ActivateCharCOS` · İzle
11 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1566628624 · son DDL 2015-01-02

Başvurular — `_CharCos`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1792725439"></a>
### `dbo._ADD_ITEM_EXTERN` · P3
116 satır · SELECT×10 EXEC×2 · 6 bağımlılık kaydı · ID 1792725439 · son DDL 2015-01-02

Başvurular — `_RefObjCommon`, `_RefObjItem`, `_STRG_ADD_EQUIP_NORMAL`, `_STRG_ADD_EXPENDABLE`, `_char`, `_inventory`

- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L14 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o176719682"></a>
### `dbo._ADD_ITEM_EXTERN_CHEST` · P3
119 satır · SELECT×9 UPDATE×2 EXEC×1 · 6 bağımlılık kaydı · ID 176719682 · son DDL 2015-01-02

Başvurular — `_Items`, `_RefObjCommon`, `_RefObjItem`, `_STRG_ALLOC_ITEM_NoTX`, `_accountjid`, `_chest`

- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L10 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o160719625"></a>
### `dbo._ADD_ITEM_EXTERN_CHEST_FAST` · P3
174 satır · SELECT×8 INSERT×9 UPDATE×2 EXEC×1 · 8 bağımlılık kaydı · ID 160719625 · son DDL 2015-01-02

Başvurular — `_Items`, `_RefObjCommon`, `_RefObjItem`, `_STRG_ALLOC_ITEM_NoTX`, `_TEMP_ADDITEMEXTERN_CHEST_LOG`, `_User`, `_chest`, `_chestinfo`

- **P3 OKUMA** — L23 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L11 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o928722361"></a>
### `dbo._ADD_ITEM_STORAGE` · P3
305 satır · SELECT×20 UPDATE×10 EXEC×5 · 15 bağımlılık kaydı · ID 928722361 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Char`, `_CharCos`, `_Chest`, `_ChestInfo`, `_Guild`, `_GuildChest`, `_InvCos`, `_Inventory`, `_InventoryForAvatar`, `_Items`, `_RefObjChar`, `_RefObjCommon`, `_RefObjItem`, `_STRG_ALLOC_ITEM_NoTX`

- **P3 OKUMA** — L78 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o231671873"></a>
### `dbo._AddCollectionBook_Item` · İzle
15 satır · INSERT×1 · 1 bağımlılık kaydı · ID 231671873 · son DDL 2015-01-02

Başvurular — `dbo._CharCollectionBook`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o215671816"></a>
### `dbo._AddFlagEventParticipant` · P3
12 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 215671816 · son DDL 2015-01-02

Başvurular — `_FlagWorld_EventParticipants`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o420196547"></a>
### `dbo._AddGPHistory` · P3
44 satır · SELECT×2 INSERT×1 · 3 bağımlılık kaydı · ID 420196547 · son DDL 2015-01-02

Başvurular — `_Char`, `_GPHistory`, `_Guild`

- **P3 KİMLİK** — L38 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L28 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1488724356"></a>
### `dbo._AddInitialCOSEquip` · İzle
94 satır · EXEC×6 · 1 bağımlılık kaydı · ID 1488724356 · son DDL 2015-01-02

Başvurular — `_FN_ADD_INITIAL_COS_EQUIP`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2123154609"></a>
### `dbo._AddLogConsignmentTrade_Reward` · İzle
10 satır · INSERT×1 · 1 bağımlılık kaydı · ID 2123154609 · son DDL 2015-01-02

Başvurular — `_ConsignmentTrade_Reward`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2107154552"></a>
### `dbo._AddLogConsignmentTrade_Runtime` · İzle
35 satır · INSERT×1 · 1 bağımlılık kaydı · ID 2107154552 · son DDL 2015-01-02

Başvurular — `_ConsignmentTrade_Progress_RuntimeLog`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2091154495"></a>
### `dbo._AddLogSiegeFortress` · İzle
19 satır · INSERT×2 · 1 bağımlılık kaydı · ID 2091154495 · son DDL 2015-01-02

Başvurular — `_LogEventSiegeFortress`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2112726579"></a>
### `dbo._AddNewChar` · P3
619 satır · SELECT×18 INSERT×20 UPDATE×1 EXEC×116 · 30 bağımlılık kaydı · ID 2112726579 · son DDL 2015-01-02

Başvurular — `_ADD_ITEM_EXTERN`, `_AddNewClientConfig`, `_Char`, `_CharAlchemy_MK_Recipe`, `_CharNameList`, `_CharNewTrade`, `_CharQuest`, `_CharSkill`, `_CharSkillMastery`, `_CharTradeConflictJob`, `_CharTrijob`, `_FN_ADD_INITIAL_EQUIP`, `_FriendGroup`, `_GetObjCountry`, `_Inventory`, `_InventoryForAvatar`, `_IsExistingCharName`, `_RefAlchemy_MK_Recipe`, `_RefCharDefault_Quest`, `_RefCharDefault_Skill`, `_RefCharDefault_SkillMastery`, `_RefDummySlot`, `_RefLearnRecipeByReqType`, `_RefQuest`, `_StaticAvatar`, `_TradeBagInventory`, `_TradeEquipInventory`, `_User`, `_items`, `dbo._Inventory`

- **P3 DÖNGÜ** — L600 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 KİMLİK** — L67 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L36 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L597 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L56 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2139154666"></a>
### `dbo._AddNewClientConfig` · P3
33 satır · SELECT×1 INSERT×6 · 2 bağımlılık kaydı · ID 2139154666 · son DDL 2015-01-02

Başvurular — `_ClientConfig`, `_RefDummySlot`

- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1060198827"></a>
### `dbo._AddNewCOS` · P3
145 satır · SELECT×2 INSERT×3 UPDATE×1 · 6 bağımlılık kaydı · ID 1060198827 · son DDL 2015-01-02

Başvurular — `_CharCOS`, `_EquipInvCOS`, `_InvCOS`, `_Items`, `_RefObjChar`, `_RefObjCommon`

- **P3 DÖNGÜ** — L61 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 KİMLİK** — L37 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 YILDIZ** — L49 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L15 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1044198770"></a>
### `dbo._AddNewUser` · P3
78 satır · SELECT×5 INSERT×4 · 5 bağımlılık kaydı · ID 1044198770 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Chest`, `_ChestInfo`, `_UserTradeConflictJob`, `dbo._RefDummySlot`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L21 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L28 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1424724128"></a>
### `dbo._AddPremiumItemToChest` · P3
34 satır · SELECT×4 EXEC×1 · 4 bağımlılık kaydı · ID 1424724128 · son DDL 2015-01-02

Başvurular — `_ADD_ITEM_EXTERN_CHEST`, `_AccountJID`, `_refObjcommon`, `_user`

- **P3 YILDIZ** — L14 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1408724071"></a>
### `dbo._AddSiegeFortressObject` · P3
26 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1408724071 · son DDL 2015-01-02

Başvurular — `_SiegeFortressObject`

- **P3 KİMLİK** — L17 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o1012198656"></a>
### `dbo._AddTimedJob` · P3
40 satır · SELECT×1 INSERT×1 · 2 bağımlılık kaydı · ID 1012198656 · son DDL 2015-01-02

Başvurular — `_Char`, `_TimedJob`

- **P3 KİMLİK** — L36 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L22 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o199671759"></a>
### `dbo._AddTimedJobForPet` · P3
43 satır · SELECT×1 INSERT×1 · 2 bağımlılık kaydı · ID 199671759 · son DDL 2015-01-02

Başvurular — `_CharCOS`, `_TimedJobForPet`

- **P3 KİMLİK** — L35 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L21 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o183671702"></a>
### `dbo._AddTrijobReward` · İzle
6 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 183671702 · son DDL 2015-01-02

Başvurular — `_TrijobRewards`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o452196661"></a>
### `dbo._AllianceCreate` · P3
32 satır · INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 452196661 · son DDL 2015-01-02

Başvurular — `_AlliedClans`, `_Guild`

- **P3 KİMLİK** — L18 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o1620200822"></a>
### `dbo._AllianceRemove` · İzle
27 satır · SELECT×1 UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 1620200822 · son DDL 2015-01-02

Başvurular — `_AlliedClans`, `_Guild`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1920725895"></a>
### `dbo._ASSIGN_GM_EQUIPS` · İzle
126 satır · SELECT×9 EXEC×6 · 4 bağımlılık kaydı · ID 1920725895 · son DDL 2015-01-02

Başvurular — `_Char`, `_RefObjChar`, `_RefObjCommon`, `_STRG_ADD_EQUIP_NORMAL`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1636200879"></a>
### `dbo._AssignNickName` · İzle
22 satır · INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 1636200879 · son DDL 2015-01-02

Başvurular — `_CanAssignThisNickName`, `_CharNickNameList`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1147151132"></a>
### `dbo._Bind_Option_Manager` · P3
79 satır · SELECT×2 INSERT×1 UPDATE×1 DELETE×1 · 1 bağımlılık kaydı · ID 1147151132 · son DDL 2015-01-02

Başvurular — `_BindingOptionWithItem`

- **P3 İŞLEM** — L14 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o459148681"></a>
### `dbo._BlockedPartyInviter_Add` · P3
45 satır · SELECT×3 INSERT×1 · 2 bağımlılık kaydı · ID 459148681 · son DDL 2015-01-02

Başvurular — `_BlockedPartyInviter`, `_CharNameList`

- **P3 OKUMA** — L23 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L35 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o443148624"></a>
### `dbo._BlockedPartyInviter_Remove` · P3
21 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 443148624 · son DDL 2015-01-02

Başvurular — `_BlockedPartyInviter`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L10 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1716201164"></a>
### `dbo._BlockedWhisperer_Add` · P3
56 satır · SELECT×3 INSERT×1 · 2 bağımlılık kaydı · ID 1716201164 · son DDL 2015-01-02

Başvurular — `_BlockedWhisperers`, `_CharNameList`

- **P3 OKUMA** — L24 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L43 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1700201107"></a>
### `dbo._BlockedWhisperer_Remove` · P3
22 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1700201107 · son DDL 2015-01-02

Başvurular — `_BlockedWhisperers`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L10 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o475148738"></a>
### `dbo._BuildAccountDataDup` · P3
46 satır · SELECT×4 DELETE×1 EXEC×1 · 1 bağımlılık kaydı · ID 475148738 · son DDL 2015-01-02

Başvurular — `_AccountJID`

- **P3 DİNAMİK** — L24 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 YILDIZ** — L10 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o468196718"></a>
### `dbo._CalcCharWithdrawSkill_n_Mastery` · P3
54 satır · SELECT×3 EXEC×4 · 6 bağımlılık kaydı · ID 468196718 · son DDL 2015-01-02

Başvurular — `_CalcInvestedSP_Mastery`, `_CalcInvestedSP_Skill`, `_CalcWithdrawGold_Mastery`, `_CalcWithdrawGold_Skill`, `_Char`, `_TempWithdraw`

- **P3 DÖNGÜ** — L23 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İMLEÇ** — L20 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1143675122"></a>
### `dbo._CalcInvestedSP_Mastery` · İzle
12 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1143675122 · son DDL 2015-01-02

Başvurular — `_RefLevel`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1127675065"></a>
### `dbo._CalcInvestedSP_Skill` · İzle
19 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1127675065 · son DDL 2015-01-02

Başvurular — `_RefSkill`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o500196832"></a>
### `dbo._CalcInvestedSP_Skill_n_Mastery` · P3
33 satır · SELECT×3 EXEC×2 · 5 bağımlılık kaydı · ID 500196832 · son DDL 2015-01-02

Başvurular — `_CalcInvestedSP_Mastery`, `_CalcInvestedSP_Skill`, `_CharSkill`, `_CharSkillMastery`, `_RefCharDefault_Skill`

- **P3 DÖNGÜ** — L14 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L10 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1088722931"></a>
### `dbo._CalcServerGoldStatistics` · P3
218 satır · SELECT×8 INSERT×1 · 9 bağımlılık kaydı · ID 1088722931 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Char`, `_CharTrijob`, `_Guild`, `_GuildWar`, `_RefSiegeFortress`, `_ServerGoldStatistics`, `_SiegeFortress`, `_TrijobRewards`

- **P3 OKUMA** — L70 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1095674951"></a>
### `dbo._CalcWithdrawGold_Mastery` · P3
22 satır · SELECT×1 · 2 bağımlılık kaydı · ID 1095674951 · son DDL 2015-01-02

Başvurular — `_RefDropGold`, `dbo.CalcWithdrwaGold_Skill_n_Mastery`

- **P3 DÖNGÜ** — L17 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o1079674894"></a>
### `dbo._CalcWithdrawGold_Skill` · P3
37 satır · SELECT×3 · 3 bağımlılık kaydı · ID 1079674894 · son DDL 2015-01-02

Başvurular — `_RefDropGold`, `_RefSkill`, `dbo.CalcWithdrwaGold_Skill_n_Mastery`

- **P3 DÖNGÜ** — L30 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L26 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1063674837"></a>
### `dbo._CanAssignThisNickName` · P3
37 satır · SELECT×4 · 3 bağımlılık kaydı · ID 1063674837 · son DDL 2015-01-02

Başvurular — `_CharNameList`, `_CharNickNameList`, `_PreoccupancyName`

- **P3 OKUMA** — L20 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o695673526"></a>
### `dbo._CASHITEM_STATISTIC` · P2
12 satır · SELECT×1 · 2 bağımlılık kaydı · ID 695673526 · son DDL 2015-01-02

Başvurular — `SR_R_Shard1_LOG.dbo._LogCashItem`, `_RefObjCommon`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SR_R_Shard1_LOG.dbo._LogCashItem` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o679673469"></a>
### `dbo._ChangeCOSState` · İzle
11 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 679673469 · son DDL 2015-01-02

Başvurular — `_CharCos`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o836198029"></a>
### `dbo._ChangeTrainingCampMemberName_ForBugFix` · İzle
12 satır · INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 836198029 · son DDL 2015-01-02

Başvurular — `_RenameLog_Char`, `_TrainingCampMember`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o868198143"></a>
### `dbo._Char_Delete_MK_Recipe` · P3
32 satır · SELECT×3 DELETE×1 · 3 bağımlılık kaydı · ID 868198143 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharAlchemy_MK_Recipe`, `_RefAlchemy_MK_Recipe`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L5 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o852198086"></a>
### `dbo._Char_Learn_MK_Recipe` · P3
52 satır · SELECT×5 INSERT×1 · 3 bağımlılık kaydı · ID 852198086 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharAlchemy_MK_Recipe`, `_RefAlchemy_MK_Recipe`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L5 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1035150733"></a>
### `dbo._CharInstanceWorldDataMarkUpLastWorld` · P2
25 satır · SELECT×2 UPDATE×2 · 0 bağımlılık kaydı · ID 1035150733 · son DDL 2012-06-28

- **P2 SQL137** — L12 · `Must declare the scalar variable "@Charid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.

<a id="o1019150676"></a>
### `dbo._CharInstanceWorldDataUpdate` · P2
52 satır · SELECT×2 INSERT×1 UPDATE×2 · 1 bağımlılık kaydı · ID 1019150676 · son DDL 2015-01-02

Başvurular — `_CharInstanceworldData`

- **P2 İŞLEM** — L17 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o932198371"></a>
### `dbo._CheckFriendValidity` · P3
24 satır · SELECT×3 · 1 bağımlılık kaydı · ID 932198371 · son DDL 2015-01-02

Başvurular — `_Friend`

- **P3 DÖNGÜ** — L13 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L5 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o436196604"></a>
### `dbo._CheckIntergrityConsignmentTrade` · P3
42 satır · SELECT×4 EXEC×2 · 3 bağımlılık kaydı · ID 436196604 · son DDL 2015-01-02

Başvurular — `_ConsignmentTrade_Progress`, `_Insert_ConsignmentTrade`, `_PathPositionRememberPathPatrol`

- **P3 YILDIZ** — L23 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1223675407"></a>
### `dbo._CheckPrevReward_ConsignmentTrade` · P3
39 satır · SELECT×2 · 2 bağımlılık kaydı · ID 1223675407 · son DDL 2015-01-02

Başvurular — `_ConsignmentTrade_Invest`, `_ConsignmentTrade_Progress`

- **P3 YILDIZ** — L31 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1028198713"></a>
### `dbo._CheckTradeConflict_UnregisterUserJob` · P3
114 satır · SELECT×17 · 11 bağımlılık kaydı · ID 1028198713 · son DDL 2015-01-02

Başvurular — `_CharCOS`, `_CharQuest`, `_ConsignmentTrade_Invest`, `_ConsignmentTrade_Progress`, `_Inventory`, `_Items`, `_RefObjCommon`, `_RefQuestReward`, `_TradeEquipInventory`, `_User`, `_UserTradeConflictJob`

- **P3 YILDIZ** — L15 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1776725382"></a>
### `dbo._ClearAllStaleCharacters` · P3
230 satır · SELECT×11 INSERT×4 UPDATE×4 DELETE×8 EXEC×3 · 16 bağımlılık kaydı · ID 1776725382 · son DDL 2015-01-02

Başvurular — `_CharNameList`, `_CharQuest`, `_CharSkill`, `_CharSkillMastery`, `_DeleteCharCOS_NoTX`, `_DeletedChar`, `_Guild`, `_GuildMember`, `_Guild_DelMember_NoTX`, `_Guild_DeleteGuild_NoTX`, `_Inventory`, `_ItemPool`, `_TempRemovedStaleChar`, `_TimedJob`, `_User`, `_char`

- **P3 DÖNGÜ** — L33 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L29 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L9 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L27 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L35 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o48719226"></a>
### `dbo._ClearCOSEquipInvItems` · İzle
49 satır · SELECT×4 UPDATE×1 DELETE×2 · 4 bağımlılık kaydı · ID 48719226 · son DDL 2015-01-02

Başvurular — `_CharCOS`, `_EquipInvCOS`, `_ItemPool`, `_RentItemInfo`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o32719169"></a>
### `dbo._ClearCOSInvItems` · İzle
45 satır · SELECT×5 UPDATE×1 DELETE×2 · 5 bağımlılık kaydı · ID 32719169 · son DDL 2015-01-02

Başvurular — `_CharCOS`, `_InvCOS`, `_ItemPool`, `_Items`, `_RentItemInfo`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o496720822"></a>
### `dbo._ClearInvalidCOS` · P3
39 satır · SELECT×3 DELETE×1 EXEC×1 · 3 bağımlılık kaydı · ID 496720822 · son DDL 2015-01-02

Başvurular — `_CharCOS`, `_ClearCOSInvItems`, `_char`

- **P3 DÖNGÜ** — L16 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L9 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1008722646"></a>
### `dbo._ClearInvalidGuildMember` · P3
36 satır · SELECT×4 DELETE×1 · 2 bağımlılık kaydı · ID 1008722646 · son DDL 2015-01-02

Başvurular — `_GuildMember`, `_char`

- **P3 DÖNGÜ** — L13 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L8 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1892201791"></a>
### `dbo._ConvertPremiumExpTime` · P3
39 satır · SELECT×3 UPDATE×1 · 3 bağımlılık kaydı · ID 1892201791 · son DDL 2015-01-02

Başvurular — `_refobjcommon`, `_refobjitem`, `_timedjob`

- **P3 DÖNGÜ** — L18 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L14 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o315148168"></a>
### `dbo._COS_Naming` · İzle
19 satır · SELECT×2 UPDATE×1 · 1 bağımlılık kaydı · ID 315148168 · son DDL 2015-01-02

Başvurular — `_CharCOS`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o299148111"></a>
### `dbo._Delete_ConsignmentTrade_Invest_Rewareded` · İzle
8 satır · DELETE×1 · 1 bağımlılık kaydı · ID 299148111 · son DDL 2015-01-02

Başvurular — `_ConsignmentTrade_Invest`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o283148054"></a>
### `dbo._Delete_PathPositionRememberPathPatrol` · İzle
8 satır · DELETE×1 · 1 bağımlılık kaydı · ID 283148054 · son DDL 2015-01-02

Başvurular — `_PathPositionRememberPathPatrol`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1632724869"></a>
### `dbo._DeleteCharCOS` · P3
42 satır · SELECT×2 EXEC×1 · 3 bağımlılık kaydı · ID 1632724869 · son DDL 2015-01-02

Başvurular — `_DeleteCharCOS_NoTX`, `_RefObjCommon`, `_charcos`

- **P3 İŞLEM** — L31 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o512720879"></a>
### `dbo._DeleteCharCOS_NoTX` · İzle
38 satır · SELECT×1 DELETE×1 EXEC×2 · 3 bağımlılık kaydı · ID 512720879 · son DDL 2015-01-02

Başvurular — `_CharCOS`, `_ClearCOSEquipInvItems`, `_ClearCOSInvItems`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1616724812"></a>
### `dbo._DeleteCharData_NoTX` · P2
216 satır · SELECT×6 UPDATE×3 DELETE×14 EXEC×2 · 0 bağımlılık kaydı · ID 1616724812 · son DDL 2012-06-28

- **P2 SQL137** — L168 · `Must declare the scalar variable "@charid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 DÖNGÜ** — L62 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L52 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1860201677"></a>
### `dbo._DeleteCharFestivalBalloonLevel` · P3
20 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1860201677 · son DDL 2015-01-02

Başvurular — `_CharFestivalBalloonLevel`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L6 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L4 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2128726636"></a>
### `dbo._DeleteCharPermanently` · P3
84 satır · SELECT×4 EXEC×1 · 4 bağımlılık kaydı · ID 2128726636 · son DDL 2015-01-02

Başvurular — `_Char`, `_DeleteCharPermanently_NoTX`, `_User`, `_deletedchar`

- **P3 OKUMA** — L21 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L70 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1840725610"></a>
### `dbo._DeleteCharPermanently_NoTX` · P2
287 satır · SELECT×10 UPDATE×5 DELETE×24 EXEC×4 · 0 bağımlılık kaydı · ID 1840725610 · son DDL 2012-06-28

- **P2 SQL137** — L249 · `Must declare the scalar variable "@charid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 DÖNGÜ** — L23 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L13 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1876201734"></a>
### `dbo._DeleteCharTemporal` · P3
70 satır · SELECT×1 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 1876201734 · son DDL 2015-01-02

Başvurular — `_DeletedChar`, `_char`

- **P3 İŞLEM** — L44 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o544720993"></a>
### `dbo._DeleteCharTrijobSafeTradeData` · İzle
14 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 544720993 · son DDL 2015-01-02

Başvurular — `_CharTrijobSafeTrade`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o528720936"></a>
### `dbo._DeleteChestItem` · P3
42 satır · SELECT×6 UPDATE×1 EXEC×2 · 3 bağımlılık kaydı · ID 528720936 · son DDL 2015-01-02

Başvurular — `_Chest`, `_GETJID_BY_CHARNAME`, `_STRG_FREE_ITEM_NoTX`

- **P3 İŞLEM** — L21 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o331148225"></a>
### `dbo._DeletedCharNameForReuse` · İzle
54 satır · SELECT×3 DELETE×3 · 4 bağımlılık kaydı · ID 331148225 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharNameList`, `_KeepDelCharName`, `_RefShardContentConfig`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o228195863"></a>
### `dbo._DeleteGPHistory` · P3
41 satır · SELECT×2 EXEC×1 · 2 bağımlılık kaydı · ID 228195863 · son DDL 2015-01-02

Başvurular — `_GPHistory`, `_Guild`

- **P3 DİNAMİK** — L29 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 İŞLEM** — L27 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2080726465"></a>
### `dbo._DeleteInventoryItem` · P3
20 satır · SELECT×3 EXEC×1 · 2 bağımlılık kaydı · ID 2080726465 · son DDL 2015-01-02

Başvurular — `_Char`, `_STRG_DEL_ITEM`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o260195977"></a>
### `dbo._DeleteMemoBlock` · P3
22 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 260195977 · son DDL 2015-01-02

Başvurular — `_MemoBlock`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L10 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1415676091"></a>
### `dbo._DeleteOldTrijobData` · P3
8 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1415676091 · son DDL 2015-01-02

Başvurular — `_OldTrijob`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1399676034"></a>
### `dbo._DeleteServerEventReward` · P3
12 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1399676034 · son DDL 2015-01-02

Başvurular — `_ServerEventReward`

- **P3 YILDIZ** — L6 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o244195920"></a>
### `dbo._DelExpiredRentItemInStorage` · P2
240 satır · SELECT×19 INSERT×8 UPDATE×9 DELETE×1 · 11 bağımlılık kaydı · ID 244195920 · son DDL 2015-01-02

Başvurular — `SR_R_Shard1_LOG.dbo._LogEventItem`, `_Chest`, `_EquipInvCos`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_InventoryForAvatar`, `_ItemPool`, `_Items`, `_RentItemInfo`, `_TradeEquipInventory`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SR_R_Shard1_LOG.dbo._LogEventItem` için ortam eşlemesini doğrula.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L130 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L20 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o663673412"></a>
### `dbo._EditCharPK` · P3
19 satır · SELECT×3 UPDATE×1 · 1 bağımlılık kaydı · ID 663673412 · son DDL 2015-01-02

Başvurular — `_Char`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1168723216"></a>
### `dbo._EditCharStat` · P3
38 satır · SELECT×3 UPDATE×2 · 2 bağımlılık kaydı · ID 1168723216 · son DDL 2015-01-02

Başvurular — `_Char`, `_GuildMember`

- **P3 OKUMA** — L20 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o276196034"></a>
### `dbo._EditGuildStat` · İzle
28 satır · SELECT×4 UPDATE×1 · 1 bağımlılık kaydı · ID 276196034 · son DDL 2015-01-02

Başvurular — `_guild`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1383675977"></a>
### `dbo._EditItemUpgradeNReinforceRatio` · P3
63 satır · SELECT×6 INSERT×1 UPDATE×2 · 3 bağımlılık kaydı · ID 1383675977 · son DDL 2015-01-02

Başvurular — `_OffsetItemUpgradeNReinforceRatio`, `_OffsetItemUpgradeNReinforceRatio_Backup`, `_RefItemUpgradeNReinforceRatio`

- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o2032726294"></a>
### `dbo._EXCHANGE_ITEM_BY_COUPON` · P3
302 satır · SELECT×14 INSERT×20 UPDATE×4 DELETE×2 EXEC×2 · 12 bağımlılık kaydı · ID 2032726294 · son DDL 2015-01-02

Başvurular — `_Char`, `_ExchangeItem_Payment_Data`, `_Inventory`, `_ItemPool`, `_Items`, `_RefGift_ExchangeCoupon`, `_RefGift_ExchangeItem`, `_RefObjCommon`, `_RefRentItem`, `_RentIteminfo`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_DEL_ITEM_NoTX`

- **P3 DÖNGÜ** — L170 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L30 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L291 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L156 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L27 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o180195692"></a>
### `dbo._ExchangeTestClientData` · P3
196 satır · SELECT×5 UPDATE×4 EXEC×2 · 6 bağımlılık kaydı · ID 180195692 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharStorage`, `_FindRefObjCommonID`, `_RefObjChar`, `_RefObjCommon`, `_SelectRandomEquip`

- **P3 DÖNGÜ** — L98 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1623676832"></a>
### `dbo._ExistsServiceOffRentItem` · P3
8 satır · SELECT×2 · 2 bağımlılık kaydı · ID 1623676832 · son DDL 2015-01-02

Başvurular — `_Items`, `_RefRentItem`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L4 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1236199454"></a>
### `dbo._ExpandChestSlot` · P3
27 satır · SELECT×4 INSERT×2 · 2 bağımlılık kaydı · ID 1236199454 · son DDL 2015-01-02

Başvurular — `_Chest`, `_RefDummySlot`

- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L18 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o624721278"></a>
### `dbo._FillTestClientData` · P3
135 satır · SELECT×12 EXEC×4 · 3 bağımlılık kaydı · ID 624721278 · son DDL 2015-01-02

Başvurular — `Tab_RefNest`, `_Char`, `_ExchangeTestClientData`

- **P3 DÖNGÜ** — L31 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L62 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L16 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1684201050"></a>
### `dbo._FIND_FIRST_EMPTY_SLOTINDEX_INVENTORY` · İzle
25 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1684201050 · son DDL 2015-01-02

Başvurular — `_Inventory`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1668200993"></a>
### `dbo._FIND_FIRST_EMPTY_SLOTINDEX_INVENTORY_COS` · İzle
26 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1668200993 · son DDL 2015-01-02

Başvurular — `_Invcos`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1051150790"></a>
### `dbo._FindRefObjCommonID` · İzle
38 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1051150790 · son DDL 2015-01-02

Başvurular — `_RefObjCommon`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1652200936"></a>
### `dbo._FindRefShopTab` · İzle
15 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1652200936 · son DDL 2015-01-02

Başvurular — `_RefShopTab`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o994102582"></a>
### `dbo._FindString` · P3
32 satır · DML işareti yok · 0 bağımlılık kaydı · ID 994102582 · son DDL 2012-06-28

- **P3 DÖNGÜ** — L21 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o1524200480"></a>
### `dbo._FleaMarketNetworkDeleteCharAll` · P3
18 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1524200480 · son DDL 2015-01-02

Başvurular — `_FleaMarketNetwork`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1508200423"></a>
### `dbo._FleaMarketNetworkDeleteOne` · P3
19 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1508200423 · son DDL 2015-01-02

Başvurular — `_FleaMarketNetwork`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1492200366"></a>
### `dbo._FleaMarketNetworkInsert` · P3
31 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1492200366 · son DDL 2015-01-02

Başvurular — `_FleaMarketNetwork`

- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L14 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1476200309"></a>
### `dbo._FleaMarketNetworkUpdateCash` · P3
20 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1476200309 · son DDL 2015-01-02

Başvurular — `_FleaMarketNetwork`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1460200252"></a>
### `dbo._FleaMarketNetworkUpdateState` · P3
20 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1460200252 · son DDL 2015-01-02

Başvurular — `_FleaMarketNetwork`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o672721449"></a>
### `dbo._FN_ADD_INITIAL_COS_EQUIP` · İzle
45 satır · SELECT×1 UPDATE×2 EXEC×1 · 3 bağımlılık kaydı · ID 672721449 · son DDL 2015-01-02

Başvurular — `_EquipInvCos`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1072722874"></a>
### `dbo._FN_ADD_INITIAL_EQUIP` · İzle
53 satır · SELECT×3 UPDATE×2 EXEC×1 · 4 bağımlılık kaydı · ID 1072722874 · son DDL 2015-01-02

Başvurular — `_Chest`, `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2096726522"></a>
### `dbo._ForceDeleteCharacter` · P3
65 satır · SELECT×7 EXEC×1 · 4 bağımlılık kaydı · ID 2096726522 · son DDL 2015-01-02

Başvurular — `_DeleteCharPermanently_NoTX`, `_GuildMember`, `_User`, `_char`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L53 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o388196433"></a>
### `dbo._Friend_Add` · P3
70 satır · SELECT×6 INSERT×2 · 2 bağımlılık kaydı · ID 388196433 · son DDL 2015-01-02

Başvurular — `_Char`, `_Friend`

- **P3 OKUMA** — L18 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L53 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o372196376"></a>
### `dbo._Friend_Remove` · P3
30 satır · SELECT×2 DELETE×2 · 1 bağımlılık kaydı · ID 372196376 · son DDL 2015-01-02

Başvurular — `_Friend`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L15 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1303675692"></a>
### `dbo._FriendGroupAdd` · P3
31 satır · SELECT×3 INSERT×1 · 1 bağımlılık kaydı · ID 1303675692 · son DDL 2015-01-02

Başvurular — `_FriendGroup`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o356196319"></a>
### `dbo._FriendGroupAddMember` · P3
27 satır · SELECT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 356196319 · son DDL 2015-01-02

Başvurular — `_Friend`, `_FriendGroup`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o340196262"></a>
### `dbo._FriendGroupDel` · İzle
28 satır · UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 340196262 · son DDL 2015-01-02

Başvurular — `_Friend`, `_FriendGroup`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1271675578"></a>
### `dbo._GameWorldInitialize` · P3
12 satır · DML işareti yok · 1 bağımlılık kaydı · ID 1271675578 · son DDL 2015-01-02

Başvurular — `_CharInstanceworldData`

- **P3 SATIR** — L11 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.

<a id="o1255675521"></a>
### `dbo._GameWorldInstanceLeave` · İzle
6 satır · DELETE×1 · 1 bağımlılık kaydı · ID 1255675521 · son DDL 2015-01-02

Başvurular — `_CharInstanceworldData`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o324196205"></a>
### `dbo._GET_GUILD_GOLD` · P3
9 satır · SELECT×1 · 1 bağımlılık kaydı · ID 324196205 · son DDL 2015-01-02

Başvurular — `_Guild`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o405576483"></a>
### `dbo._GET_REMAIN_SILK` · P2
19 satır · EXEC×1 · 1 bağımlılık kaydı · ID 405576483 · son DDL 2015-01-02

Başvurular — `SRO_R_ACCOUNTDB.dbo._GETSILKDATAFORGAMESERVER`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SRO_R_ACCOUNTDB.dbo._GETSILKDATAFORGAMESERVER` için ortam eşlemesini doğrula.

<a id="o1287675635"></a>
### `dbo._GET_USER_GOLD` · P3
10 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1287675635 · son DDL 2015-01-02

Başvurular — `_AccountJID`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o676197459"></a>
### `dbo._GetAvatarInventoryItem` · P3
16 satır · SELECT×2 · 3 bağımlılık kaydı · ID 676197459 · son DDL 2015-01-02

Başvurular — `_Char`, `_InventoryForAvatar`, `_Items`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1093578934"></a>
### `dbo._GetAvatarInventoryItemBySerial` · İzle
7 satır · SELECT×1 · 0 bağımlılık kaydı · ID 1093578934 · son DDL 2012-06-28

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1479676319"></a>
### `dbo._GetCharIDByName` · P3
14 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1479676319 · son DDL 2015-01-02

Başvurular — `_CHAR`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o308196148"></a>
### `dbo._GetCharTrainingCamp` · P3
26 satır · SELECT×3 · 2 bağımlılık kaydı · ID 308196148 · son DDL 2015-01-02

Başvurular — `_Char`, `_TrainingCampMember`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1556200594"></a>
### `dbo._GetChestItem` · P3
97 satır · SELECT×6 INSERT×2 · 5 bağımlılık kaydı · ID 1556200594 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Char`, `_Chest`, `_Items`, `_User`

- **P3 DÖNGÜ** — L80 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L95 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L72 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1540200537"></a>
### `dbo._GetChestItemBySerial` · P3
56 satır · SELECT×4 · 3 bağımlılık kaydı · ID 1540200537 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Chest`, `_Items`

- **P3 OKUMA** — L33 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1611152785"></a>
### `dbo._GetEngagedCOSID` · P3
12 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1611152785 · son DDL 2015-01-02

Başvurular — `_CHAR`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1444200195"></a>
### `dbo._GetGuildChestItem` · P3
87 satır · SELECT×3 INSERT×2 · 3 bağımlılık kaydı · ID 1444200195 · son DDL 2015-01-02

Başvurular — `_Guild`, `_GuildChest`, `_Items`

- **P3 DÖNGÜ** — L68 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L85 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L59 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o610101214"></a>
### `dbo._GetGuildChestItemBySerial` · İzle
6 satır · SELECT×1 · 0 bağımlılık kaydı · ID 610101214 · son DDL 2012-06-28

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1428200138"></a>
### `dbo._GETGUILDID_BY_GUILDNAME` · P3
13 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1428200138 · son DDL 2015-01-02

Başvurular — `_Guild`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1412200081"></a>
### `dbo._GetInventoryItem` · P3
16 satır · SELECT×2 · 3 bağımlılık kaydı · ID 1412200081 · son DDL 2015-01-02

Başvurular — `_Char`, `_Inventory`, `_Items`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o626101271"></a>
### `dbo._GetInventoryItemBySerial` · İzle
7 satır · SELECT×1 · 0 bağımlılık kaydı · ID 626101271 · son DDL 2012-06-28

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1396200024"></a>
### `dbo._GetItemList` · P3
26 satır · SELECT×3 · 2 bağımlılık kaydı · ID 1396200024 · son DDL 2015-01-02

Başvurular — `_Inventory`, `_char`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1659152956"></a>
### `dbo._GETJID_BY_CHARNAME` · P3
28 satır · SELECT×5 · 2 bağımlılık kaydı · ID 1659152956 · son DDL 2015-01-02

Başvurular — `_User`, `_char`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1643152899"></a>
### `dbo._GetLatestItemSerial` · İzle
5 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1643152899 · son DDL 2015-01-02

Başvurular — `_LatestItemSerial`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1627152842"></a>
### `dbo._GetLatestRegionID` · P3
8 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1627152842 · son DDL 2015-01-02

Başvurular — `_Char`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o688721506"></a>
### `dbo._GetNeededSlotCountByBuyPackageItem` · P3
73 satır · SELECT×2 EXEC×1 · 3 bağımlılık kaydı · ID 688721506 · son DDL 2015-01-02

Başvurular — `_GetScrapItemCount`, `_RefObjCommon`, `_RefScrapOfPackageItem`

- **P3 OKUMA** — L29 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1595152728"></a>
### `dbo._GetNPCPosByCodeName` · İzle
52 satır · SELECT×4 · 4 bağımlılık kaydı · ID 1595152728 · son DDL 2015-01-02

Başvurular — `Tab_RefHive`, `Tab_RefNest`, `Tab_RefTactics`, `_RefObjCommon`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1579152671"></a>
### `dbo._GetObjCountry` · İzle
18 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1579152671 · son DDL 2015-01-02

Başvurular — `_RefObjCommon`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1563152614"></a>
### `dbo._GetOldTrijobData` · P3
26 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1563152614 · son DDL 2015-01-02

Başvurular — `_OldTrijob`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1367675920"></a>
### `dbo._GetRecvWebCashItemHistory` · P2
51 satır · SELECT×6 · 2 bağımlılık kaydı · ID 1367675920 · son DDL 2015-01-02

Başvurular — `SRO_R_Accountdb.DBO.WEB_ITEM_GIVE_LIST`, `_Char`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SRO_R_Accountdb.DBO.WEB_ITEM_GIVE_LIST` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L45 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o1351675863"></a>
### `dbo._GetRefSkillGroupID` · İzle
8 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1351675863 · son DDL 2015-01-02

Başvurular — `_RefSkillGroup`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1335675806"></a>
### `dbo._GetRefSkillID` · İzle
9 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1335675806 · son DDL 2015-01-02

Başvurular — `_RefSkill`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1319675749"></a>
### `dbo._GetReward_ConsignmentTrade` · P3
110 satır · SELECT×7 · 2 bağımlılık kaydı · ID 1319675749 · son DDL 2015-01-02

Başvurular — `_ConsignmentTrade_Invest`, `_ConsignmentTrade_Progress`

- **P3 YILDIZ** — L43 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o292196091"></a>
### `dbo._GetScrapItemCount` · P3
18 satır · SELECT×1 · 1 bağımlılık kaydı · ID 292196091 · son DDL 2015-01-02

Başvurular — `_RefScrapOfPackageItem`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o389576426"></a>
### `dbo._GetSilkHistory` · P3
55 satır · EXEC×1 · 0 bağımlılık kaydı · ID 389576426 · son DDL 2012-06-28

- **P3 DİNAMİK** — L54 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.

<a id="o791673868"></a>
### `dbo._GetTradeConflictJobCount` · İzle
10 satır · SELECT×1 · 1 bağımlılık kaydı · ID 791673868 · son DDL 2015-01-02

Başvurular — `_UserTradeConflictJob`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o775673811"></a>
### `dbo._GetTradeConflictUserJob` · İzle
12 satır · SELECT×1 · 1 bağımlılık kaydı · ID 775673811 · son DDL 2015-01-02

Başvurular — `_UserTradeConflictJob`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o660197402"></a>
### `dbo._GetUserFestivalMaxScore` · P3
10 satır · SELECT×2 · 1 bağımlılık kaydı · ID 660197402 · son DDL 2015-01-02

Başvurular — `_UserFestivalScore`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L6 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o779201876"></a>
### `dbo._GetWebInventoryItemData_By_ReqIndex` · P3
27 satır · SELECT×5 · 1 bağımlılık kaydı · ID 779201876 · son DDL 2015-01-02

Başvurular — `_BuyCashItemList_By_Web`

- **P3 OKUMA** — L16 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o795201933"></a>
### `dbo._GetWebInventoryItemData_By_ReqPage` · P3
76 satır · SELECT×8 · 1 bağımlılık kaydı · ID 795201933 · son DDL 2015-01-02

Başvurular — `_BuyCashItemList_By_Web`

- **P3 OKUMA** — L29 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L34 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1680725040"></a>
### `dbo._Guild_AddMember` · P3
22 satır · SELECT×1 EXEC×1 · 2 bağımlılık kaydı · ID 1680725040 · son DDL 2015-01-02

Başvurular — `_Guild`, `_Guild_FnAddMember`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1664724983"></a>
### `dbo._Guild_Create` · P3
53 satır · SELECT×1 INSERT×1 EXEC×3 · 5 bağımlılık kaydı · ID 1664724983 · son DDL 2015-01-02

Başvurular — `_Guild`, `_GuildMember`, `_Guild_CreateChest_NoTX`, `_Guild_FnAddMember`, `_Guild_IsExistingGuildName`

- **P3 KİMLİK** — L28 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L21 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o187147712"></a>
### `dbo._Guild_CreateChest_NoTX` · P3
16 satır · SELECT×1 INSERT×1 · 2 bağımlılık kaydı · ID 187147712 · son DDL 2015-01-02

Başvurular — `_GuildChest`, `_RefDummySlot`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o400720480"></a>
### `dbo._Guild_Delegate_Master` · P3
76 satır · SELECT×3 UPDATE×2 · 1 bağımlılık kaydı · ID 400720480 · son DDL 2015-01-02

Başvurular — `_GuildMember`

- **P3 İŞLEM** — L41 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o640721335"></a>
### `dbo._Guild_DeleteChest_NoTX` · P3
32 satır · SELECT×1 DELETE×1 EXEC×1 · 2 bağımlılık kaydı · ID 640721335 · son DDL 2015-01-02

Başvurular — `_GuildChest`, `_STRG_FREE_ITEM_NoTX`

- **P3 DÖNGÜ** — L12 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L7 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1568724641"></a>
### `dbo._Guild_DeleteGuild` · P3
23 satır · EXEC×2 · 2 bağımlılık kaydı · ID 1568724641 · son DDL 2015-01-02

Başvurular — `_Guild_DeleteChest_NoTX`, `_Guild_DeleteGuild_NoTX`

- **P3 İŞLEM** — L5 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o656721392"></a>
### `dbo._Guild_DeleteGuild_NoTX` · P3
39 satır · SELECT×3 UPDATE×1 DELETE×2 · 3 bağımlılık kaydı · ID 656721392 · son DDL 2015-01-02

Başvurular — `_Char`, `_Guild`, `_GuildMember`

- **P3 DÖNGÜ** — L25 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L19 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1552724584"></a>
### `dbo._Guild_DelMember` · P3
16 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1552724584 · son DDL 2015-01-02

Başvurular — `_Guild_DelMember_NoTX`

- **P3 İŞLEM** — L6 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o720721620"></a>
### `dbo._Guild_DelMember_NoTX` · İzle
32 satır · SELECT×2 UPDATE×1 DELETE×1 · 3 bağımlılık kaydı · ID 720721620 · son DDL 2015-01-02

Başvurular — `_Char`, `_Guild`, `_GuildMember`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o704721563"></a>
### `dbo._Guild_FnAddMember` · P3
69 satır · SELECT×5 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 704721563 · son DDL 2015-01-02

Başvurular — `_Char`, `_GuildMember`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1547152557"></a>
### `dbo._Guild_Is_Master_Candidators` · P3
22 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1547152557 · son DDL 2015-01-02

Başvurular — `_char`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1588200708"></a>
### `dbo._Guild_IsExistingGuildName` · P3
19 satır · SELECT×3 · 2 bağımlılık kaydı · ID 1588200708 · son DDL 2015-01-02

Başvurular — `_Guild`, `_PreoccupancyName`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1307151702"></a>
### `dbo._Guild_Master_Election_Available` · P3
22 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1307151702 · son DDL 2015-01-02

Başvurular — `_char`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1749581271"></a>
### `dbo._Guild_MatchHostileGuild` · P3
22 satır · INSERT×2 · 1 bağımlılık kaydı · ID 1749581271 · son DDL 2015-01-02

Başvurular — `_HostileGuild`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L5 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o992722589"></a>
### `dbo._Guild_RefreshMemberStatus` · İzle
33 satır · UPDATE×5 · 1 bağımlılık kaydı · ID 992722589 · son DDL 2015-01-02

Başvurular — `_GuildMember`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o976722532"></a>
### `dbo._Guild_ResetSiegeAuthority` · İzle
11 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 976722532 · son DDL 2015-01-02

Başvurular — `_GuildMember`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o240719910"></a>
### `dbo._GuildWar_AccountCombatResult` · P3
55 satır · SELECT×1 UPDATE×4 · 2 bağımlılık kaydı · ID 240719910 · son DDL 2015-01-02

Başvurular — `_GuildMember`, `_GuildWar`

- **P3 KİMLİK** — L54 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L15 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1136723102"></a>
### `dbo._GuildWar_Begin` · P3
43 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1136723102 · son DDL 2015-01-02

Başvurular — `_GuildWar`

- **P3 KİMLİK** — L42 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L20 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L33 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1120723045"></a>
### `dbo._GuildWar_EndOfWar` · P3
29 satır · SELECT×1 UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 1120723045 · son DDL 2015-01-02

Başvurular — `_Guild`, `_GuildWar`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o437576597"></a>
### `dbo._HLP_RemoveForeignkey` · P3
51 satır · SELECT×8 EXEC×2 · 0 bağımlılık kaydı · ID 437576597 · son DDL 2012-06-28

- **P3 DÖNGÜ** — L14 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 DİNAMİK** — L21 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 İMLEÇ** — L8 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o404196490"></a>
### `dbo._InitCharStat` · İzle
23 satır · SELECT×1 UPDATE×2 · 2 bağımlılık kaydı · ID 404196490 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharSkillMastery`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1984726123"></a>
### `dbo._Initialize_All_Skill` · P3
173 satır · SELECT×15 UPDATE×3 DELETE×1 EXEC×2 · 14 bağımlılık kaydı · ID 1984726123 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharSkill`, `_CharSkillMastery`, `_ClientConfig`, `_GetObjCountry`, `_Inventory`, `_ItemPool`, `_Items`, `_RefCharDefault_Skill`, `_RefLevel`, `_RefObjCommon`, `_RefObjItem`, `_RefSkill`, `_STRG_DEL_ITEM_NoTX`

- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L53 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L42 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1152723159"></a>
### `dbo._InitializeCharSkill_Invest_n_Withdraw` · P3
46 satır · SELECT×3 INSERT×1 UPDATE×2 DELETE×1 EXEC×2 · 6 bağımlılık kaydı · ID 1152723159 · son DDL 2015-01-02

Başvurular — `_CalcCharWithdrawSkill_n_Mastery`, `_CalcInvestedSP_Skill_n_Mastery`, `_Char`, `_CharSkill`, `_CharSkillMastery`, `_RefCharDefault_Skill`

- **P3 DÖNGÜ** — L24 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 YILDIZ** — L42 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L21 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1207675350"></a>
### `dbo._InitializeOffsetItemUpgradeNReinforceRatio` · P3
18 satır · SELECT×12 INSERT×1 · 1 bağımlılık kaydı · ID 1207675350 · son DDL 2015-01-02

Başvurular — `_OffsetItemUpgradeNReinforceRatio`

- **P3 SATIR** — L3 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.

<a id="o1191675293"></a>
### `dbo._InitializeServerEvent` · P3
44 satır · SELECT×3 INSERT×1 DELETE×2 · 3 bağımlılık kaydı · ID 1191675293 · son DDL 2015-01-02

Başvurular — `_RefServerEvent`, `_ServerEvent`, `_ServerEventReward`

- **P3 DÖNGÜ** — L26 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L20 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1312723729"></a>
### `dbo._InitSiegeFortressStruct` · P3
46 satır · SELECT×3 UPDATE×1 · 3 bağımlılık kaydı · ID 1312723729 · son DDL 2015-01-02

Başvurular — `_RefObjChar`, `_RefObjCommon`, `_SiegeFortressStruct`

- **P3 DÖNGÜ** — L17 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L12 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1175675236"></a>
### `dbo._Insert_ConsignmentTrade` · P3
14 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1175675236 · son DDL 2015-01-02

Başvurular — `_ConsignmentTrade_Progress`

- **P3 KİMLİK** — L13 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o1159675179"></a>
### `dbo._Insert_ConsignmentTrade_PrevInvestCharLog` · İzle
53 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1159675179 · son DDL 2015-01-02

Başvurular — `_ConsignmentTrade_PrevInvestCharLog`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1010102639"></a>
### `dbo._Insert_ConsignmentTrade_RewardCharLog` · P3
14 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1010102639 · son DDL 2015-01-02

Başvurular — `_ConsignmentTrade_RewardCharLog`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o1111675008"></a>
### `dbo._Insert_PathPositionRememberPathPatrol` · P3
40 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1111675008 · son DDL 2015-01-02

Başvurular — `_PathPositionRememberPathPatrol`

- **P3 YILDIZ** — L18 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1104722988"></a>
### `dbo._InsertCharTrijobSafeTradeData` · İzle
35 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1104722988 · son DDL 2015-01-02

Başvurular — `_CharTrijobSafeTrade`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o484196775"></a>
### `dbo._InsertDummySlotForExtention` · P3
60 satır · SELECT×2 INSERT×1 DELETE×1 · 3 bağımlılık kaydı · ID 484196775 · son DDL 2015-01-02

Başvurular — `_Char`, `_Inventory`, `_RefDummySlot`

- **P3 İŞLEM** — L41 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1291151645"></a>
### `dbo._InsertEndQuestinCharByName` · P3
20 satır · SELECT×5 INSERT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 1291151645 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharQuest`, `_RefQuest`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o658101385"></a>
### `dbo._InsertEntryTicketCandidatesList` · P3
20 satır · INSERT×1 · 1 bağımlılık kaydı · ID 658101385 · son DDL 2015-01-02

Başvurular — `_EntryTicketCandidatesList`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1195151303"></a>
### `dbo._InsertEntryTicketDrawingList` · P3
22 satır · SELECT×1 INSERT×1 · 2 bağımlılık kaydı · ID 1195151303 · son DDL 2015-01-02

Başvurular — `_EntryTicketDrawingList`, `_RefEntryTicket`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L5 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1179151246"></a>
### `dbo._InsertEntryTicketWinnerList` · P3
40 satır · SELECT×3 INSERT×1 · 4 bağımlılık kaydı · ID 1179151246 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_EntryTicketWinnerList`, `_RefEntryTicket`, `_RefObjCommon`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1163151189"></a>
### `dbo._InsertKeepDelCharName` · İzle
12 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1163151189 · son DDL 2015-01-02

Başvurular — `_KeepDelCharName`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1252199511"></a>
### `dbo._InsertMemoBlock` · P3
40 satır · SELECT×4 INSERT×1 · 3 bağımlılık kaydı · ID 1252199511 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharNameList`, `_MemoBlock`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L28 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1899153811"></a>
### `dbo._InsertQuestinCharByName` · P3
19 satır · SELECT×5 INSERT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 1899153811 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharQuest`, `_RefQuest`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1604200765"></a>
### `dbo._InsertQuotation` · İzle
82 satır · SELECT×2 INSERT×1 UPDATE×1 EXEC×2 · 3 bağımlılık kaydı · ID 1604200765 · son DDL 2015-01-02

Başvurular — `_FindRefObjCommonID`, `_ItemQuotation`, `_RefShopGroup`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1275151588"></a>
### `dbo._InsertRefDefaultQuest` · P3
17 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1275151588 · son DDL 2015-01-02

Başvurular — `_RefCharDefault_Quest`

- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1259151531"></a>
### `dbo._InsertRefDropClassSel_Alchemy_Tablet` · P3
28 satır · SELECT×1 INSERT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1259151531 · son DDL 2015-01-02

Başvurular — `_RefDropClassSel_Alchemy_Tablet`

- **P3 YILDIZ** — L17 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1243151474"></a>
### `dbo._InsertRefDropClassSel_Ammo` · İzle
17 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1243151474 · son DDL 2015-01-02

Başvurular — `_RefDropClassSel_Ammo`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1227151417"></a>
### `dbo._InsertRefDropClassSel_Coin` · İzle
11 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1227151417 · son DDL 2015-01-02

Başvurular — `_RefDropClassSel_Coin`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1211151360"></a>
### `dbo._InsertRefDropClassSel_Cure` · İzle
30 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1211151360 · son DDL 2015-01-02

Başvurular — `_RefDropClassSel_Cure`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o674101442"></a>
### `dbo._InsertRefDropClassSel_Enchant` · P3
218 satır · INSERT×1 · 1 bağımlılık kaydı · ID 674101442 · son DDL 2015-01-02

Başvurular — `_RefDropClassSel_Enchant`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o1403152044"></a>
### `dbo._InsertRefDropClassSel_Equip` · İzle
62 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1403152044 · son DDL 2015-01-02

Başvurular — `_RefDropClassSel_Equip`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o27147142"></a>
### `dbo._InsertRefDropClassSel_RareEquip` · İzle
62 satır · INSERT×1 · 1 bağımlılık kaydı · ID 27147142 · son DDL 2015-01-02

Başvurular — `_RefDropClassSel_RareEquip`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o11147085"></a>
### `dbo._InsertRefDropClassSel_Recover` · İzle
19 satır · INSERT×1 · 1 bağımlılık kaydı · ID 11147085 · son DDL 2015-01-02

Başvurular — `_RefDropClassSel_Recover`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2142630676"></a>
### `dbo._InsertRefDropClassSel_Reinforce` · İzle
11 satır · INSERT×1 · 1 bağımlılık kaydı · ID 2142630676 · son DDL 2015-01-02

Başvurular — `_RefDropClassSel_Reinforce`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2126630619"></a>
### `dbo._InsertRefDropClassSel_Scroll` · İzle
11 satır · INSERT×1 · 1 bağımlılık kaydı · ID 2126630619 · son DDL 2015-01-02

Başvurular — `_RefDropClassSel_Scroll`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2110630562"></a>
### `dbo._InsertRefDropGold` · P3
39 satır · SELECT×3 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 2110630562 · son DDL 2015-01-02

Başvurular — `_RefDropGold`

- **P3 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o16719112"></a>
### `dbo._InsertRefDropItemAssign` · İzle
21 satır · INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 16719112 · son DDL 2015-01-02

Başvurular — `_FindRefObjCommonID`, `_RefDropItemAssign`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2046630334"></a>
### `dbo._InsertRefDropOptLevel` · P3
38 satır · SELECT×3 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 2046630334 · son DDL 2015-01-02

Başvurular — `_RefDropOptLvlSel`

- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2030630277"></a>
### `dbo._InsertRefEvent` · P3
18 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 2030630277 · son DDL 2015-01-02

Başvurular — `_RefEvent`

- **P3 YILDIZ** — L8 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o2014630220"></a>
### `dbo._InsertRefEventFestivalReward` · P3
23 satır · SELECT×1 INSERT×1 · 2 bağımlılık kaydı · ID 2014630220 · son DDL 2015-01-02

Başvurular — `_RefEventFestivalReward`, `_RefObjCommon`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1998630163"></a>
### `dbo._InsertRefEventZone` · İzle
39 satır · SELECT×2 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1998630163 · son DDL 2015-01-02

Başvurular — `_RefEventZone`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1982630106"></a>
### `dbo._InsertRefFmnCategoryTree` · P3
37 satır · SELECT×2 INSERT×2 · 2 bağımlılık kaydı · ID 1982630106 · son DDL 2015-01-02

Başvurular — `_RefFmnCategoryTree`, `_RefFmnTidGroup`

- **P3 YILDIZ** — L21 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L12 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1966630049"></a>
### `dbo._InsertRefFmnTidGroup` · P3
9 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1966630049 · son DDL 2015-01-02

Başvurular — `_RefFmnTidGroup`

- **P3 YILDIZ** — L5 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1950629992"></a>
### `dbo._InsertRefFmnTidGroupMap` · P3
29 satır · SELECT×2 INSERT×1 · 2 bağımlılık kaydı · ID 1950629992 · son DDL 2015-01-02

Başvurular — `_RefFmnTidGroup`, `_RefFmnTidGroupMap`

- **P3 YILDIZ** — L14 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L12 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1934629935"></a>
### `dbo._InsertRefLevel` · P3
39 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1934629935 · son DDL 2015-01-02

Başvurular — `_RefLevel`

- **P3 YILDIZ** — L17 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L15 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1918629878"></a>
### `dbo._InsertRefMagicOpt` · P3
136 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1918629878 · son DDL 2015-01-02

Başvurular — `_RefMagicOpt`

- **P3 YILDIZ** — L74 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1902629821"></a>
### `dbo._InsertRefMagicOptAssign` · P3
54 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1902629821 · son DDL 2015-01-02

Başvurular — `_RefMagicOptAssign`

- **P3 YILDIZ** — L33 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1387151987"></a>
### `dbo._InsertRefQuest` · P3
32 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1387151987 · son DDL 2015-01-02

Başvurular — `_RefQuest`

- **P3 YILDIZ** — L13 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1371151930"></a>
### `dbo._InsertRefRegion` · P3
47 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1371151930 · son DDL 2015-01-02

Başvurular — `_RefRegion`

- **P3 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1355151873"></a>
### `dbo._InsertRefRegionBindOptionalFunction` · P2
33 satır · SELECT×2 INSERT×1 · 3 bağımlılık kaydı · ID 1355151873 · son DDL 2015-01-02

Başvurular — `_RefGame_World`, `_RefRegion`, `_RefRegionBindOptionalFunction`

- **P2 İŞLEM** — L29 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 YILDIZ** — L23 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1339151816"></a>
### `dbo._InsertRefReinforceLimitDegree` · İzle
29 satır · SELECT×2 INSERT×1 · 2 bağımlılık kaydı · ID 1339151816 · son DDL 2015-01-02

Başvurular — `_RefObjCommon`, `_RefReinforceLimitDegree`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1323151759"></a>
### `dbo._InsertRefShopItemGroup` · P3
28 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1323151759 · son DDL 2015-01-02

Başvurular — `_RefShopItemGroup`

- **P3 YILDIZ** — L8 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L6 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1572200651"></a>
### `dbo._InsertRefSiegeBlessBuff` · P3
49 satır · SELECT×2 INSERT×1 · 3 bağımlılık kaydı · ID 1572200651 · son DDL 2015-01-02

Başvurular — `_RefSiegeBlessBuff`, `_RefSiegeFortress`, `_RefSkill`

- **P3 İŞLEM** — L37 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1531152500"></a>
### `dbo._InsertRefSiegeFortressBattleRank` · P3
41 satır · SELECT×2 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 1531152500 · son DDL 2015-01-02

Başvurular — `_RefSiegeFortressBattleRank`, `_RefSkill`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L22 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L20 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1515152443"></a>
### `dbo._InsertRefSiegeFortressGuard` · P3
49 satır · SELECT×3 INSERT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 1515152443 · son DDL 2015-01-02

Başvurular — `_RefObjCommon`, `_RefSiegeFortress`, `_RefSiegeFortressGuard`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L30 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L28 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1499152386"></a>
### `dbo._InsertRefSiegeFortressItemForge` · P3
52 satır · SELECT×3 INSERT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 1499152386 · son DDL 2015-01-02

Başvurular — `_RefObjCommon`, `_RefSiegeFortress`, `_RefSiegeFortressItemForge`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L33 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L31 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1483152329"></a>
### `dbo._InsertRefSiegeStructUpgrade` · P3
32 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1483152329 · son DDL 2015-01-02

Başvurular — `_RefSiegeStructUpgrade`

- **P3 YILDIZ** — L12 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1467152272"></a>
### `dbo._InsertRefSkillGroupID` · P3
19 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1467152272 · son DDL 2015-01-02

Başvurular — `_RefSkillGroup`

- **P3 KİMLİK** — L17 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o1451152215"></a>
### `dbo._InsertSchedule` · İzle
28 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1451152215 · son DDL 2015-01-02

Başvurular — `_Schedule`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1435152158"></a>
### `dbo._InsertServerEvent` · P3
44 satır · SELECT×4 INSERT×1 · 2 bağımlılık kaydı · ID 1435152158 · son DDL 2015-01-02

Başvurular — `_RefServerEvent`, `_ServerEvent`

- **P3 DÖNGÜ** — L18 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 YILDIZ** — L21 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L12 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1419152101"></a>
### `dbo._InsertServerEventReward` · P3
13 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1419152101 · son DDL 2015-01-02

Başvurular — `_ServerEventReward`

- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1904725838"></a>
### `dbo._InsertSiegeFortress` · P3
26 satır · SELECT×2 INSERT×1 EXEC×1 · 4 bağımlılık kaydı · ID 1904725838 · son DDL 2015-01-02

Başvurular — `_InsertSiegeFortressStruct`, `_RefSiegeFortress`, `_SiegeFortress`, `dbo._SiegeFortress`

- **P3 DÖNGÜ** — L10 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L12 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L5 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1584724698"></a>
### `dbo._InsertSiegeFortressStruct` · P3
69 satır · SELECT×6 INSERT×1 · 8 bağımlılık kaydı · ID 1584724698 · son DDL 2015-01-02

Başvurular — `_RefEventZone`, `_RefGame_World`, `_RefGame_World_Config`, `_RefObjChar`, `_RefObjCommon`, `_RefSiegeFortress`, `_SiegeFortressStruct`, `dbo._SiegeFortressStruct`

- **P3 DÖNGÜ** — L33 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L56 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L15 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o980198542"></a>
### `dbo._InsertToChestInfo` · P3
20 satır · SELECT×5 INSERT×2 · 3 bağımlılık kaydı · ID 980198542 · son DDL 2015-01-02

Başvurular — `_Chest`, `_ChestInfo`, `_User`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L16 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o171147655"></a>
### `dbo._Invest_ConsignmentTrade` · İzle
22 satır · SELECT×2 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 171147655 · son DDL 2015-01-02

Başvurular — `_ConsignmentTrade_Invest`, `_ConsignmentTrade_Progress`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o155147598"></a>
### `dbo._IsExistingCharName` · P3
40 satır · SELECT×4 · 3 bağımlılık kaydı · ID 155147598 · son DDL 2015-01-02

Başvurular — `_CharNameList`, `_CharNickNameList`, `_PreoccupancyName`

- **P3 OKUMA** — L27 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o820197972"></a>
### `dbo._IsValidPaymentDeviceOfPackageItemCost` · İzle
28 satır · SELECT×1 · 1 bağımlılık kaydı · ID 820197972 · son DDL 2015-01-02

Başvurular — `_RefPricePolicyOfItem`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o139147541"></a>
### `dbo._LinkRefRegions` · P2
143 satır · SELECT×8 UPDATE×8 EXEC×2 · 2 bağımlılık kaydı · ID 139147541 · son DDL 2015-01-02

Başvurular — `_RefRegion`, `_RefRegionBindAssocServer`

- **P2 İŞLEM** — L29 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 DÖNGÜ** — L43 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 DİNAMİK** — L46 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 İMLEÇ** — L51 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o123147484"></a>
### `dbo._LoadItemUpgradeNReinforceRatio` · İzle
7 satır · SELECT×1 · 2 bağımlılık kaydı · ID 123147484 · son DDL 2015-01-02

Başvurular — `_OffsetItemUpgradeNReinforceRatio`, `_RefItemUpgradeNReinforceRatio`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o779149821"></a>
### `dbo._Log_SEEK_N_DESTROY_ITEM_SELECT` · P3
15 satır · SELECT×1 · 1 bağımlılık kaydı · ID 779149821 · son DDL 2015-01-02

Başvurular — `_Log_SEEK_N_DESTROY_ITEM_FAST`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1888725781"></a>
### `dbo._MakeResultItem_By_Recipe` · P3
598 satır · SELECT×79 INSERT×5 UPDATE×5 EXEC×3 · 12 bağımlılık kaydı · ID 1888725781 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharAlchemy_MK_Recipe`, `_Inventory`, `_Items`, `_RefAlchemy_MK_MaterialGroup`, `_RefAlchemy_MK_Recipe`, `_RefAlchemy_MK_ResultGroup`, `_RefObjCommon`, `_RefObjItem`, `_STRG_ADD_EQUIP_NORMAL_NoTX`, `_STRG_ADD_EXPENDABLE_NoTX`, `_STRG_DEL_ITEM_NoTX`

- **P3 DÖNGÜ** — L207 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L32 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L32 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L56 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o843150049"></a>
### `dbo._MakeResurrectAbuserList` · P2
97 satır · SELECT×10 INSERT×2 UPDATE×1 DELETE×1 · 4 bağımlılık kaydı · ID 843150049 · son DDL 2015-01-02

Başvurular — `SR_INTERNAL_LOG.dbo._LogEventChar`, `SR_R_Shard1_LOG.dbo._LogEventChar`, `_Char`, `_TempSuspiciousUser`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SR_INTERNAL_LOG.dbo._LogEventChar`, `SR_R_Shard1_LOG.dbo._LogEventChar` için ortam eşlemesini doğrula.
- **P3 DÖNGÜ** — L36 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L30 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SATIR** — L8 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L6 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L28 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o827149992"></a>
### `dbo._ManageCharTradeConflictJob_Kill` · İzle
31 satır · SELECT×1 INSERT×1 DELETE×1 · 1 bağımlılık kaydı · ID 827149992 · son DDL 2015-01-02

Başvurular — `_CharTradeConflictJob_Kill`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2052202361"></a>
### `dbo._Memo_Add` · P3
65 satır · SELECT×4 INSERT×1 · 3 bağımlılık kaydı · ID 2052202361 · son DDL 2015-01-02

Başvurular — `_Char`, `_Memo`, `_MemoBlock`

- **P3 KİMLİK** — L64 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L34 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L46 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L10 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2036202304"></a>
### `dbo._Memo_Delete` · İzle
10 satır · DELETE×1 · 1 bağımlılık kaydı · ID 2036202304 · son DDL 2015-01-02

Başvurular — `_Memo`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o59147256"></a>
### `dbo._MERGE_GET_CHARCOSID` · P3
12 satır · SELECT×1 · 1 bağımlılık kaydı · ID 59147256 · son DDL 2015-01-02

Başvurular — `_TMP_CHARCOSID_CONVERSION`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o43147199"></a>
### `dbo._MERGE_GET_CHARID` · P3
12 satır · SELECT×1 · 1 bağımlılık kaydı · ID 43147199 · son DDL 2015-01-02

Başvurular — `_TMP_CHARID_CONVERSION`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2094630505"></a>
### `dbo._MERGE_GET_GUILDID` · P3
12 satır · SELECT×1 · 1 bağımlılık kaydı · ID 2094630505 · son DDL 2015-01-02

Başvurular — `_TMP_GUILDID_CONVERSION`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2078630448"></a>
### `dbo._MERGE_GET_ITEMID` · P3
12 satır · SELECT×1 · 1 bağımlılık kaydı · ID 2078630448 · son DDL 2015-01-02

Başvurular — `_TMP_ITEMID_CONVERSION`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2062630391"></a>
### `dbo._MERGE_INSERT_ACCOUNTJID` · P3
31 satır · SELECT×4 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 2062630391 · son DDL 2015-01-02

Başvurular — `_AccountJID`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2068202418"></a>
### `dbo._MERGE_INSERT_ALLIANCE` · P3
174 satır · SELECT×10 INSERT×1 UPDATE×8 EXEC×8 · 3 bağımlılık kaydı · ID 2068202418 · son DDL 2015-01-02

Başvurular — `_AlliedClans`, `_Guild`, `_MERGE_GET_GUILDID`

- **P3 KİMLİK** — L91 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o644197345"></a>
### `dbo._MERGE_INSERT_CHAR` · P3
115 satır · SELECT×6 INSERT×2 EXEC×2 · 3 bağımlılık kaydı · ID 644197345 · son DDL 2015-01-02

Başvurular — `_Char`, `_MERGE_GET_GUILDID`, `_TMP_CHARID_CONVERSION`

- **P3 DİNAMİK** — L107 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 KİMLİK** — L87 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o628197288"></a>
### `dbo._MERGE_INSERT_CHARCOS` · P3
59 satır · SELECT×4 INSERT×2 EXEC×1 · 3 bağımlılık kaydı · ID 628197288 · son DDL 2015-01-02

Başvurular — `_CharCos`, `_MERGE_GET_CHARID`, `_TMP_CHARCOSID_CONVERSION`

- **P3 KİMLİK** — L41 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o612197231"></a>
### `dbo._MERGE_INSERT_CHARQUEST` · İzle
30 satır · SELECT×3 INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 612197231 · son DDL 2015-01-02

Başvurular — `_CharQuest`, `_MERGE_GET_CHARID`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o596197174"></a>
### `dbo._MERGE_INSERT_CHARSKILL` · İzle
25 satır · SELECT×3 INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 596197174 · son DDL 2015-01-02

Başvurular — `_CharSkill`, `_MERGE_GET_CHARID`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o580197117"></a>
### `dbo._MERGE_INSERT_CHARSKILLMASTERY` · İzle
25 satır · SELECT×3 INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 580197117 · son DDL 2015-01-02

Başvurular — `_CharSkillMastery`, `_MERGE_GET_CHARID`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o564197060"></a>
### `dbo._MERGE_INSERT_DELETEDCHAR` · İzle
25 satır · SELECT×3 INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 564197060 · son DDL 2015-01-02

Başvurular — `_DeletedChar`, `_MERGE_GET_CHARID`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o548197003"></a>
### `dbo._MERGE_INSERT_GUILD` · P3
42 satır · SELECT×4 INSERT×2 · 2 bağımlılık kaydı · ID 548197003 · son DDL 2015-01-02

Başvurular — `_Guild`, `_TMP_GUILDID_CONVERSION`

- **P3 KİMLİK** — L31 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o1056722817"></a>
### `dbo._MERGE_INSERT_GUILDMEMBER` · İzle
54 satır · SELECT×6 INSERT×1 EXEC×2 · 4 bağımlılık kaydı · ID 1056722817 · son DDL 2015-01-02

Başvurular — `_Char`, `_GuildMember`, `_MERGE_GET_CHARID`, `_MERGE_GET_GUILDID`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1040722760"></a>
### `dbo._MERGE_INSERT_GUILDWAR` · İzle
41 satır · SELECT×4 INSERT×1 EXEC×2 · 2 bağımlılık kaydı · ID 1040722760 · son DDL 2015-01-02

Başvurular — `_GuildWar`, `_MERGE_GET_GUILDID`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o804197915"></a>
### `dbo._MERGE_INSERT_INVCOS` · İzle
40 satır · SELECT×4 INSERT×1 EXEC×2 · 3 bağımlılık kaydı · ID 804197915 · son DDL 2015-01-02

Başvurular — `_InvCos`, `_MERGE_GET_CHARCOSID`, `_MERGE_GET_ITEMID`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o788197858"></a>
### `dbo._MERGE_INSERT_INVENTORY` · İzle
40 satır · SELECT×4 INSERT×1 EXEC×2 · 3 bağımlılık kaydı · ID 788197858 · son DDL 2015-01-02

Başvurular — `_Inventory`, `_MERGE_GET_CHARID`, `_MERGE_GET_ITEMID`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o772197801"></a>
### `dbo._MERGE_INSERT_ITEM` · P3
80 satır · SELECT×5 INSERT×3 EXEC×1 · 5 bağımlılık kaydı · ID 772197801 · son DDL 2015-01-02

Başvurular — `_ItemPool`, `_Items`, `_MERGE_GET_CHARCOSID`, `_RefObjCommon`, `_TMP_ITEMID_CONVERSION`

- **P3 KİMLİK** — L63 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o756197744"></a>
### `dbo._MERGE_INSERT_MEMO` · İzle
27 satır · SELECT×3 INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 756197744 · son DDL 2015-01-02

Başvurular — `_MERGE_GET_CHARID`, `_Memo`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o740197687"></a>
### `dbo._MERGE_INSERT_STATICAVATAR` · İzle
41 satır · SELECT×3 INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 740197687 · son DDL 2015-01-02

Başvurular — `_MERGE_GET_CHARID`, `_StaticAvatar`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o724197630"></a>
### `dbo._MERGE_INSERT_TEMPCHEST` · İzle
29 satır · SELECT×3 INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 724197630 · son DDL 2015-01-02

Başvurular — `_MERGE_GET_ITEMID`, `_TempChest`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o708197573"></a>
### `dbo._MERGE_INSERT_TIMEDJOB` · İzle
37 satır · SELECT×3 INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 708197573 · son DDL 2015-01-02

Başvurular — `_MERGE_GET_CHARID`, `_TimedJob`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o692197516"></a>
### `dbo._MERGE_INSERT_USER` · P3
54 satır · SELECT×6 INSERT×3 EXEC×1 · 3 bağımlılık kaydı · ID 692197516 · son DDL 2015-01-02

Başvurular — `_Chest`, `_MERGE_GET_CHARID`, `_User`

- **P3 DÖNGÜ** — L41 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o1362103893"></a>
### `dbo._MERGE_REGISTER_LINKED_SERVER` · İzle
47 satır · SELECT×4 INSERT×1 EXEC×3 · 0 bağımlılık kaydı · ID 1362103893 · son DDL 2012-06-28

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o752721734"></a>
### `dbo._MERGE_RENAME_CHARNAME` · P3
87 satır · SELECT×12 INSERT×1 UPDATE×5 · 8 bağımlılık kaydı · ID 752721734 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharCOS`, `_CharNameList`, `_Friend`, `_GuildMember`, `_InvCos`, `_Items`, `_Memo`

- **P3 DÖNGÜ** — L69 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L64 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1268199568"></a>
### `dbo._MERGE_RENAME_GUILDNAME` · P3
26 satır · SELECT×4 UPDATE×1 · 1 bağımlılık kaydı · ID 1268199568 · son DDL 2015-01-02

Başvurular — `_Guild`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1883153754"></a>
### `dbo._ModifyCharPos` · İzle
28 satır · SELECT×4 UPDATE×1 · 1 bağımlılık kaydı · ID 1883153754 · son DDL 2015-01-02

Başvurular — `_char`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1867153697"></a>
### `dbo._MoveRegionCoordSpace` · P3
27 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1867153697 · son DDL 2015-01-02

Başvurular — `_RefRegion`

- **P3 DÖNGÜ** — L16 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L9 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1872725724"></a>
### `dbo._NewPet_Evolution` · P3
140 satır · SELECT×9 INSERT×1 UPDATE×4 EXEC×1 · 6 bağımlılık kaydı · ID 1872725724 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharCOS`, `_EquipInvCOS`, `_Items`, `_RefObjCharGrow`, `_STRG_DEL_ITEM_NoTX`

- **P3 DÖNGÜ** — L116 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İŞLEM** — L78 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1856725667"></a>
### `dbo._NewPet_LevelMove` · P3
103 satır · SELECT×7 UPDATE×4 EXEC×1 · 4 bağımlılık kaydı · ID 1856725667 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharCOS`, `_Items`, `_STRG_DEL_ITEM_NoTX`

- **P3 İŞLEM** — L66 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o955150448"></a>
### `dbo._OPEN_MARKET_STATISTIC` · P2
11 satır · SELECT×1 · 2 bağımlılık kaydı · ID 955150448 · son DDL 2015-01-02

Başvurular — `SR_R_Shard1_LOG.dbo._LogEventItem`, `_RefObjCommon`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SR_R_Shard1_LOG.dbo._LogEventItem` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o1796201449"></a>
### `dbo._OpenMarket_Cancle` · P3
42 satır · SELECT×2 UPDATE×2 · 3 bağımlılık kaydı · ID 1796201449 · son DDL 2015-01-02

Başvurular — `_Inventory`, `_Items`, `_OpenMarket`

- **P3 İŞLEM** — L23 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1780201392"></a>
### `dbo._OpenMarket_Insert` · P3
59 satır · SELECT×3 INSERT×1 UPDATE×1 · 4 bağımlılık kaydı · ID 1780201392 · son DDL 2015-01-02

Başvurular — `_Char`, `_Inventory`, `_Items`, `_OpenMarket`

- **P3 İŞLEM** — L40 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1387868011"></a>
### `dbo._OpenMarket_Purchase` · P3
106 satır · SELECT×4 UPDATE×3 · 3 bağımlılık kaydı · ID 1387868011 · son DDL 2015-01-02

Başvurular — `_Char`, `_Inventory`, `_OpenMarket`

- **P3 OKUMA** — L80 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L58 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1748201278"></a>
### `dbo._OpenMarket_Receipt` · P3
36 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1748201278 · son DDL 2015-01-02

Başvurular — `_OpenMarket`

- **P3 İŞLEM** — L16 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2064726408"></a>
### `dbo._OpenMarket_Update` · P3
59 satır · SELECT×1 UPDATE×2 EXEC×1 · 2 bağımlılık kaydı · ID 2064726408 · son DDL 2015-01-02

Başvurular — `_OpenMarket`, `_STRG_DEL_ITEM_OPENMARKET`

- **P3 İŞLEM** — L27 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2119678599"></a>
### `dbo._Prison_UpdateTime` · İzle
55 satır · INSERT×1 UPDATE×1 DELETE×1 · 1 bağımlılık kaydı · ID 2119678599 · son DDL 2015-01-02

Başvurular — `_charimprisonment`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2103678542"></a>
### `dbo._Query_Statistics_AbnormalChar` · İzle
8 satır · SELECT×2 · 1 bağımlılık kaydı · ID 2103678542 · son DDL 2015-01-02

Başvurular — `__Statistics_AbnormalChar`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2087678485"></a>
### `dbo._Query_Statistics_Gacha` · İzle
7 satır · SELECT×2 · 1 bağımlılık kaydı · ID 2087678485 · son DDL 2015-01-02

Başvurular — `__Statistics_Gacha`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2071678428"></a>
### `dbo._Query_Statistics_Gacha_AllShard` · P2
52 satır · SELECT×12 INSERT×5 · 0 bağımlılık kaydı · ID 2071678428 · son DDL 2012-06-28

- **P2 SQL137** — L14 · `Must declare the scalar variable "@ChoosenIndex".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 YILDIZ** — L17 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o2055678371"></a>
### `dbo._Query_Statistics_ItemsAboveOpt8` · İzle
8 satır · SELECT×2 · 1 bağımlılık kaydı · ID 2055678371 · son DDL 2015-01-02

Başvurular — `__Statistics_ItemsAboveOpt8`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2039678314"></a>
### `dbo._Query_Statistics_ItemsCountInMall` · İzle
8 satır · SELECT×2 · 1 bağımlılık kaydı · ID 2039678314 · son DDL 2015-01-02

Başvurular — `__Statistics_ItemsCountInMall`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2023678257"></a>
### `dbo._Query_Statistics_ItemsGradeOptLevelRare` · İzle
8 satır · SELECT×2 · 1 bağımlılık kaydı · ID 2023678257 · son DDL 2015-01-02

Başvurular — `__Statistics_ItemsGradeOptLevelRare`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2007678200"></a>
### `dbo._Query_Statistics_ItemsGradeOptLvRareMagOpt` · P2
10 satır · SELECT×2 · 0 bağımlılık kaydı · ID 2007678200 · son DDL 2012-06-28

- **P2 SQL137** — L7 · `Must declare the scalar variable "@dinput".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.

<a id="o1991678143"></a>
### `dbo._Query_Statistics_ItemsOptLevel_Normal` · İzle
9 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1991678143 · son DDL 2015-01-02

Başvurular — `__Statistics_ItemsOptLevel`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1975678086"></a>
### `dbo._Query_Statistics_ItemsOptLevel_Rare` · İzle
9 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1975678086 · son DDL 2015-01-02

Başvurular — `__Statistics_ItemsOptLevel`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1959678029"></a>
### `dbo._Query_Statistics_PetCount` · İzle
8 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1959678029 · son DDL 2015-01-02

Başvurular — `__Statistics_PetCount`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1943677972"></a>
### `dbo._Query_Statistics_SystemExchageCoupon` · İzle
9 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1943677972 · son DDL 2015-01-02

Başvurular — `__Statistics_SystemExchageCoupon`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o923150334"></a>
### `dbo._QueryCharName` · P3
28 satır · SELECT×2 INSERT×1 · 2 bağımlılık kaydı · ID 923150334 · son DDL 2015-01-02

Başvurular — `_Char`, `_User`

- **P3 OKUMA** — L25 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L26 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o907150277"></a>
### `dbo._QueryOldTrijobInfo` · P3
32 satır · SELECT×3 · 1 bağımlılık kaydı · ID 907150277 · son DDL 2015-01-02

Başvurular — `_OldTrijob`

- **P3 OKUMA** — L16 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o891150220"></a>
### `dbo._QueryServerGoldStatistics` · P3
14 satır · SELECT×3 · 1 bağımlılık kaydı · ID 891150220 · son DDL 2015-01-02

Başvurular — `_ServerGoldStatistics`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o875150163"></a>
### `dbo._QueryServerGoldStatistics2` · İzle
26 satır · SELECT×2 · 1 bağımlılık kaydı · ID 875150163 · son DDL 2015-01-02

Başvurular — `_ServerGoldStatistics`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o859150106"></a>
### `dbo._QueryStatics_CharLastLogout` · P3
45 satır · SELECT×3 INSERT×1 · 1 bağımlılık kaydı · ID 859150106 · son DDL 2015-01-02

Başvurular — `_Char`

- **P3 DÖNGÜ** — L29 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._ReportCharLastLogout` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L34 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L43 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1250103494"></a>
### `dbo._QueryStatics_EventFestivalScore` · P3
22 satır · EXEC×1 · 0 bağımlılık kaydı · ID 1250103494 · son DDL 2012-06-28

- **P3 DİNAMİK** — L21 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.

<a id="o1915153868"></a>
### `dbo._QueryStatics_GetLevelRank` · P3
19 satır · SELECT×2 INSERT×1 · 1 bağımlılık kaydı · ID 1915153868 · son DDL 2015-01-02

Başvurular — `_Char`

- **P3 OKUMA** — L16 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L17 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o816721962"></a>
### `dbo._QueryStatics_GoldAmount` · P3
65 satır · SELECT×10 · 7 bağımlılık kaydı · ID 816721962 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Char`, `_Guild`, `_GuildWar`, `_OpenMarket`, `_SiegeFortress`, `_TrijobRewards`

- **P3 OKUMA** — L18 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2075154438"></a>
### `dbo._QueryStatics_GoldAmount_Level` · P3
27 satır · SELECT×2 INSERT×1 · 1 bağımlılık kaydı · ID 2075154438 · son DDL 2015-01-02

Başvurular — `_Char`

- **P3 DÖNGÜ** — L16 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L25 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o608721221"></a>
### `dbo._QueryStatics_Guild` · P3
14 satır · SELECT×2 INSERT×1 · 2 bağımlılık kaydı · ID 608721221 · son DDL 2015-01-02

Başvurular — `_Guild`, `_GuildMember`

- **P3 YILDIZ** — L12 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1003150619"></a>
### `dbo._QueryStatics_LevelDistribution` · P3
27 satır · SELECT×2 INSERT×1 · 1 bağımlılık kaydı · ID 1003150619 · son DDL 2015-01-02

Başvurular — `_Char`

- **P3 DÖNGÜ** — L16 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L25 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o987150562"></a>
### `dbo._QueryStatics_TradeConflictJobStatus` · İzle
30 satır · SELECT×3 · 1 bağımlılık kaydı · ID 987150562 · son DDL 2015-01-02

Başvurular — `_UserTradeConflictJob`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o971150505"></a>
### `dbo._QueryStatics_UserGoldRanking` · P3
9 satır · SELECT×2 UPDATE×1 · 3 bağımlılık kaydı · ID 971150505 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Char`, `_User`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1410104064"></a>
### `dbo._QueryStatistics_ResultChargeGold` · P2
11 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1410104064 · son DDL 2015-01-02

Başvurular — `SR_DEV_KISAENG_LOG.dbo._LogEventItem`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SR_DEV_KISAENG_LOG.dbo._LogEventItem` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o1394104007"></a>
### `dbo._QueryStatistics_ResultMutateEquipItem` · P2
12 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1394104007 · son DDL 2015-01-02

Başvurular — `SR_R_Shard1_LOG.DBO._LogEventItem`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SR_R_Shard1_LOG.DBO._LogEventItem` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o1047674780"></a>
### `dbo._QueryUserCharByCharName` · P3
26 satır · SELECT×5 INSERT×1 · 3 bağımlılık kaydı · ID 1047674780 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Char`, `_User`

- **P3 YILDIZ** — L24 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1031674723"></a>
### `dbo._QueryUserCharByNickName` · P3
42 satır · SELECT×5 · 4 bağımlılık kaydı · ID 1031674723 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Char`, `_CharNickNameList`, `_User`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1015674666"></a>
### `dbo._QueryUserCharByUserID` · P3
20 satır · SELECT×4 INSERT×1 · 3 bağımlılık kaydı · ID 1015674666 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Char`, `_User`

- **P3 YILDIZ** — L18 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o999674609"></a>
### `dbo._QueryUserTradeConflictJob` · İzle
42 satır · SELECT×6 · 7 bağımlılık kaydı · ID 999674609 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Char`, `_CharTradeConflictJob`, `_ConsignmentTrade_Invest`, `_ConsignmentTrade_Progress`, `_User`, `_UserTradeConflictJob`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o983674552"></a>
### `dbo._quest_manage` · İzle
14 satır · INSERT×1 DELETE×1 · 1 bağımlılık kaydı · ID 983674552 · son DDL 2015-01-02

Başvurular — `_CharQuest`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o885578193"></a>
### `dbo._RecoverDeletedChar` · İzle
310 satır · SELECT×1 · 0 bağımlılık kaydı · ID 885578193 · son DDL 2012-06-28

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o192719739"></a>
### `dbo._RefreshGuildMemberLevel` · P3
26 satır · SELECT×2 UPDATE×1 · 2 bağımlılık kaydı · ID 192719739 · son DDL 2015-01-02

Başvurular — `_GuildMember`, `_char`

- **P3 DÖNGÜ** — L13 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L6 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2089058478"></a>
### `dbo._REMOVE_ALL_CHAR_DATA` · İzle
5 satır · SELECT×1 · 0 bağımlılık kaydı · ID 2089058478 · son DDL 2012-06-28

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2048726351"></a>
### `dbo._RemoveAllInvalidData` · İzle
49 satır · SELECT×4 UPDATE×1 DELETE×1 EXEC×2 · 6 bağımlılık kaydı · ID 2048726351 · son DDL 2015-01-02

Başvurular — `_Char`, `_ClearAllStaleCharacters`, `_ClearInvalidCOS`, `_DeletedChar`, `_Guild`, `_GuildWar`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1911677858"></a>
### `dbo._RemoveClientConfig` · İzle
5 satır · DELETE×1 · 1 bağımlılık kaydı · ID 1911677858 · son DDL 2015-01-02

Başvurular — `_ClientConfig`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2059154381"></a>
### `dbo._RemoveQuestByCharName` · P3
20 satır · SELECT×5 INSERT×1 DELETE×1 · 3 bağımlılık kaydı · ID 2059154381 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharQuest`, `_RefQuest`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1520724470"></a>
### `dbo._RenameCharName` · İzle
30 satır · SELECT×4 EXEC×1 · 2 bağımlılık kaydı · ID 1520724470 · son DDL 2015-01-02

Başvurular — `_RenameCharNameByID`, `_char`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o768721791"></a>
### `dbo._RenameCharNameByID` · P2
141 satır · SELECT×11 INSERT×2 UPDATE×8 · 0 bağımlılık kaydı · ID 768721791 · son DDL 2012-06-28

- **P2 SQL137** — L6 · `Must declare the scalar variable "@charid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 DÖNGÜ** — L70 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L23 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L63 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1188199283"></a>
### `dbo._RenameGuildName` · P3
49 satır · SELECT×2 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 1188199283 · son DDL 2015-01-02

Başvurular — `_RenameLog_Guild`, `_guild`

- **P3 İŞLEM** — L22 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1931153925"></a>
### `dbo._Rent_Info_Manager` · P2
50 satır · SELECT×1 INSERT×1 UPDATE×1 · 0 bağımlılık kaydı · ID 1931153925 · son DDL 2012-06-28

- **P2 SQL137** — L25 · `Must declare the scalar variable "@itemid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 İŞLEM** — L15 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o427148567"></a>
### `dbo._ReportCharLastLogout` · P3
45 satır · SELECT×3 INSERT×1 · 1 bağımlılık kaydı · ID 427148567 · son DDL 2015-01-02

Başvurular — `_Char`

- **P3 DÖNGÜ** — L29 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._QueryStatics_CharLastLogout` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L34 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L43 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o411148510"></a>
### `dbo._ReportCharLevel` · P3
33 satır · SELECT×2 INSERT×1 · 1 bağımlılık kaydı · ID 411148510 · son DDL 2015-01-02

Başvurular — `_Char`

- **P3 DÖNGÜ** — L21 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L25 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L31 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1732201221"></a>
### `dbo._ReportDailyLog_All` · İzle
14 satır · SELECT×3 EXEC×3 · 3 bağımlılık kaydı · ID 1732201221 · son DDL 2015-01-02

Başvurular — `_ReportDailyLog_ConcurrentUser`, `_ReportDailyLog_Connection`, `_ReportDailyLog_Level`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2066106401"></a>
### `dbo._ReportDailyLog_ConcurrentUser` · P3
103 satır · SELECT×9 INSERT×2 UPDATE×1 DELETE×2 · 4 bağımlılık kaydı · ID 2066106401 · son DDL 2015-01-02

Başvurular — `_LogChar`, `_LogEventChar`, `_TempConcurrentUser`, `_TempConnectedChar`

- **P3 DÖNGÜ** — L53 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L16 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L66 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o395148453"></a>
### `dbo._ReportDailyLog_Connection` · P3
95 satır · SELECT×7 INSERT×1 UPDATE×3 DELETE×1 · 3 bağımlılık kaydı · ID 395148453 · son DDL 2015-01-02

Başvurular — `_CharNameList`, `_LogEventChar`, `_TempConnectionLog`

- **P3 DÖNGÜ** — L40 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L5 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L34 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o379148396"></a>
### `dbo._ReportDailyLog_Level` · P3
69 satır · SELECT×8 INSERT×2 UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 379148396 · son DDL 2015-01-02

Başvurular — `_Char`, `_TempLevelDistribution`

- **P3 DÖNGÜ** — L34 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L5 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L47 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2082106458"></a>
### `dbo._ReportDailyLog_TotalUser` · P3
51 satır · SELECT×4 INSERT×1 DELETE×1 · 2 bağımlılık kaydı · ID 2082106458 · son DDL 2015-01-02

Başvurular — `_LogEventChar`, `_TempConnectedChar`

- **P3 DÖNGÜ** — L34 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L36 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L15 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L28 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1927677915"></a>
### `dbo._ReportGoldAmount` · P3
13 satır · SELECT×4 · 2 bağımlılık kaydı · ID 1927677915 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Char`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1248723501"></a>
### `dbo._RequestNameChange` · İzle
53 satır · SELECT×2 EXEC×2 · 4 bağımlılık kaydı · ID 1248723501 · son DDL 2015-01-02

Başvurular — `_Guild`, `_PreoccupancyName`, `_RenameCharNameByID`, `_RenameGuildName`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o36195179"></a>
### `dbo._RequestNameOfPreccupancy` · P3
65 satır · SELECT×6 INSERT×1 UPDATE×2 · 4 bağımlılık kaydı · ID 36195179 · son DDL 2015-01-02

Başvurular — `_CharNameList`, `_CharNickNameList`, `_Guild`, `_PreoccupancyName`

- **P3 YILDIZ** — L27 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o20195122"></a>
### `dbo._ResetAllSkill` · P2
119 satır · SELECT×11 UPDATE×4 DELETE×1 EXEC×1 · 0 bağımlılık kaydı · ID 20195122 · son DDL 2012-06-28

- **P2 SQL137** — L16 · `Must declare the scalar variable "@RefobjID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L29 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L65 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L62 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1024722703"></a>
### `dbo._ResetAllSkillByCountry` · P3
21 satır · SELECT×2 EXEC×1 · 3 bağımlılık kaydı · ID 1024722703 · son DDL 2015-01-02

Başvurular — `_Char`, `_RefObjCommon`, `_ResetAllSkill`

- **P3 DÖNGÜ** — L14 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L7 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o647673355"></a>
### `dbo._ResetCharPos` · P3
44 satır · SELECT×3 UPDATE×2 · 3 bağımlılık kaydı · ID 647673355 · son DDL 2015-01-02

Başvurular — `_Char`, `_RefObjCommon`, `_RefTeleport`

- **P3 DÖNGÜ** — L23 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L17 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o900198257"></a>
### `dbo._ResetQuestByCharName` · P3
20 satır · SELECT×1 DELETE×1 EXEC×1 · 3 bağımlılık kaydı · ID 900198257 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharQuest`, `_InsertQuestinCharByName`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1968726066"></a>
### `dbo._ResetSiegeFortress` · P3
40 satır · SELECT×2 INSERT×1 UPDATE×1 EXEC×2 · 5 bağımlılık kaydı · ID 1968726066 · son DDL 2015-01-02

Başvurular — `_RefSiegeFortress`, `_ResetSiegeFortressStruct`, `_SiegeFortress`, `_SiegeFortressBattleRecord`, `dbo._SiegeFortress`

- **P3 DÖNGÜ** — L10 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SATIR** — L39 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.
- **P3 YILDIZ** — L12 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L5 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1344723843"></a>
### `dbo._ResetSiegeFortressStruct` · P3
70 satır · SELECT×6 INSERT×1 UPDATE×1 · 8 bağımlılık kaydı · ID 1344723843 · son DDL 2015-01-02

Başvurular — `_RefEventZone`, `_RefGame_World`, `_RefGame_World_Config`, `_RefObjChar`, `_RefObjCommon`, `_RefSiegeFortress`, `_SiegeFortressStruct`, `dbo._SiegeFortressStruct`

- **P3 DÖNGÜ** — L26 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L49 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L15 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o599673184"></a>
### `dbo._RestoreCharNameTable` · P3
42 satır · SELECT×2 EXEC×2 · 2 bağımlılık kaydı · ID 599673184 · son DDL 2015-01-02

Başvurular — `_Char`, `_User`

- **P3 DÖNGÜ** — L25 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 DİNAMİK** — L14 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 OKUMA** — L30 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L20 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2004202190"></a>
### `dbo._ReviveChar` · P3
75 satır · SELECT×2 UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 2004202190 · son DDL 2015-01-02

Başvurular — `_Char`, `_deletedchar`

- **P3 İŞLEM** — L49 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1328723786"></a>
### `dbo._Reward_3Job_Related_Item` · P3
213 satır · SELECT×20 UPDATE×3 EXEC×4 · 9 bağımlılık kaydı · ID 1328723786 · son DDL 2015-01-02

Başvurular — `_CharCOS`, `_ClearInvalidCOS`, `_DeleteCharCOS_NoTX`, `_InvCOS`, `_Inventory`, `_Items`, `_RefObjCommon`, `_STRG_FREE_ITEM_NoTX`, `_char`

- **P3 DÖNGÜ** — L31 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L26 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o916198314"></a>
### `dbo._RollbackItemUpgradeNReinforceRatio` · P3
19 satır · SELECT×4 INSERT×1 EXEC×1 · 3 bağımlılık kaydı · ID 916198314 · son DDL 2015-01-02

Başvurular — `_LoadItemUpgradeNReinforceRatio`, `_OffsetItemUpgradeNReinforceRatio`, `_OffsetItemUpgradeNReinforceRatio_Backup`

- **P3 SATIR** — L9 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.
- **P3 YILDIZ** — L3 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o960722475"></a>
### `dbo._RptGuildMemberLv` · P3
85 satır · SELECT×3 INSERT×1 EXEC×1 · 3 bağımlılık kaydı · ID 960722475 · son DDL 2015-01-02

Başvurular — `_Char`, `_Guild`, `_GuildMember`

- **P3 DÖNGÜ** — L48 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 DİNAMİK** — L83 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 İMLEÇ** — L34 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o884198200"></a>
### `dbo._SEEK_N_DESTROY_ITEM` · P3
196 satır · SELECT×34 INSERT×2 UPDATE×8 DELETE×2 · 11 bağımlılık kaydı · ID 884198200 · son DDL 2015-01-02

Başvurular — `_Chest`, `_DeleteEventItemList`, `_EquipInvCos`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_InventoryForAvatar`, `_ItemPool`, `_Items`, `_Log_SEEK_N_DESTROY_ITEM_FAST`, `_OpenMarket`

- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SATIR** — L177 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L6 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L35 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1504724413"></a>
### `dbo._SEEK_N_DESTROY_ITEM_N_REWARD` · P2
650 satır · SELECT×89 INSERT×8 UPDATE×21 DELETE×4 EXEC×5 · 22 bağımlılık kaydı · ID 1504724413 · son DDL 2015-01-02

Başvurular — `DBO._LOG_DEL_ITEM_N_REWARD_ITEM`, `_ADD_ITEM_STORAGE`, `_AccountJID`, `_Char`, `_CharCos`, `_Chest`, `_DelItem_N_RewardItemList`, `_DelItem_N_RewardList`, `_Guild`, `_GuildChest`, `_InvCos`, `_Inventory`, `_InventoryForAvatar`, `_ItemPool`, `_Items`, `_LOG_DEL_ITEM_N_REWARD_AMOUNT`, `_LOG_DEL_ITEM_N_REWARD_ITEM`, `_OpenMarket`, `_RefObjCommon`, `_RefObjItem`, `_SiegeFortress`, `_SiegeFortressItemForge`

- **P2 SQL1018** — L25 · `Incorrect syntax near 'INDEX'. If this is intended as a part of a table hint, A WITH keyword and parenthesis are now required. See SQL Server Books Online for proper syntax.` INDEX ipucunu geçerli WITH (...) biçiminde doğrula.
- **P3 DÖNGÜ** — L421 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L25 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L6 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L407 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L44 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1947153982"></a>
### `dbo._SelectRandomEquip` · P3
74 satır · SELECT×4 · 2 bağımlılık kaydı · ID 1947153982 · son DDL 2015-01-02

Başvurular — `_RefObjCommon`, `_RefObjItem`

- **P3 DÖNGÜ** — L23 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L14 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2043154324"></a>
### `dbo._SetExpOffsetRatio` · İzle
8 satır · SELECT×2 UPDATE×1 · 2 bağımlılık kaydı · ID 2043154324 · son DDL 2015-01-02

Başvurular — `_Char`, `_RefLevel`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1648724926"></a>
### `dbo._SiegeFortressCollectForgedItem` · P3
200 satır · SELECT×2 UPDATE×1 DELETE×1 EXEC×6 · 7 bağımlılık kaydı · ID 1648724926 · son DDL 2015-01-02

Başvurular — `_Find_First_Empty_Slotindex_Inventory`, `_RefObjCommon`, `_STRG_ADD_ALCHEMYSTONE_NoTX`, `_STRG_ADD_EQUIP_NORMAL_NoTX`, `_STRG_ADD_EXPENDABLE_NoTX`, `_STRG_ADD_ITEM_MAGIC_NoTX`, `_SiegeFortressItemForge`

- **P3 OKUMA** — L69 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L80 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1972202076"></a>
### `dbo._SiegeFortressEngageBlessBuff` · P3
60 satır · SELECT×3 UPDATE×2 · 3 bağımlılık kaydı · ID 1972202076 · son DDL 2015-01-02

Başvurular — `_Char`, `_Guild`, `_RefSiegeBlessBuff`

- **P3 İŞLEM** — L43 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1956202019"></a>
### `dbo._SiegeFortressEntryDungeon` · P3
59 satır · SELECT×3 UPDATE×2 · 3 bağımlılık kaydı · ID 1956202019 · son DDL 2015-01-02

Başvurular — `_Char`, `_Guild`, `_RefSiegeDungeon`

- **P3 İŞLEM** — L42 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o13243102"></a>
### `dbo._SiegeFortressFinished` · P3
137 satır · SELECT×3 UPDATE×2 DELETE×7 EXEC×3 · 11 bağımlılık kaydı · ID 13243102 · son DDL 2015-01-02

Başvurular — `_Guild_ResetSiegeAuthority`, `_RefObjCommon`, `_SiegeFortress`, `_SiegeFortressBattleRecord`, `_SiegeFortressItemForge`, `_SiegeFortressObject`, `_SiegeFortressRequest`, `_SiegeFortressResetStructUpgradeLevel_NoTx`, `_SiegeFortressResetStruct_NoTx`, `_SiegeFortressStoneState`, `_SiegeFortressStruct`

- **P3 OKUMA** — L40 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L19 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o448720651"></a>
### `dbo._SiegeFortressHireNPC` · P3
66 satır · SELECT×2 UPDATE×3 · 3 bağımlılık kaydı · ID 448720651 · son DDL 2015-01-02

Başvurular — `_Char`, `_Guild`, `_SiegeFortress`

- **P3 İŞLEM** — L42 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1280723615"></a>
### `dbo._SiegeFortressRequestSiege` · P3
51 satır · SELECT×2 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 1280723615 · son DDL 2015-01-02

Başvurular — `_Char`, `_SiegeFortressRequest`

- **P3 YILDIZ** — L28 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L33 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1264723558"></a>
### `dbo._SiegeFortressResetStruct_NoTx` · P3
32 satır · SELECT×6 UPDATE×1 · 3 bağımlılık kaydı · ID 1264723558 · son DDL 2015-01-02

Başvurular — `_RefObjChar`, `_RefObjCommon`, `_SiegeFortressStruct`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2016726237"></a>
### `dbo._SiegeFortressResetStructUpgradeLevel_NoTx` · P3
33 satır · EXEC×1 · 1 bağımlılık kaydı · ID 2016726237 · son DDL 2015-01-02

Başvurular — `_SiegeFortressResetStruct_NoTx`

- **P3 DÖNGÜ** — L21 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o1296723672"></a>
### `dbo._SiegeFortressResetTempStruct_NoTx` · P3
64 satır · SELECT×10 UPDATE×1 · 4 bağımlılık kaydı · ID 1296723672 · son DDL 2015-01-02

Başvurular — `_RefObjChar`, `_RefObjCommon`, `_RefSiegeStructUpgrade`, `_SiegeFortressStruct`

- **P3 DÖNGÜ** — L25 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L47 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L18 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2000726180"></a>
### `dbo._SiegeFortressResetTempStructAll_NoTx` · P3
34 satır · EXEC×1 · 1 bağımlılık kaydı · ID 2000726180 · son DDL 2015-01-02

Başvurular — `_SiegeFortressResetTempStruct_NoTx`

- **P3 DÖNGÜ** — L22 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o1216723387"></a>
### `dbo._SiegeFortressStatusUpdateForWeb` · P3
100 satır · SELECT×20 · 5 bağımlılık kaydı · ID 1216723387 · son DDL 2015-01-02

Başvurular — `_AlliedClans`, `_Guild`, `_GuildMember`, `_RefSiegeFortress`, `_SiegeFortress`

- **P3 DÖNGÜ** — L27 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L23 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L22 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1696725097"></a>
### `dbo._SiegeFortressStructInsert` · P3
34 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1696725097 · son DDL 2015-01-02

Başvurular — `_SiegeFortressStruct`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L23 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o352720309"></a>
### `dbo._SiegeFortressTaxCollect` · P3
40 satır · SELECT×1 UPDATE×2 · 2 bağımlılık kaydı · ID 352720309 · son DDL 2015-01-02

Başvurular — `_Char`, `_SiegeFortress`

- **P3 İŞLEM** — L22 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2144726693"></a>
### `dbo._SiegeFortressTempFinished` · P3
74 satır · SELECT×2 UPDATE×1 DELETE×3 EXEC×2 · 7 bağımlılık kaydı · ID 2144726693 · son DDL 2015-01-02

Başvurular — `_RefObjCommon`, `_SiegeFortress`, `_SiegeFortressObject`, `_SiegeFortressResetStruct_NoTx`, `_SiegeFortressResetTempStructAll_NoTx`, `_SiegeFortressStoneState`, `_SiegeFortressStruct`

- **P3 OKUMA** — L25 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L19 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1988202133"></a>
### `dbo._skill_manage` · İzle
32 satır · INSERT×2 UPDATE×2 DELETE×2 · 2 bağımlılık kaydı · ID 1988202133 · son DDL 2015-01-02

Başvurular — `_CharSkill`, `_CharSkillMastery`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o336720252"></a>
### `dbo._SMC_ADD_ITEM` · P2
269 satır · SELECT×30 UPDATE×6 EXEC×1 · 0 bağımlılık kaydı · ID 336720252 · son DDL 2012-06-28

- **P2 SQL137** — L251 · `Must declare the scalar variable "@OwnerID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L183 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o320720195"></a>
### `dbo._SMC_DEL_ITEM` · P2
147 satır · SELECT×23 UPDATE×4 DELETE×1 EXEC×1 · 0 bağımlılık kaydı · ID 320720195 · son DDL 2012-06-28

- **P2 SQL137** — L98 · `Must declare the scalar variable "@OwnerID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L119 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L88 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o304720138"></a>
### `dbo._SMC_DEL_TRAINING_CAMP` · P3
22 satır · SELECT×3 EXEC×1 · 2 bağımlılık kaydı · ID 304720138 · son DDL 2015-01-02

Başvurular — `_TRAINING_CAMP_DELCAMP`, `_TrainingCampMember`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o800721905"></a>
### `dbo._SMC_DEL_TRAINING_CAMP_MEMBER` · P3
23 satır · SELECT×3 EXEC×1 · 2 bağımlılık kaydı · ID 800721905 · son DDL 2015-01-02

Başvurular — `_Char`, `_TRAINING_CAMP_DELMEMBER`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o784721848"></a>
### `dbo._SMC_EDIT_GUILDNICK` · P3
27 satır · SELECT×6 UPDATE×1 · 3 bağımlılık kaydı · ID 784721848 · son DDL 2015-01-02

Başvurular — `_Char`, `_Guild`, `_GuildMember`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1172199226"></a>
### `dbo._SMC_EDIT_ITEM` · P2
144 satır · SELECT×20 UPDATE×2 · 0 bağımlılık kaydı · ID 1172199226 · son DDL 2012-06-28

- **P2 SQL137** — L80 · `Must declare the scalar variable "@itemID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L92 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1995154153"></a>
### `dbo._SMC_EDIT_NEWPET` · P3
31 satır · SELECT×4 UPDATE×1 · 1 bağımlılık kaydı · ID 1995154153 · son DDL 2015-01-02

Başvurular — `_CharCOS`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1979154096"></a>
### `dbo._SMC_EDIT_TRADE_CONFLICT_JOB` · P3
28 satır · SELECT×4 UPDATE×1 · 2 bağımlılık kaydı · ID 1979154096 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharTradeConflictJob`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1963154039"></a>
### `dbo._SMC_EDIT_TRAINING_CAMP` · İzle
21 satır · SELECT×2 UPDATE×1 · 1 bağımlılık kaydı · ID 1963154039 · son DDL 2015-01-02

Başvurular — `_TrainingCamp`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1156199169"></a>
### `dbo._SMC_EDIT_TRAINING_CAMP_MEMBER` · P3
28 satır · SELECT×4 UPDATE×1 · 2 bağımlılık kaydı · ID 1156199169 · son DDL 2015-01-02

Başvurular — `_Char`, `_TrainingCampMember`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1140199112"></a>
### `dbo._SMC_EDIT_TRIJOB` · P3
26 satır · SELECT×4 UPDATE×1 · 2 bağımlılık kaydı · ID 1140199112 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharTrijob`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2027154267"></a>
### `dbo._SMC_EDIT_TRIJOBNICK` · İzle
13 satır · SELECT×2 UPDATE×1 · 1 bağımlılık kaydı · ID 2027154267 · son DDL 2015-01-02

Başvurular — `_Char`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2011154210"></a>
### `dbo._SMC_EDIT_USERGOLD` · İzle
23 satır · SELECT×4 UPDATE×1 · 1 bağımlılık kaydı · ID 2011154210 · son DDL 2015-01-02

Başvurular — `_AccountJID`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o562101043"></a>
### `dbo._SMC_GOLD_INCREMENT_BY_TRADE` · P2
7 satır · EXEC×1 · 1 bağımlılık kaydı · ID 562101043 · son DDL 2015-01-02

Başvurular — `SR_R_Shard1_LOG.dbo._Statistics_Gold_Increment_By_Trade`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SR_R_Shard1_LOG.dbo._Statistics_Gold_Increment_By_Trade` için ortam eşlemesini doğrula.

<a id="o1300199682"></a>
### `dbo._SMC_UPDATE_COLLECTION_BOOK` · İzle
52 satır · SELECT×6 DELETE×3 EXEC×1 · 3 bağımlılık kaydı · ID 1300199682 · son DDL 2015-01-02

Başvurular — `_AddCollectionBook_Item`, `_Char`, `_CharCollectionBook`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1803153469"></a>
### `dbo._Statistics_ItemsGradeOptLvRareMagOpt` · İzle
80 satır · SELECT×21 INSERT×1 · 2 bağımlılık kaydı · ID 1803153469 · son DDL 2015-01-02

Başvurular — `_RefMagicOpt`, `dbo.__Statistics_ItemsGradeOptLvRareMagOpt`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1787153412"></a>
### `dbo._StatisticsForGacha` · P2
130 satır · SELECT×7 INSERT×6 EXEC×7 · 6 bağımlılık kaydı · ID 1787153412 · son DDL 2015-01-02

Başvurular — `SRO_CH_R_SHARD_LOG.dbo._LogEventItem`, `SR_R_Shard1_LOG.dbo._LogEventItem`, `_FindString`, `__Statistics_Gacha`, `_refobjcommon`, `dbo._TempStatisticsForGacha`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SRO_CH_R_SHARD_LOG.dbo._LogEventItem`, `SR_R_Shard1_LOG.dbo._LogEventItem` için ortam eşlemesini doğrula.
- **P3 DÖNGÜ** — L45 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L15 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L39 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1536724527"></a>
### `dbo._STRG_ADD_ALCHEMYSTONE` · P3
39 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1536724527 · son DDL 2015-01-02

Başvurular — `_STRG_ADD_ALCHEMYSTONE_NoTX`

- **P3 İŞLEM** — L25 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o864722133"></a>
### `dbo._STRG_ADD_ALCHEMYSTONE_NoTX` · P3
116 satır · SELECT×2 UPDATE×3 EXEC×2 · 5 bağımlılık kaydı · ID 864722133 · son DDL 2015-01-02

Başvurular — `_InvCOS`, `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

- **P3 OKUMA** — L44 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1392724014"></a>
### `dbo._STRG_ADD_EQUIP_NORMAL` · P3
37 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1392724014 · son DDL 2015-01-02

Başvurular — `_STRG_ADD_EQUIP_NORMAL_NoTX`

- **P3 İŞLEM** — L24 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o896722247"></a>
### `dbo._STRG_ADD_EQUIP_NORMAL_NoTX` · P3
132 satır · SELECT×2 UPDATE×3 EXEC×2 · 5 bağımlılık kaydı · ID 896722247 · son DDL 2015-01-02

Başvurular — `_InvCos`, `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

- **P3 OKUMA** — L49 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1376723957"></a>
### `dbo._STRG_ADD_EXPENDABLE` · P3
34 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1376723957 · son DDL 2015-01-02

Başvurular — `_STRG_ADD_EXPENDABLE_NoTX`

- **P3 İŞLEM** — L21 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o912722304"></a>
### `dbo._STRG_ADD_EXPENDABLE_NoTX` · P3
126 satır · SELECT×2 UPDATE×3 EXEC×2 · 5 bağımlılık kaydı · ID 912722304 · son DDL 2015-01-02

Başvurular — `_InvCOS`, `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

- **P3 OKUMA** — L48 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1360723900"></a>
### `dbo._STRG_ADD_ITEM_MAGIC` · P3
46 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1360723900 · son DDL 2015-01-02

Başvurular — `_STRG_ADD_ITEM_MAGIC_NoTX`

- **P3 İŞLEM** — L34 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o944722418"></a>
### `dbo._STRG_ADD_ITEM_MAGIC_NoTX` · P3
138 satır · SELECT×2 UPDATE×5 EXEC×2 · 5 bağımlılık kaydı · ID 944722418 · son DDL 2015-01-02

Başvurular — `_InvCOS`, `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

- **P3 OKUMA** — L52 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o763201819"></a>
### `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA` · P2
439 satır · SELECT×26 INSERT×6 UPDATE×4 DELETE×1 EXEC×7 · 12 bağımlılık kaydı · ID 763201819 · son DDL 2015-01-02

Başvurular — `SRO_R_Accountdb.dbo._UpdateWebItemGiveListFromShard`, `_BuyCashItemList_By_Web`, `_Char`, `_Find_First_Empty_Slotindex_Inventory`, `_Inventory`, `_ItemPool`, `_RefObjCommon`, `_RefObjItem`, `_Rent_Info_Manager`, `_STRG_ADD_ALCHEMYSTONE_NoTX`, `_STRG_ADD_EQUIP_NORMAL_NoTX`, `_STRG_ADD_EXPENDABLE_NoTX`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SRO_R_Accountdb.dbo._UpdateWebItemGiveListFromShard` için ortam eşlemesini doğrula.
- **P3 DÖNGÜ** — L140 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L174 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L68 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L133 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L108 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o77243330"></a>
### `dbo._STRG_ADD_PACKAGEITEM` · İzle
27 satır · EXEC×1 · 1 bağımlılık kaydı · ID 77243330 · son DDL 2015-01-02

Başvurular — `_STRG_ADD_PACKAGEITEM_CORE`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o61243273"></a>
### `dbo._STRG_ADD_PACKAGEITEM_CORE` · P3
609 satır · SELECT×23 INSERT×2 UPDATE×5 DELETE×2 EXEC×12 · 23 bağımlılık kaydı · ID 61243273 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharCos`, `_Find_First_Empty_Slotindex_Inventory`, `_Find_First_Empty_Slotindex_Inventory_Cos`, `_GetNeededSlotCountByBuyPackageItem`, `_GetScrapItemCount`, `_InvCos`, `_Inventory`, `_ItemPool`, `_Items`, `_RefObjChar`, `_RefObjCommon`, `_RefPackageItem`, `_RefPricePolicyOfItem`, `_RefScrapOfPackageItem`, `_ResultOfPackageItemToMappingWithServerSide`, `_STRG_ADD_ALCHEMYSTONE_NoTX`, `_STRG_ADD_EQUIP_NORMAL_NoTX`, `_STRG_ADD_EXPENDABLE_NoTX`, `_STRG_ADD_ITEM_MAGIC_NoTX`, `_STRG_ADD_SPECIALTY_NoTX`, `_STRG_DEL_ITEM`, `_UPDATE_COST`

- **P3 DÖNGÜ** — L145 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L65 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L118 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L116 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o93243387"></a>
### `dbo._STRG_ADD_PACKAGEITEM_WITH_STOCKQUANTITY` · P3
100 satır · SELECT×3 UPDATE×1 EXEC×3 · 6 bağımlılık kaydı · ID 93243387 · son DDL 2015-01-02

Başvurular — `_GetNeededSlotCountByBuyPackageItem`, `_GetScrapItemCount`, `_RefPackageItem`, `_RefShopGroup`, `_STRG_ADD_PACKAGEITEM_CORE`, `_ShopItemStockQuantity`

- **P3 İŞLEM** — L52 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1728725211"></a>
### `dbo._STRG_ADD_SPECIALTY` · P3
37 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1728725211 · son DDL 2015-01-02

Başvurular — `_STRG_ADD_SPECIALTY_NoTX`

- **P3 İŞLEM** — L24 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o288720081"></a>
### `dbo._STRG_ADD_SPECIALTY_NoTX` · P3
113 satır · SELECT×2 UPDATE×3 EXEC×1 · 4 bağımlılık kaydı · ID 288720081 · son DDL 2015-01-02

Başvurular — `_InvCOS`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`, `_TradeBagInventory`

- **P3 OKUMA** — L41 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2020202247"></a>
### `dbo._STRG_ALLOC_ITEM_NoTX` · P3
63 satır · SELECT×3 INSERT×2 UPDATE×2 DELETE×2 EXEC×1 · 5 bağımlılık kaydı · ID 2020202247 · son DDL 2015-01-02

Başvurular — `_BindingOptionWithItem`, `_GetLatestItemSerial`, `_ItemPool`, `_Items`, `_RentItemInfo`

- **P3 KİMLİK** — L20 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L37 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o45243216"></a>
### `dbo._STRG_BUY_CASHITEM_EQUIP_NORMAL` · P2
68 satır · SELECT×1 EXEC×3 · 4 bağımlılık kaydı · ID 45243216 · son DDL 2015-01-02

Başvurular — `SRO_R_ACCOUNTDB.DBO._ConsumeSilkByGameServer`, `SRO_R_ACCOUNTDB.DBO.sk_silk`, `_STRG_ADD_EQUIP_NORMAL_NoTX`, `_STRG_DEL_ITEM`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SRO_R_ACCOUNTDB.DBO._ConsumeSilkByGameServer`, `SRO_R_ACCOUNTDB.DBO.sk_silk` için ortam eşlemesini doğrula.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L45 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o29243159"></a>
### `dbo._STRG_BUY_CASHITEM_EXP` · P2
67 satır · SELECT×1 EXEC×3 · 4 bağımlılık kaydı · ID 29243159 · son DDL 2015-01-02

Başvurular — `SRO_R_ACCOUNTDB.DBO._ConsumeSilkByGameServer`, `SRO_R_ACCOUNTDB.DBO.sk_silk`, `_STRG_ADD_EXPENDABLE_NoTX`, `_STRG_DEL_ITEM`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SRO_R_ACCOUNTDB.DBO._ConsumeSilkByGameServer`, `SRO_R_ACCOUNTDB.DBO.sk_silk` için ortam eşlemesini doğrula.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L44 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1707153127"></a>
### `dbo._STRG_CHECKITEM_CANBE_EQUIPED` · P3
137 satır · SELECT×2 · 2 bağımlılık kaydı · ID 1707153127 · son DDL 2015-01-02

Başvurular — `_Items`, `_RefObjCommon`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1952726009"></a>
### `dbo._STRG_DEL_COS_SKILL_ITEM` · P3
78 satır · SELECT×1 UPDATE×2 EXEC×2 · 4 bağımlılık kaydı · ID 1952726009 · son DDL 2015-01-02

Başvurular — `_Inventory`, `_Items`, `_STRG_DEL_ITEM_NoTX`, `_char`

- **P3 İŞLEM** — L20 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1936725952"></a>
### `dbo._STRG_DEL_ITEM` · P3
77 satır · SELECT×1 UPDATE×1 EXEC×2 · 4 bağımlılık kaydı · ID 1936725952 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharCOS`, `_STRG_DEL_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

- **P3 İŞLEM** — L45 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1760725325"></a>
### `dbo._STRG_DEL_ITEM_NoTX` · P2
142 satır · SELECT×12 UPDATE×7 DELETE×3 EXEC×2 · 0 bağımlılık kaydı · ID 1760725325 · son DDL 2012-06-28

- **P2 SQL137** — L13 · `Must declare the scalar variable "@itemToDel".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L88 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1808725496"></a>
### `dbo._STRG_DEL_ITEM_OPENMARKET` · İzle
26 satır · SELECT×1 EXEC×1 · 2 bağımlılık kaydı · ID 1808725496 · son DDL 2015-01-02

Başvurular — `_OpenMarket`, `_STRG_DEL_ITEM_OPENMARKET_NoTX`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1744725268"></a>
### `dbo._STRG_DEL_ITEM_OPENMARKET_NoTX` · P3
92 satır · SELECT×5 UPDATE×2 DELETE×2 EXEC×2 · 8 bağımlılık kaydı · ID 1744725268 · son DDL 2015-01-02

Başvurular — `_BindingOptionWithItem`, `_DeleteCharCOS_NoTX`, `_InventoryForLinkedStorage`, `_ItemPool`, `_Items`, `_OpenMarket`, `_RefObjCommon`, `_STRG_FREE_ITEM_NoTX`

- **P3 OKUMA** — L73 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o1824725553"></a>
### `dbo._STRG_EQUIP_ITEM_UPGRADE` · P3
271 satır · SELECT×23 INSERT×15 UPDATE×2 DELETE×1 EXEC×1 · 8 bağımlılık kaydı · ID 1824725553 · son DDL 2015-01-02

Başvurular — `_BindingOptionWithItem`, `_Char`, `_Inventory`, `_ItemPool`, `_Items`, `_RefObjCommon`, `_RefObjItem`, `_STRG_DEL_ITEM_NoTX`

- **P3 DÖNGÜ** — L147 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L66 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L66 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L173 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1908201848"></a>
### `dbo._STRG_FREE_ITEM_NoTX` · P3
14 satır · SELECT×1 UPDATE×2 · 2 bağımlılık kaydı · ID 1908201848 · son DDL 2015-01-02

Başvurular — `_ItemPool`, `_Items`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o592721164"></a>
### `dbo._STRG_MERGE_ITEM` · P3
164 satır · SELECT×11 UPDATE×7 DELETE×1 EXEC×1 · 8 bağımlılık kaydı · ID 592721164 · son DDL 2015-01-02

Başvurular — `_Chest`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_Items`, `_RentItemInfo`, `_STRG_FREE_ITEM_NoTX`, `_TradeBagInventory`

- **P3 OKUMA** — L136 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L88 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2002106173"></a>
### `dbo._STRG_MINIMAL_CHECK_VALIDITY` · İzle
79 satır · DML işareti yok · 0 bağımlılık kaydı · ID 2002106173 · son DDL 2012-06-28

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o576721107"></a>
### `dbo._STRG_MOVE_ITEM` · P3
348 satır · SELECT×19 UPDATE×19 EXEC×2 · 10 bağımlılık kaydı · ID 576721107 · son DDL 2015-01-02

Başvurular — `_Chest`, `_GuildChest`, `_ITEMS`, `_InvCOS`, `_Inventory`, `_InventoryForAvatar`, `_STRG_CHECKITEM_CANBE_EQUIPED`, `_STRG_FREE_ITEM_NoTX`, `_TradeBagInventory`, `_TradeEquipInventory`

- **P3 İŞLEM** — L174 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o560721050"></a>
### `dbo._STRG_MOVEITEM_NEW` · P3
304 satır · SELECT×15 UPDATE×16 EXEC×2 · 10 bağımlılık kaydı · ID 560721050 · son DDL 2015-01-02

Başvurular — `_Chest`, `_EquipInvCos`, `_GuildChest`, `_ITEMS`, `_InvCOS`, `_Inventory`, `_InventoryForAvatar`, `_STRG_CHECKITEM_CANBE_EQUIPED`, `_STRG_FREE_ITEM_NoTX`, `_TradeBagInventory`

- **P3 İŞLEM** — L170 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1844201620"></a>
### `dbo._STRG_MOVEITEM_P2P` · P3
63 satır · SELECT×5 UPDATE×3 · 3 bağımlılık kaydı · ID 1844201620 · son DDL 2015-01-02

Başvurular — `_Char`, `_Inventory`, `_Items`

- **P3 İŞLEM** — L38 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1828201563"></a>
### `dbo._STRG_MOVEITEM_PC_PET` · P3
77 satır · SELECT×6 UPDATE×3 · 5 bağımlılık kaydı · ID 1828201563 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharCOS`, `_InvCOS`, `_Inventory`, `_Items`

- **P3 İŞLEM** — L43 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1812201506"></a>
### `dbo._STRG_MOVEITEM_PET_PC` · P3
77 satır · SELECT×6 UPDATE×3 · 5 bağımlılık kaydı · ID 1812201506 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharCOS`, `_InvCOS`, `_Inventory`, `_Items`

- **P3 İŞLEM** — L43 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1600724755"></a>
### `dbo._STRG_RESTORE_SOLDITEM_ALCHEMYSTONE` · P3
46 satır · UPDATE×1 EXEC×1 · 2 bağımlılık kaydı · ID 1600724755 · son DDL 2015-01-02

Başvurular — `_Char`, `_STRG_ADD_ALCHEMYSTONE_NoTX`

- **P3 İŞLEM** — L17 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1472724299"></a>
### `dbo._STRG_RESTORE_SOLDITEM_EQUIP_NORMAL` · P3
58 satır · UPDATE×2 EXEC×1 · 3 bağımlılık kaydı · ID 1472724299 · son DDL 2015-01-02

Başvurular — `_BindingOptionWithItem`, `_Char`, `_STRG_ADD_EQUIP_NORMAL_NoTX`

- **P3 İŞLEM** — L19 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1456724242"></a>
### `dbo._STRG_RESTORE_SOLDITEM_EXPENDABLE` · P3
41 satır · UPDATE×1 EXEC×1 · 2 bağımlılık kaydı · ID 1456724242 · son DDL 2015-01-02

Başvurular — `_Char`, `_STRG_ADD_EXPENDABLE_NoTX`

- **P3 İŞLEM** — L15 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1440724185"></a>
### `dbo._STRG_RESTORE_SOLDITEM_ITEM_MAGIC` · P3
60 satır · UPDATE×1 EXEC×1 · 2 bağımlılık kaydı · ID 1440724185 · son DDL 2015-01-02

Başvurular — `_Char`, `_STRG_ADD_ITEM_MAGIC_NoTX`

- **P3 İŞLEM** — L31 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o832722019"></a>
### `dbo._STRG_SPLIT_ITEM` · P3
116 satır · SELECT×3 UPDATE×3 EXEC×1 · 3 bağımlılık kaydı · ID 832722019 · son DDL 2015-01-02

Başvurular — `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`

- **P3 OKUMA** — L53 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L75 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1092198941"></a>
### `dbo._STRG_SWAP_ITEM` · P3
240 satır · SELECT×14 UPDATE×14 EXEC×2 · 8 bağımlılık kaydı · ID 1092198941 · son DDL 2015-01-02

Başvurular — `_Chest`, `_GuildChest`, `_ITEMS`, `_InvCOS`, `_Inventory`, `_STRG_CHECKITEM_CANBE_EQUIPED`, `_TradeBagInventory`, `_TradeEquipInventory`

- **P3 İŞLEM** — L111 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1076198884"></a>
### `dbo._STRG_WITHDRAW_OLDCHEST_ITEM` · P3
59 satır · SELECT×2 UPDATE×2 · 2 bağımlılık kaydı · ID 1076198884 · son DDL 2015-01-02

Başvurular — `_CHEST`, `_TEMPCHEST`

- **P3 İŞLEM** — L33 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o272720024"></a>
### `dbo._TRAINING_CAMP_ADDMEMBER` · P3
48 satır · SELECT×3 DELETE×1 EXEC×1 · 4 bağımlılık kaydı · ID 272720024 · son DDL 2015-01-02

Başvurular — `_TrainingCamp`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`, `_TrainingCamp_FnAddMember`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L20 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o736721677"></a>
### `dbo._TRAINING_CAMP_CREATE` · P3
55 satır · SELECT×2 INSERT×1 DELETE×1 EXEC×1 · 4 bağımlılık kaydı · ID 736721677 · son DDL 2015-01-02

Başvurular — `_TrainingCamp`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`, `_TrainingCamp_FnAddMember`

- **P3 KİMLİK** — L34 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L15 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1380199967"></a>
### `dbo._TRAINING_CAMP_DELCAMP` · P3
57 satır · SELECT×3 INSERT×1 DELETE×3 · 4 bağımlılık kaydı · ID 1380199967 · son DDL 2015-01-02

Başvurular — `_TrainingCamp`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L19 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1364199910"></a>
### `dbo._TRAINING_CAMP_DELMEMBER` · P3
80 satır · SELECT×3 INSERT×1 DELETE×2 · 4 bağımlılık kaydı · ID 1364199910 · son DDL 2015-01-02

Başvurular — `_TrainingCamp`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L20 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1348199853"></a>
### `dbo._TRAINING_CAMP_MEMBER_GRADUATE` · P3
124 satır · SELECT×4 INSERT×1 UPDATE×4 DELETE×2 · 4 bağımlılık kaydı · ID 1348199853 · son DDL 2015-01-02

Başvurular — `_TrainingCamp`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L20 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1332199796"></a>
### `dbo._TRAINING_CAMP_REFRESHMEMBERSTATUS` · İzle
27 satır · UPDATE×2 · 1 bağımlılık kaydı · ID 1332199796 · son DDL 2015-01-02

Başvurular — `_TrainingCampMember`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1691153070"></a>
### `dbo._TRAINING_CAMP_STARTUP_HONOR_UPDATE_NEEDED` · İzle
20 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1691153070 · son DDL 2015-01-02

Başvurular — `_TrainingCampHonorRankUpdateDate`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1675153013"></a>
### `dbo._TRAINING_CAMP_UPDATEHONORRANK` · P3
108 satır · SELECT×2 INSERT×1 UPDATE×5 · 3 bağımlılık kaydı · ID 1675153013 · son DDL 2015-01-02

Başvurular — `_TrainingCamp`, `_TrainingCampHonorRank`, `_TrainingCampHonorRankUpdateDate`

- **P3 DÖNGÜ** — L41 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L14 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L12 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1316199739"></a>
### `dbo._TrainingCamp_FnAddMember` · P3
161 satır · SELECT×10 INSERT×4 · 4 bağımlılık kaydı · ID 1316199739 · son DDL 2015-01-02

Başvurular — `_Char`, `_RefDummySlot`, `_TrainingCampBuffStatus`, `_TrainingCampMember`

- **P3 OKUMA** — L17 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o212195806"></a>
### `dbo._UnregisterTradeConflict_UserJob` · P3
138 satır · SELECT×11 UPDATE×6 DELETE×3 · 12 bağımlılık kaydı · ID 212195806 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharNewTrade`, `_CharQuest`, `_CharSkill`, `_CharTradeConflictJob`, `_ConsignmentTrade_Invest`, `_ItemPool`, `_RefQuestReward`, `_RefSkill`, `_TradeBagInventory`, `_User`, `_UserTradeConflictJob`

- **P3 İŞLEM** — L16 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1559676604"></a>
### `dbo._UPDATE_CHAR_GOLD_FOR_GUILDCHEST` · P3
21 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1559676604 · son DDL 2015-01-02

Başvurular — `_Char`

- **P3 İŞLEM** — L10 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1232723444"></a>
### `dbo._UPDATE_COST` · P2
202 satır · SELECT×3 INSERT×5 UPDATE×3 EXEC×1 · 8 bağımlılık kaydı · ID 1232723444 · son DDL 2015-01-02

Başvurular — `SRO_R_ACCOUNTDB.DBO._ConsumeSilkByGameServer`, `_Char`, `_CharCOS`, `_Guild`, `_GuildMember`, `_ResultOfPackageItemToMappingWithServerSide`, `_TrainingCampMember`, `_User`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SRO_R_ACCOUNTDB.DBO._ConsumeSilkByGameServer` için ortam eşlemesini doğrula.

<a id="o1767677345"></a>
### `dbo._Update_Gold_Control` · P3
43 satır · SELECT×4 UPDATE×1 · 1 bağımlılık kaydı · ID 1767677345 · son DDL 2015-01-02

Başvurular — `_SupportGoldConfig`

- **P3 OKUMA** — L21 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L21 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L19 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o196195749"></a>
### `dbo._UPDATE_GUILD_N_CHAR_GOLD` · P3
27 satır · UPDATE×2 · 2 bağımlılık kaydı · ID 196195749 · son DDL 2015-01-02

Başvurular — `_Char`, `_Guild`

- **P3 İŞLEM** — L12 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1607676775"></a>
### `dbo._UPDATE_USER_N_CHAR_GOLD` · P3
30 satır · UPDATE×2 · 2 bağımlılık kaydı · ID 1607676775 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Char`

- **P3 İŞLEM** — L13 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1591676718"></a>
### `dbo._UpdateAssociationReputation` · P3
44 satır · UPDATE×4 · 1 bağımlılık kaydı · ID 1591676718 · son DDL 2015-01-02

Başvurular — `_AssociationReputation`

- **P3 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o747201762"></a>
### `dbo._UpdateBuyCashItemList_By_WebItemMall` · P2
72 satır · SELECT×8 INSERT×1 DELETE×1 EXEC×2 · 4 bağımlılık kaydı · ID 747201762 · son DDL 2015-01-02

Başvurular — `SRO_R_Accountdb.DBO._DeleteSearchBuyCashItemList_By_WebItemMall`, `SRO_R_Accountdb.DBO._Result_BuyCashItemList`, `SRO_R_Accountdb.DBO._SearchBuyCashItemList_By_WebItemMall`, `_BuyCashItemList_By_Web`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SRO_R_Accountdb.DBO._DeleteSearchBuyCashItemList_By_WebItemMall`, `SRO_R_Accountdb.DBO._Result_BuyCashItemList`, `SRO_R_Accountdb.DBO._SearchBuyCashItemList_By_WebItemMall` için ortam eşlemesini doğrula.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L53 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o164195635"></a>
### `dbo._UpdateCharFestivalBalloonLevel` · P3
32 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 164195635 · son DDL 2015-01-02

Başvurular — `_CharFestivalBalloonLevel`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L8 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L6 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1270347640"></a>
### `dbo._UpdateCharFestivalReceipt` · P3
33 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1270347640 · son DDL 2015-01-02

Başvurular — `_CharFestivalReceipt`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L9 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o373576369"></a>
### `dbo._UpdateEntryTicketCandidatesList` · P3
20 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 373576369 · son DDL 2015-01-02

Başvurular — `_EntryTicketCandidatesList`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o357576312"></a>
### `dbo._UpdateEntryTicketWinnerList` · P3
18 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 357576312 · son DDL 2015-01-02

Başvurular — `_EntryTicketWinnerList`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1543676547"></a>
### `dbo._UpdateProcessState_ConsignmentTrade_CONSIGNMENT_INFO` · İzle
13 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1543676547 · son DDL 2015-01-02

Başvurular — `_ConsignmentTrade_Progress`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1527676490"></a>
### `dbo._UpdateProcessState_ConsignmentTrade_CONSIGNMENT_STATE_ONLY` · İzle
9 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1527676490 · son DDL 2015-01-02

Başvurular — `_ConsignmentTrade_Progress`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1771153355"></a>
### `dbo._UpdateProcessState_ConsignmentTrade_PATH_PATROL_INFO` · İzle
13 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1771153355 · son DDL 2015-01-02

Başvurular — `_ConsignmentTrade_Progress`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1755153298"></a>
### `dbo._UpdateProcessState_ConsignmentTrade_REWARD_MAGNIFICATION_RATIO_INFO` · İzle
9 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1755153298 · son DDL 2015-01-02

Başvurular — `_ConsignmentTrade_Progress`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1739153241"></a>
### `dbo._UpdateServerEvent` · P3
19 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1739153241 · son DDL 2015-01-02

Başvurular — `_ServerEvent`

- **P3 YILDIZ** — L8 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1723153184"></a>
### `dbo._UpdateServerEventReward` · P3
16 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1723153184 · son DDL 2015-01-02

Başvurular — `_ServerEventReward`

- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o880722190"></a>
### `dbo._UpdateSiegeFortressTaxRatio` · P2
21 satır · SELECT×1 UPDATE×1 EXEC×1 · 3 bağımlılık kaydı · ID 880722190 · son DDL 2015-01-02

Başvurular — `SRO_R_ACCOUNTDB.dbo._UpdateSiegeFortressTaxRatio`, `_RefSiegeFortress`, `_SiegeFortress`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SRO_R_ACCOUNTDB.dbo._UpdateSiegeFortressTaxRatio` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L16 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1989582126"></a>
### `dbo._UpdateSkillMastery` · P3
8 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1989582126 · son DDL 2015-01-02

Başvurular — `Tab_CharSkillMastery`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o996198599"></a>
### `dbo._UpdateTriangleJobWeekly` · P3
306 satır · SELECT×26 INSERT×6 UPDATE×7 DELETE×6 · 10 bağımlılık kaydı · ID 996198599 · son DDL 2015-01-02

Başvurular — `Tab_RefRanking_HunterActivity`, `Tab_RefRanking_HunterContribution`, `Tab_RefRanking_RobberActivity`, `Tab_RefRanking_RobberContribution`, `Tab_RefRanking_TraderActivity`, `Tab_RefRanking_TraderContribution`, `_Char`, `_CharTrijob`, `_RefObjCommon`, `_TrijobRewards`

- **P3 DÖNGÜ** — L41 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L28 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L36 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o247671930"></a>
### `dbo._UpdateTrijobRanking4Web` · P2
98 satır · SELECT×13 INSERT×8 UPDATE×3 DELETE×1 EXEC×2 · 12 bağımlılık kaydı · ID 247671930 · son DDL 2015-01-02

Başvurular — `SRO_R_ACCOUNTDB.dbo._UpdateTrijobRankingStatus`, `SRO_R_ACCOUNTDB.dbo.__TrijobRanking__`, `Tab_RefRanking_HunterActivity`, `Tab_RefRanking_HunterContribution`, `Tab_RefRanking_RobberActivity`, `Tab_RefRanking_RobberContribution`, `Tab_RefRanking_TraderActivity`, `Tab_RefRanking_TraderContribution`, `_Char`, `_CharNickNameList`, `_RefObjCommon`, `_TrijobRanking4WEB`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SRO_R_ACCOUNTDB.dbo._UpdateTrijobRankingStatus`, `SRO_R_ACCOUNTDB.dbo.__TrijobRanking__` için ortam eşlemesini doğrula.
- **P3 DÖNGÜ** — L48 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L44 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L87 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L43 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1284199625"></a>
### `dbo._UpdateUserFestivalScore` · P3
38 satır · SELECT×2 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 1284199625 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_UserFestivalScore`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L5 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1851153640"></a>
### `dbo._UpdateUserTradeConflictJob` · İzle
14 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1851153640 · son DDL 2015-01-02

Başvurular — `_UserTradeConflictJob`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o256719967"></a>
### `dbo._WeeklyStatistics` · P3
506 satır · SELECT×65 INSERT×12 DELETE×7 EXEC×3 · 22 bağımlılık kaydı · ID 256719967 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Chest`, `_Guild`, `_GuildChest`, `_InvCos`, `_Inventory`, `_InventoryForAvatar`, `_ItemPool`, `_Items`, `_RefObjCommon`, `_RefScrapOfPackageItem`, `_StatisticsForGacha`, `_Statistics_ItemsGradeOptLvRareMagOpt`, `_WeeklyStatistics_SystemItemExchange`, `_char`, `dbo.__Statistics_AbnormalChar`, `dbo.__Statistics_Gacha`, `dbo.__Statistics_ItemsAboveOpt8`, `dbo.__Statistics_ItemsCountInMall`, `dbo.__Statistics_ItemsGradeOptLevelRare`, `dbo.__Statistics_ItemsOptLevel`, `dbo.__Statistics_PetCount`

- **P3 DÖNGÜ** — L321 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L26 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o719055"></a>
### `dbo._WeeklyStatistics_SystemItemExchange` · P2
39 satır · SELECT×5 INSERT×3 DELETE×1 · 6 bağımlılık kaydı · ID 719055 · son DDL 2015-01-02

Başvurular — `##LOG_DB##.dbo._LogEventItem`, `SR_R_Shard1_LOG.dbo._LogEventItem`, `_ItemPool`, `_Items`, `_RefObjCommon`, `dbo.__Statistics_SystemExchageCoupon`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `##LOG_DB##.dbo._LogEventItem`, `SR_R_Shard1_LOG.dbo._LogEventItem` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o1230679482"></a>
### `dbo.Cimo_AddJobExp` · P2
54 satır · SELECT×9 UPDATE×1 EXEC×1 · 0 bağımlılık kaydı · ID 1230679482 · son DDL 2012-08-18

- **P2 SQL137** — L31 · `Must declare the scalar variable "@charid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.

<a id="o1422680166"></a>
### `dbo.cimo_AddNewChar` · P3
428 satır · SELECT×9 INSERT×16 EXEC×3 · 26 bağımlılık kaydı · ID 1422680166 · son DDL 2015-01-02

Başvurular — `_AddNewClientConfig`, `_Char`, `_CharAlchemy_MK_Recipe`, `_CharNameList`, `_CharNewTrade`, `_CharQuest`, `_CharSkill`, `_CharSkillMastery`, `_CharTradeConflictJob`, `_CharTrijob`, `_FriendGroup`, `_GetObjCountry`, `_Inventory`, `_InventoryForAvatar`, `_IsExistingCharName`, `_RefAlchemy_MK_Recipe`, `_RefCharDefault_Quest`, `_RefCharDefault_Skill`, `_RefCharDefault_SkillMastery`, `_RefDummySlot`, `_RefLearnRecipeByReqType`, `_RefQuest`, `_StaticAvatar`, `_TradeBagInventory`, `_TradeEquipInventory`, `_User`

- **P3 KİMLİK** — L213 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L229 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L102 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1438680223"></a>
### `dbo.cimo_AddNewChar_Inventory` · P3
32 satır · SELECT×1 INSERT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 1438680223 · son DDL 2015-01-02

Başvurular — `_Inventory`, `_items`, `dbo._LatestItemSerial`

- **P3 KİMLİK** — L30 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o1454680280"></a>
### `dbo.cimo_AddNewChar_Inventory_Avatar` · P3
33 satır · SELECT×1 INSERT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 1454680280 · son DDL 2015-01-02

Başvurular — `_items`, `dbo._InventoryForAvatar`, `dbo._LatestItemSerial`

- **P3 KİMLİK** — L30 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o1470680337"></a>
### `dbo.cimo_AddNewChar_Mastery_skill` · İzle
10 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1470680337 · son DDL 2015-01-02

Başvurular — `_CharSkillMastery`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1486680394"></a>
### `dbo.cimo_AddNewChar_skill` · İzle
9 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1486680394 · son DDL 2015-01-02

Başvurular — `_CharSkill`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1502680451"></a>
### `dbo.cimo_AddNewUser` · P3
107 satır · SELECT×5 INSERT×4 · 5 bağımlılık kaydı · ID 1502680451 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Chest`, `_ChestInfo`, `_UserTradeConflictJob`, `dbo._RefDummySlot`

- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L30 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L44 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1374679995"></a>
### `dbo.Cimo_all_CharOnlinestatus` · P3
35 satır · SELECT×3 · 3 bağımlılık kaydı · ID 1374679995 · son DDL 2015-01-02

Başvurular — `_user`, `dbo.Cimo_OnlineChar`, `dbo._AccountJID`

- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1646680964"></a>
### `dbo.cimo_char_inv_goods` · P3
33 satır · SELECT×2 · 6 bağımlılık kaydı · ID 1646680964 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Inventory`, `_char`, `_items`, `_user`, `dbo._RefObjCommon`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1662681021"></a>
### `dbo.cimo_charcos_info` · P3
19 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1662681021 · son DDL 2015-01-02

Başvurular — `dbo._CharCOS`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1678681078"></a>
### `dbo.cimo_charinfo` · P3
32 satır · SELECT×2 · 5 bağımlılık kaydı · ID 1678681078 · son DDL 2015-01-02

Başvurular — `_char`, `_user`, `dbo._AccountJID`, `dbo._CharTradeConflictJob`, `dbo._UserTradeConflictJob`

- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1262679596"></a>
### `dbo.Cimo_CharOnlinestatus` · P3
33 satır · SELECT×4 · 4 bağımlılık kaydı · ID 1262679596 · son DDL 2015-01-02

Başvurular — `_User`, `dbo.Cimo_OnlineChar`, `dbo._AccountJID`, `dbo._char`

- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L18 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1518680508"></a>
### `dbo.cimo_CharStat_SI` · P2
121 satır · SELECT×3 INSERT×1 UPDATE×1 EXEC×1 · 0 bağımlılık kaydı · ID 1518680508 · son DDL 2012-08-18

- **P2 SQL137** — L28 · `Must declare the scalar variable "@charID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L22 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1694681135"></a>
### `dbo.cimo_chest_andshard` · P3
66 satır · SELECT×6 UPDATE×2 EXEC×1 · 5 bağımlılık kaydı · ID 1694681135 · son DDL 2015-01-02

Başvurular — `Cimo_all_CharOnlinestatus`, `cimo_chest_change`, `dbo._Chest`, `dbo._ChestInfo`, `dbo.cimo_chest_change`

- **P3 DÖNGÜ** — L39 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L36 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1710681192"></a>
### `dbo.cimo_chest_changeinfo` · P3
26 satır · SELECT×6 · 3 bağımlılık kaydı · ID 1710681192 · son DDL 2015-01-02

Başvurular — `dbo._Chest`, `dbo._ChestInfo`, `dbo.cimo_chest_change`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1726681249"></a>
### `dbo.cimo_cos_charidnfo` · P3
13 satır · SELECT×1 · 3 bağımlılık kaydı · ID 1726681249 · son DDL 2015-01-02

Başvurular — `_char`, `_user`, `dbo._AccountJID`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1742681306"></a>
### `dbo.cimo_delete_cos` · P3
24 satır · SELECT×5 UPDATE×4 · 5 bağımlılık kaydı · ID 1742681306 · son DDL 2015-01-02

Başvurular — `_items`, `cimo_intocos`, `dbo._Chest`, `dbo._GuildChest`, `dbo._Inventory`

- **P3 DÖNGÜ** — L10 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L12 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L7 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1278679653"></a>
### `dbo.Cimo_EditItemValue` · P2
104 satır · SELECT×7 UPDATE×3 EXEC×1 · 0 bağımlılık kaydı · ID 1278679653 · son DDL 2012-08-18

- **P2 SQL137** — L76 · `Must declare the scalar variable "@itemid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L56 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1390680052"></a>
### `dbo.Cimo_event_goods_release` · P2
38 satır · SELECT×2 EXEC×2 · 0 bağımlılık kaydı · ID 1390680052 · son DDL 2012-08-18

- **P2 SQL137** — L18 · `Must declare the scalar variable "@CharID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1758681363"></a>
### `dbo.cimo_getCharNameList` · P3
12 satır · SELECT×1 · 3 bağımlılık kaydı · ID 1758681363 · son DDL 2015-01-02

Başvurular — `_User`, `_char`, `dbo._AccountJID`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1326679824"></a>
### `dbo.Cimo_GetItemfromSlot` · P3
59 satır · SELECT×10 UPDATE×2 · 4 bağımlılık kaydı · ID 1326679824 · son DDL 2015-01-02

Başvurular — `_items`, `dbo._Inventory`, `dbo._RefObjCommon`, `dbo._char`

- **P3 OKUMA** — L27 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L41 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1294679710"></a>
### `dbo.Cimo_GetItemfromSlot_ByCharnameNSlot` · P3
87 satır · SELECT×7 UPDATE×1 EXEC×1 · 5 bağımlılık kaydı · ID 1294679710 · son DDL 2015-01-02

Başvurular — `Cimo_CharOnlinestatus`, `_Inventory`, `_Items`, `_RefObjCommon`, `dbo._Inventory`

- **P3 OKUMA** — L48 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1310679767"></a>
### `dbo.Cimo_GetItemfromSlot_ByCharnameNSlot_2` · P3
80 satır · SELECT×7 UPDATE×1 EXEC×1 · 5 bağımlılık kaydı · ID 1310679767 · son DDL 2015-01-02

Başvurular — `Cimo_CharOnlinestatus`, `_Inventory`, `_Items`, `_RefObjCommon`, `dbo._Inventory`

- **P3 OKUMA** — L47 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1774681420"></a>
### `dbo.cimo_into_char` · İzle
6 satır · DML işareti yok · 0 bağımlılık kaydı · ID 1774681420 · son DDL 2012-08-18

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1790681477"></a>
### `dbo.cimo_into_npc_goods` · P3
145 satır · SELECT×13 INSERT×8 · 7 bağımlılık kaydı · ID 1790681477 · son DDL 2015-01-02

Başvurular — `_RefPackageItem`, `_RefPricePolicyOfItem`, `_RefScrapOfPackageItem`, `_RefShopGoods`, `cimo_npc_tab_code`, `dbo._RefObjCommon`, `dbo._RefObjItem`

- **P3 DÖNGÜ** — L58 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L20 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L55 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o46675264"></a>
### `dbo.cimo_into_npc_goods_new` · P3
234 satır · SELECT×15 INSERT×11 · 7 bağımlılık kaydı · ID 46675264 · son DDL 2015-01-02

Başvurular — `_RefPackageItem`, `_RefPricePolicyOfItem`, `_RefScrapOfPackageItem`, `_RefShopGoods`, `cimo_npc_tab_code_new`, `dbo._RefObjCommon`, `dbo._RefObjItem`

- **P3 DÖNGÜ** — L96 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L32 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L49 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L93 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1542348609"></a>
### `dbo.cimo_into_npc_goods_new_v1` · P3
152 satır · SELECT×9 INSERT×8 · 6 bağımlılık kaydı · ID 1542348609 · son DDL 2015-01-02

Başvurular — `_RefPackageItem`, `_RefPricePolicyOfItem`, `_RefScrapOfPackageItem`, `_RefShopGoods`, `dbo._RefObjCommon`, `dbo._RefObjItem`

- **P3 OKUMA** — L22 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L69 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1358679938"></a>
### `dbo.Cimo_Inventory_deleteItems` · P3
76 satır · SELECT×3 DELETE×1 EXEC×2 · 4 bağımlılık kaydı · ID 1358679938 · son DDL 2015-01-02

Başvurular — `Cimo_CharOnlinestatus`, `_BindingOptionWithItem`, `_Inventory`, `_SMC_DEL_ITEM`

- **P3 DÖNGÜ** — L41 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L35 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1342679881"></a>
### `dbo.Cimo_Inventory_ItemsDetails` · P3
41 satır · SELECT×2 EXEC×1 · 5 bağımlılık kaydı · ID 1342679881 · son DDL 2015-01-02

Başvurular — `Cimo_CharOnlinestatus`, `_BindingOptionWithItem`, `_Inventory`, `_items`, `dbo._RefObjCommon`

- **P3 OKUMA** — L31 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1534680565"></a>
### `dbo.cimo_InvSlot_num` · P3
24 satır · SELECT×2 · 2 bağımlılık kaydı · ID 1534680565 · son DDL 2015-01-02

Başvurular — `_Char`, `_inventory`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1822681591"></a>
### `dbo.cimo_item_log_add` · P3
29 satır · SELECT×2 INSERT×2 UPDATE×1 · 2 bağımlılık kaydı · ID 1822681591 · son DDL 2015-01-02

Başvurular — `cimo_itme_errnum`, `cimo_itme_log`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L14 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1838681648"></a>
### `dbo.cimo_jobup_level` · P3
23 satır · SELECT×4 INSERT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 1838681648 · son DDL 2015-01-02

Başvurular — `_CharTradeConflictJob`, `_RefTradeConflict_JobLevel`, `cimo_updateinfo_log`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1550680622"></a>
### `dbo.cimo_OptionItem_change` · P3
359 satır · SELECT×4 UPDATE×1 DELETE×1 · 8 bağımlılık kaydı · ID 1550680622 · son DDL 2015-01-02

Başvurular — `_BindingOptionWithItem`, `_char`, `_items`, `_user`, `dbo._AccountJID`, `dbo._BindingOptionWithItem`, `dbo._CharTradeConflictJob`, `dbo._Inventory`

- **P3 OKUMA** — L16 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1566680679"></a>
### `dbo.cimo_OptionItem_charidnfo` · P3
12 satır · SELECT×1 · 4 bağımlılık kaydı · ID 1566680679 · son DDL 2015-01-02

Başvurular — `_char`, `_user`, `dbo._AccountJID`, `dbo._CharTradeConflictJob`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1582680736"></a>
### `dbo.cimo_OptionItem_select` · P3
42 satır · SELECT×2 · 5 bağımlılık kaydı · ID 1582680736 · son DDL 2015-01-02

Başvurular — `_char`, `_user`, `dbo._AccountJID`, `dbo._CharTradeConflictJob`, `dbo._Inventory`

- **P3 OKUMA** — L16 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1854681705"></a>
### `dbo.cimo_pro_intoChar` · P3
14 satır · SELECT×1 · 5 bağımlılık kaydı · ID 1854681705 · son DDL 2015-01-02

Başvurular — `dbo._AccountJID`, `dbo._Char`, `dbo._CharTradeConflictJob`, `dbo._User`, `dbo._UserTradeConflictJob`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1870681762"></a>
### `dbo.cimo_pro_intoCharSkill` · P3
14 satır · SELECT×1 · 4 bağımlılık kaydı · ID 1870681762 · son DDL 2015-01-02

Başvurular — `_CharSkill`, `dbo._AccountJID`, `dbo._Char`, `dbo._User`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1886681819"></a>
### `dbo.cimo_pro_intoCharSkillMastery` · P3
13 satır · SELECT×1 · 4 bağımlılık kaydı · ID 1886681819 · son DDL 2015-01-02

Başvurular — `dbo._AccountJID`, `dbo._Char`, `dbo._CharSkillMastery`, `dbo._User`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1902681876"></a>
### `dbo.cimo_pro_intoInventory` · P3
43 satır · SELECT×1 · 6 bağımlılık kaydı · ID 1902681876 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Inventory`, `_char`, `_items`, `_user`, `dbo._RefObjCommon`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1918681933"></a>
### `dbo.cimo_pro_intoInventoryForAvatar` · P3
18 satır · SELECT×1 · 6 bağımlılık kaydı · ID 1918681933 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_char`, `_items`, `_user`, `dbo._InventoryForAvatar`, `dbo._RefObjCommon`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1598680793"></a>
### `dbo.cimo_QueryStatics_TradeConflictJobStatus` · P3
34 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1598680793 · son DDL 2015-01-02

Başvurular — `_UserTradeConflictJob`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1934681990"></a>
### `dbo.cimo_select_invrefid` · P3
46 satır · SELECT×4 · 4 bağımlılık kaydı · ID 1934681990 · son DDL 2015-01-02

Başvurular — `_Inventory`, `_char`, `_items`, `dbo._RefObjCommon`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1950682047"></a>
### `dbo.cimo_selet_changeJob` · P3
9 satır · SELECT×2 · 2 bağımlılık kaydı · ID 1950682047 · son DDL 2015-01-02

Başvurular — `dbo._AccountJID`, `dbo._UserTradeConflictJob`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1614680850"></a>
### `dbo.cimo_SP_ADDITEM_EXTERN` · P3
132 satır · SELECT×12 UPDATE×1 EXEC×2 · 8 bağımlılık kaydı · ID 1614680850 · son DDL 2015-01-02

Başvurular — `_Char`, `_RefObjCommon`, `_RefObjItem`, `_STRG_ADD_EQUIP_NORMAL`, `_STRG_ADD_EXPENDABLE`, `_inventory`, `_items`, `dbo.Cimo_OnlineChar`

- **P3 OKUMA** — L27 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L43 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1878349806"></a>
### `dbo.Cimo_SP_Member_DB_DeductExp` · P3
46 satır · SELECT×2 EXEC×1 · 3 bağımlılık kaydı · ID 1878349806 · son DDL 2015-01-02

Başvurular — `Cimo_SP_Member_ModifyExpNPoints`, `Cimo_TB_Member_userinfo`, `Cimo_Tb_Member_SendLog`

- **P3 DÖNGÜ** — L16 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L13 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1894349863"></a>
### `dbo.Cimo_SP_Member_ModifyExpNPoints` · P3
68 satır · SELECT×1 INSERT×2 UPDATE×2 · 2 bağımlılık kaydı · ID 1894349863 · son DDL 2015-01-02

Başvurular — `Cimo_TB_Member_SendLog`, `dbo.Cimo_TB_Member_UserInfo`

- **P3 OKUMA** — L22 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1910349920"></a>
### `dbo.Cimo_SP_Member_modifyServiceTime` · P3
38 satır · SELECT×3 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 1910349920 · son DDL 2015-01-02

Başvurular — `Cimo_TB_Member_UserInfo`, `dbo.Cimo_TB_Member_UserInfo`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1630680907"></a>
### `dbo.cimo_UnregisterTradeConflict_UserJob` · P3
112 satır · SELECT×7 UPDATE×3 DELETE×1 · 8 bağımlılık kaydı · ID 1630680907 · son DDL 2015-01-02

Başvurular — `_Char`, `_CharQuest`, `_RefQuestReward`, `_UserTradeConflictJob`, `_user`, `dbo.Cimo_OnlineChar`, `dbo._AccountJID`, `dbo._Inventory`

- **P3 OKUMA** — L29 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L59 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1982682161"></a>
### `dbo.cimo_update_CharExp` · P2
47 satır · SELECT×2 UPDATE×1 · 0 bağımlılık kaydı · ID 1982682161 · son DDL 2012-08-18

- **P2 SQL137** — L22 · `Must declare the scalar variable "@charID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L21 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L35 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1998682218"></a>
### `dbo.cimo_update_cos` · P3
62 satır · SELECT×9 INSERT×4 UPDATE×4 · 3 bağımlılık kaydı · ID 1998682218 · son DDL 2015-01-02

Başvurular — `_CharCOS`, `cimo_updateinfo_log`, `dbo._CharCOS`

- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2014682275"></a>
### `dbo.cimo_update_cosExp` · P2
70 satır · SELECT×7 UPDATE×2 · 0 bağımlılık kaydı · ID 2014682275 · son DDL 2012-08-18

- **P2 SQL137** — L18 · `Must declare the scalar variable "@charID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L17 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L31 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1406680109"></a>
### `dbo.Cimo_update_JobExp` · P2
43 satır · SELECT×1 UPDATE×1 EXEC×1 · 0 bağımlılık kaydı · ID 1406680109 · son DDL 2012-08-18

- **P2 SQL137** — L28 · `Must declare the scalar variable "@charid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.

<a id="o1966682104"></a>
### `dbo.cimo_upItemLvl` · P3
51 satır · SELECT×7 UPDATE×1 · 6 bağımlılık kaydı · ID 1966682104 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Inventory`, `_char`, `_items`, `_user`, `dbo._RefObjCommon`

- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L29 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o848722076"></a>
### `dbo.CompansateItemSellingPriceByRefItemID` · P3
170 satır · SELECT×24 INSERT×9 UPDATE×6 EXEC×1 · 10 bağımlılık kaydı · ID 848722076 · son DDL 2015-01-02

Başvurular — `_AccountJID`, `_Char`, `_Guild`, `_InvCOS`, `_Inventory`, `_RefObjCommon`, `_SEEK_N_DESTROY_ITEM`, `_chest`, `_guildchest`, `_items`

- **P3 DÖNGÜ** — L48 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 YILDIZ** — L24 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1558348666"></a>
### `dbo.SP_AddITEM_BY_event` · P2
131 satır · SELECT×9 UPDATE×3 EXEC×4 · 9 bağımlılık kaydı · ID 1558348666 · son DDL 2015-01-02

Başvurular — `SR_Shard1_LOG.dbo._AddLogItem`, `_AccountJID`, `_Char`, `_inventory`, `_user`, `dbo.SP_ADDITEM_EXTERN`, `dbo.SP_ADDITEM_EXTERN_lsc_new`, `event_WebMall_ItemLog`, `event_WebMall_OrderInfo`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SR_Shard1_LOG.dbo._AddLogItem` için ortam eşlemesini doğrula.
- **P3 DÖNGÜ** — L42 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L27 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L39 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1926349977"></a>
### `dbo.SP_AddITEM_ByMemberSys` · P2
217 satır · SELECT×7 INSERT×9 UPDATE×3 EXEC×12 · 0 bağımlılık kaydı · ID 1926349977 · son DDL 2013-05-09

- **P2 SQL137** — L80 · `Must declare the scalar variable "@jobid_u".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L28 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1307867726"></a>
### `dbo.SP_AddITEM_BYWEB` · P2
171 satır · SELECT×13 UPDATE×6 EXEC×6 · 9 bağımlılık kaydı · ID 1307867726 · son DDL 2015-01-02

Başvurular — `SR_R_Shard1_LOG.dbo._AddLogItem`, `WebMall_ItemLog`, `WebMall_OrderInfo`, `_AccountJID`, `_Char`, `_inventory`, `_user`, `dbo.SP_ADDITEM_EXTERN`, `dbo.SP_ADDITEM_EXTERN_lsc`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SR_R_Shard1_LOG.dbo._AddLogItem` için ortam eşlemesini doğrula.
- **P3 DÖNGÜ** — L49 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L30 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L46 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1291867669"></a>
### `dbo.SP_ADDITEM_EXTERN` · P3
176 satır · SELECT×10 EXEC×2 · 6 bağımlılık kaydı · ID 1291867669 · son DDL 2015-01-02

Başvurular — `_RefObjCommon`, `_RefObjItem`, `_STRG_ADD_EQUIP_NORMAL`, `_STRG_ADD_EXPENDABLE`, `_char`, `_inventory`

Yerel statik çağıran / başvuran (2) — `dbo.SP_AddITEM_BYWEB`, `dbo.SP_AddITEM_BY_event`

- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L15 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1574348723"></a>
### `dbo.SP_ADDITEM_EXTERN_lsc` · P3
116 satır · SELECT×11 INSERT×1 UPDATE×1 EXEC×2 · 9 bağımlılık kaydı · ID 1574348723 · son DDL 2015-01-02

Başvurular — `_RefObjCommon`, `_RefObjItem`, `_RentItemInfo`, `_STRG_ADD_EQUIP_NORMAL`, `_STRG_ADD_EXPENDABLE`, `_char`, `_inventory`, `_items`, `lsc_mob_updown`

Yerel statik çağıran / başvuran (1) — `dbo.SP_AddITEM_BYWEB`

- **P3 OKUMA** — L17 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L17 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1590348780"></a>
### `dbo.SP_ADDITEM_EXTERN_lsc_new` · P3
141 satır · SELECT×11 INSERT×2 UPDATE×3 EXEC×2 · 9 bağımlılık kaydı · ID 1590348780 · son DDL 2015-01-02

Başvurular — `_RefObjCommon`, `_RefObjItem`, `_RentItemInfo`, `_STRG_ADD_EQUIP_NORMAL`, `_STRG_ADD_EXPENDABLE`, `_char`, `_inventory`, `_items`, `lsc_mob_updown`

Yerel statik çağıran / başvuran (1) — `dbo.SP_AddITEM_BY_event`

- **P3 OKUMA** — L30 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L30 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o135671531"></a>
### `dbo.SP_DeleteRefHive` · P2
24 satır · SELECT×4 DELETE×1 · 2 bağımlılık kaydı · ID 135671531 · son DDL 2015-01-02

Başvurular — `Tab_RefHive`, `Tab_RefNest`

- **P2 İŞLEM** — L19 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o119671474"></a>
### `dbo.SP_DeleteRefNest` · P2
16 satır · SELECT×2 DELETE×1 · 1 bağımlılık kaydı · ID 119671474 · son DDL 2015-01-02

Başvurular — `Tab_RefNest`

- **P2 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o103671417"></a>
### `dbo.SP_DeleteRefTactics` · P2
18 satır · SELECT×2 DELETE×1 · 1 bağımlılık kaydı · ID 103671417 · son DDL 2015-01-02

Başvurular — `Tab_RefTactics`

- **P2 İŞLEM** — L13 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o87671360"></a>
### `dbo.SP_RefSpawnToolLogin` · İzle
19 satır · SELECT×3 UPDATE×1 · 1 bağımlılık kaydı · ID 87671360 · son DDL 2015-01-02

Başvurular — `Tab_DBSafe_CheckState`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o71671303"></a>
### `dbo.SP_RefSpawnToolLogOff` · İzle
21 satır · SELECT×3 UPDATE×1 · 1 bağımlılık kaydı · ID 71671303 · son DDL 2015-01-02

Başvurular — `Tab_DBSafe_CheckState`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o55671246"></a>
### `dbo.SP_UpdateRefHive` · İzle
24 satır · SELECT×2 UPDATE×1 · 1 bağımlılık kaydı · ID 55671246 · son DDL 2015-01-02

Başvurular — `Tab_RefHive`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o39671189"></a>
### `dbo.SP_UpdateRefNest` · İzle
55 satır · SELECT×7 UPDATE×1 · 3 bağımlılık kaydı · ID 39671189 · son DDL 2015-01-02

Başvurular — `Tab_RefHive`, `Tab_RefNest`, `_RefRegion`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

# SRO_VT_SHARD · Prosedür incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o1853822262"></a>
### `CT.Run` · P2
121 satır · SELECT×23 INSERT×7 UPDATE×14 EXEC×1 · 11 bağımlılık kaydı · ID 1853822262 · son DDL 2026-12-13

Başvurular — `CT.Audit`, `CT.Convoy`, `CT.Investment`, `CT.Payout`, `CT.Round`, `CT.Route`, `CT.Settings`, `dbo._CharTrijob`, `dbo._Inventory`, `dbo._Items`, `t.p.value`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `t.p.value` için ortam eşlemesini doğrula.

<a id="o329768232"></a>
### `dbo._ActivateCharCOS` · İzle
14 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 329768232 · son DDL 2021-02-23

Başvurular — `_CharCos`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1609160878"></a>
### `dbo._ADD_ITEM_EXTERN` · P3
133 satır · SELECT×10 EXEC×2 · 6 bağımlılık kaydı · ID 1609160878 · son DDL 2022-04-24

Başvurular — `_RefObjCommon`, `_RefObjItem`, `_STRG_ADD_EQUIP_NORMAL`, `_STRG_ADD_EXPENDABLE`, `_char`, `_inventory`

- **P3 OKUMA** — L26 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L21 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1625160935"></a>
### `dbo._ADD_ITEM_EXTERN_CHEST` · P3
134 satır · SELECT×2 EXEC×1 · 3 bağımlılık kaydı · ID 1625160935 · son DDL 2022-04-24

Başvurular — `_ADD_ITEM_EXTERN_CHEST_FAST`, `_AccountJID`, `_RefObjCommon`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o460893059"></a>
### `dbo._ADD_ITEM_EXTERN_CHEST_FAST` · P3
210 satır · SELECT×8 INSERT×9 UPDATE×3 EXEC×1 · 8 bağımlılık kaydı · ID 460893059 · son DDL 2022-04-24

Başvurular — `_Items`, `_RefObjCommon`, `_RefObjItem`, `_STRG_ALLOC_ITEM_NoTX`, `_TEMP_ADDITEMEXTERN_CHEST_LOG`, `_User`, `_chest`, `_chestinfo`

- **P3 OKUMA** — L27 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L14 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1334152394"></a>
### `dbo._AddCollectionBook_Item` · İzle
17 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1334152394 · son DDL 2022-04-24

Başvurular — `dbo._CharCollectionBook`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1182939586"></a>
### `dbo._AddFlagEventParticipant` · P3
14 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1182939586 · son DDL 2022-04-24

Başvurular — `_FlagWorld_EventParticipants`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o918150912"></a>
### `dbo._AddGPHistory` · P3
46 satır · SELECT×2 INSERT×1 · 3 bağımlılık kaydı · ID 918150912 · son DDL 2022-04-24

Başvurular — `_Char`, `_GPHistory`, `_Guild`

- **P3 KİMLİK** — L40 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L30 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1955134356"></a>
### `dbo._AddLogItem` · İzle
46 satır · INSERT×5 · 2 bağımlılık kaydı · ID 1955134356 · son DDL 2022-04-24

Başvurular — `SRO_VT_LOG._LogCashItem`, `SRO_VT_LOG._LogEventItem`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1795133786"></a>
### `dbo._AddNewChar` · P3
284 satır · SELECT×7 INSERT×10 EXEC×12 · 20 bağımlılık kaydı · ID 1795133786 · son DDL 2022-04-24

Başvurular — `_ADD_ITEM_EXTERN`, `_AddNewClientConfig`, `_Char`, `_CharNameList`, `_CharQuest`, `_CharSkill`, `_CharSkillMastery`, `_CharTrijob`, `_FN_ADD_INITIAL_EQUIP`, `_GetObjCountry`, `_Inventory`, `_InventoryForAvatar`, `_IsExistingCharName`, `_RefCharDefault_Quest`, `_RefCharDefault_Skill`, `_RefCharDefault_SkillMastery`, `_RefDummySlot`, `_RefQuest`, `_StaticAvatar`, `_User`

- **P3 KİMLİK** — L76 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L43 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L68 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o55059332"></a>
### `dbo._AddNewChar_THINH` · P3
287 satır · SELECT×5 INSERT×10 EXEC×10 · 19 bağımlılık kaydı · ID 55059332 · son DDL 2022-04-24

Başvurular — `_ADD_ITEM_EXTERN`, `_AccountJID`, `_AddNewClientConfig`, `_Char`, `_CharNameList`, `_CharQuest`, `_CharSkill`, `_CharSkillMastery`, `_CharTrijob`, `_FN_ADD_INITIAL_EQUIP`, `_GetObjCountry`, `_Inventory`, `_IsExistingCharName`, `_RefCharDefault_Quest`, `_RefCharDefault_Skill`, `_RefCharDefault_SkillMastery`, `_RefDummySlot`, `_StaticAvatar`, `_User`

- **P3 KİMLİK** — L82 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L52 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L74 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o985158655"></a>
### `dbo._AddNewClientConfig` · P1
36 satır · SELECT×1 INSERT×6 · 2 bağımlılık kaydı · ID 985158655 · son DDL 2021-02-23

Başvurular — `_ClientConfig`, `_RefDummySlot`

- **P1 YUVA** — L11 · 51 sınırı 120. yuvayı dışlıyor. Mevcut kayıtları da tamamla.
- **P3 OKUMA** — L20 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o528265187"></a>
### `dbo._AddNewCOS` · P3
94 satır · SELECT×1 INSERT×2 UPDATE×1 · 5 bağımlılık kaydı · ID 528265187 · son DDL 2021-02-23

Başvurular — `_CharCOS`, `_InvCOS`, `_Items`, `_RefObjChar`, `_RefObjCommon`

- **P3 DÖNGÜ** — L57 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 KİMLİK** — L38 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L17 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1939134299"></a>
### `dbo._AddNewUser` · P3
69 satır · SELECT×4 INSERT×3 · 4 bağımlılık kaydı · ID 1939134299 · son DDL 2021-02-23

Başvurular — `_AccountJID`, `_Chest`, `_ChestInfo`, `dbo._RefDummySlot`

- **P3 OKUMA** — L46 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L23 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L30 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2091466825"></a>
### `dbo._AddSiegeFortressObject` · P3
27 satır · INSERT×1 · 1 bağımlılık kaydı · ID 2091466825 · son DDL 2021-02-23

Başvurular — `_SiegeFortressObject`

- **P3 KİMLİK** — L18 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o982151140"></a>
### `dbo._AddTimedJob` · P3
46 satır · SELECT×1 INSERT×2 · 2 bağımlılık kaydı · ID 982151140 · son DDL 2022-04-24

Başvurular — `_Char`, `_TimedJob`

- **P3 KİMLİK** — L42 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1222151995"></a>
### `dbo._AddTimedJobForPet` · P3
43 satır · SELECT×1 INSERT×1 · 2 bağımlılık kaydı · ID 1222151995 · son DDL 2021-02-23

Başvurular — `_CharCOS`, `_TimedJobForPet`

- **P3 KİMLİK** — L33 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L23 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1464444341"></a>
### `dbo._AddTrijobReward` · İzle
7 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1464444341 · son DDL 2021-02-23

Başvurular — `_TrijobRewards`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1016442745"></a>
### `dbo._AllianceCreate` · P3
33 satır · INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 1016442745 · son DDL 2021-02-23

Başvurular — `_AlliedClans`, `_Guild`

- **P3 KİMLİK** — L18 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o1298103665"></a>
### `dbo._AllianceRemove` · İzle
27 satır · SELECT×1 UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 1298103665 · son DDL 2021-02-23

Başvurular — `_AlliedClans`, `_Guild`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1314103722"></a>
### `dbo._ASSIGN_GM_EQUIPS` · İzle
129 satır · DML işareti yok · 0 bağımlılık kaydı · ID 1314103722 · son DDL 2022-04-24

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1330103779"></a>
### `dbo._AssignNickName` · İzle
23 satır · INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 1330103779 · son DDL 2021-02-23

Başvurular — `_CanAssignThisNickName`, `_CharNickNameList`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1209575893"></a>
### `dbo._Begin_TrainingCampHonorRank` · P2
19 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1209575893 · son DDL 2021-02-23

Başvurular — `_TrainingCampHonorRank`

- **P2 İŞLEM** — L4 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 DÖNGÜ** — L10 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o801958479"></a>
### `dbo._Bind_Option_Manager` · P3
80 satır · SELECT×2 INSERT×1 UPDATE×1 DELETE×1 · 1 bağımlılık kaydı · ID 801958479 · son DDL 2021-02-23

Başvurular — `_BindingOptionWithItem`

- **P3 İŞLEM** — L15 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1956618459"></a>
### `dbo._BlockedWhisperer_Add` · P3
58 satır · SELECT×3 INSERT×1 · 2 bağımlılık kaydı · ID 1956618459 · son DDL 2021-02-23

Başvurular — `_BlockedWhisperers`, `_CharNameList`

- **P3 OKUMA** — L25 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L44 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1972618516"></a>
### `dbo._BlockedWhisperer_Remove` · P3
24 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1972618516 · son DDL 2021-02-23

Başvurular — `_BlockedWhisperers`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1346103836"></a>
### `dbo._BuildAccountDataDup` · P3
47 satır · SELECT×4 DELETE×1 EXEC×1 · 1 bağımlılık kaydı · ID 1346103836 · son DDL 2021-02-23

Başvurular — `_AccountJID`

- **P3 DİNAMİK** — L24 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 YILDIZ** — L10 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1362103893"></a>
### `dbo._CalcCharWithdrawSkill_n_Mastery` · P3
54 satır · SELECT×3 EXEC×4 · 6 bağımlılık kaydı · ID 1362103893 · son DDL 2022-04-24

Başvurular — `_CalcInvestedSP_Mastery`, `_CalcInvestedSP_Skill`, `_CalcWithdrawGold_Mastery`, `_CalcWithdrawGold_Skill`, `_Char`, `_TempWithdraw`

- **P3 DÖNGÜ** — L23 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İMLEÇ** — L20 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1378103950"></a>
### `dbo._CalcInvestedSP_Mastery` · İzle
12 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1378103950 · son DDL 2021-02-23

Başvurular — `_RefLevel`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1394104007"></a>
### `dbo._CalcInvestedSP_Skill` · İzle
19 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1394104007 · son DDL 2021-02-23

Başvurular — `_RefSkill`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1410104064"></a>
### `dbo._CalcInvestedSP_Skill_n_Mastery` · P3
33 satır · SELECT×3 EXEC×2 · 5 bağımlılık kaydı · ID 1410104064 · son DDL 2021-02-23

Başvurular — `_CalcInvestedSP_Mastery`, `_CalcInvestedSP_Skill`, `_CharSkill`, `_CharSkillMastery`, `_RefCharDefault_Skill`

- **P3 DÖNGÜ** — L14 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L10 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1426104121"></a>
### `dbo._CalcWithdrawGold_Mastery` · P3
21 satır · SELECT×1 · 2 bağımlılık kaydı · ID 1426104121 · son DDL 2021-02-23

Başvurular — `_RefDropGold`, `dbo.CalcWithdrwaGold_Skill_n_Mastery`

- **P3 DÖNGÜ** — L17 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o1442104178"></a>
### `dbo._CalcWithdrawGold_Skill` · P3
37 satır · SELECT×3 · 3 bağımlılık kaydı · ID 1442104178 · son DDL 2021-02-23

Başvurular — `_RefDropGold`, `_RefSkill`, `dbo.CalcWithdrwaGold_Skill_n_Mastery`

- **P3 DÖNGÜ** — L30 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L26 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1458104235"></a>
### `dbo._CanAssignThisNickName` · P3
20 satır · SELECT×2 · 2 bağımlılık kaydı · ID 1458104235 · son DDL 2021-02-23

Başvurular — `_CharNameList`, `_CharNickNameList`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1474104292"></a>
### `dbo._CASHITEM_STATISTIC` · P3
13 satır · SELECT×1 · 2 bağımlılık kaydı · ID 1474104292 · son DDL 2022-04-24

Başvurular — `SRO_VT_LOG.dbo._LogCashItem`, `_RefObjCommon`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o377768403"></a>
### `dbo._ChangeCOSState` · İzle
15 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 377768403 · son DDL 2021-02-23

Başvurular — `_CharCos`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o945958992"></a>
### `dbo._CharInstanceWorldDataMarkUpLastWorld` · İzle
26 satır · SELECT×2 UPDATE×2 · 1 bağımlılık kaydı · ID 945958992 · son DDL 2022-06-02

Başvurular — `_CharInstanceWorldData`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o961959049"></a>
### `dbo._CharInstanceWorldDataUpdate` · P2
53 satır · SELECT×2 INSERT×1 UPDATE×2 · 1 bağımlılık kaydı · ID 961959049 · son DDL 2022-04-24

Başvurular — `_CharInstanceworldData`

- **P2 İŞLEM** — L18 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1506104406"></a>
### `dbo._CheckFriendValidity` · P3
24 satır · SELECT×3 · 1 bağımlılık kaydı · ID 1506104406 · son DDL 2021-02-23

Başvurular — `_Friend`

- **P3 DÖNGÜ** — L13 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L5 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1522104463"></a>
### `dbo._ClearAllStaleCharacters` · P2
231 satır · SELECT×11 INSERT×4 UPDATE×4 DELETE×8 EXEC×3 · 16 bağımlılık kaydı · ID 1522104463 · son DDL 2021-02-23

Başvurular — `_CharNameList`, `_CharQuest`, `_CharSkill`, `_CharSkillMastery`, `_DeleteCharCOS_NoTX`, `_DeletedChar`, `_Guild`, `_GuildMember`, `_Guild_DelMember_NoTX`, `_Guild_DeleteGuild_NoTX`, `_Inventory`, `_ItemPool`, `_TempRemovedStaleChar`, `_TimedJob`, `_User`, `_char`

- **P2 SQL207** — L79 · `Invalid column name 'EngagedCOS'.` Canlı tablo sütunlarını prosedürle eşleştir.
- **P3 DÖNGÜ** — L33 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L29 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L9 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L27 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L35 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o838150627"></a>
### `dbo._ClearCOSInvItems` · İzle
46 satır · SELECT×4 UPDATE×1 DELETE×2 · 4 bağımlılık kaydı · ID 838150627 · son DDL 2021-02-23

Başvurular — `_CharCOS`, `_InvCOS`, `_ItemPool`, `_RentItemInfo`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1064442916"></a>
### `dbo._ClearInvalidCOS` · P3
44 satır · SELECT×3 DELETE×1 EXEC×1 · 3 bağımlılık kaydı · ID 1064442916 · son DDL 2021-02-23

Başvurular — `_CharCOS`, `_ClearCOSInvItems`, `_char`

- **P3 DÖNGÜ** — L18 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L11 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1570104634"></a>
### `dbo._ClearInvalidGuildMember` · P3
36 satır · SELECT×4 DELETE×1 · 2 bağımlılık kaydı · ID 1570104634 · son DDL 2021-02-23

Başvurular — `_GuildMember`, `_char`

- **P3 DÖNGÜ** — L13 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L8 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1586104691"></a>
### `dbo._ConvertPremiumExpTime` · P3
39 satır · SELECT×3 UPDATE×1 · 3 bağımlılık kaydı · ID 1586104691 · son DDL 2021-02-23

Başvurular — `_refobjcommon`, `_refobjitem`, `_timedjob`

- **P3 DÖNGÜ** — L18 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L14 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1302152280"></a>
### `dbo._CopyNestAndHiveFromDesignDB` · P2
30 satır · SELECT×2 INSERT×2 · 4 bağımlılık kaydı · ID 1302152280 · son DDL 2021-02-23

Başvurular — `SILKROAD_DESIGN.DBO.Tab_RefHive`, `SILKROAD_DESIGN.DBO.Tab_RefNest`, `Tab_RefHive`, `Tab_RefNest`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `SILKROAD_DESIGN.DBO.Tab_RefHive`, `SILKROAD_DESIGN.DBO.Tab_RefNest` için ortam eşlemesini doğrula.
- **P3 SATIR** — L7 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o361768346"></a>
### `dbo._COS_Naming` · İzle
27 satır · SELECT×2 UPDATE×1 · 1 bağımlılık kaydı · ID 361768346 · son DDL 2021-02-23

Başvurular — `_CharCOS`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o524893287"></a>
### `dbo._COS_Naming_TNET` · İzle
27 satır · SELECT×6 UPDATE×1 · 1 bağımlılık kaydı · ID 524893287 · son DDL 2021-02-23

Başvurular — `_CharCOS`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o393768460"></a>
### `dbo._DeleteCharCOS` · P3
28 satır · UPDATE×1 EXEC×1 · 2 bağımlılık kaydı · ID 393768460 · son DDL 2021-02-23

Başvurular — `_DeleteCharCOS_NoTX`, `_Items`

- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o409768517"></a>
### `dbo._DeleteCharCOS_NoTX` · İzle
29 satır · SELECT×1 DELETE×1 EXEC×1 · 2 bağımlılık kaydı · ID 409768517 · son DDL 2021-02-23

Başvurular — `_CharCOS`, `_ClearCOSInvItems`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o336264503"></a>
### `dbo._DeleteCharData_NoTX` · P2
218 satır · SELECT×6 UPDATE×3 DELETE×14 EXEC×2 · 0 bağımlılık kaydı · ID 336264503 · son DDL 2008-10-21

- **P2 SQL137** — L169 · `Must declare the scalar variable "@charid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 DÖNGÜ** — L63 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L53 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o441768631"></a>
### `dbo._DeleteCharPermanently` · P3
90 satır · SELECT×4 EXEC×1 · 4 bağımlılık kaydı · ID 441768631 · son DDL 2021-02-23

Başvurular — `_Char`, `_DeleteCharPermanently_NoTX`, `_User`, `_deletedchar`

- **P3 OKUMA** — L23 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L74 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o406656892"></a>
### `dbo._DeleteCharPermanently_NoTX` · P3
226 satır · SELECT×8 UPDATE×3 DELETE×16 EXEC×4 · 25 bağımlılık kaydı · ID 406656892 · son DDL 2022-04-24

Başvurular — `_BlockedWhisperers`, `_CharQuest`, `_CharSkill`, `_CharSkillMastery`, `_CharTrijob`, `_DeletedChar`, `_Friend`, `_Guild`, `_Guild_DelMember_NoTX`, `_Inventory`, `_InventoryForAvatar`, `_ItemPool`, `_Items`, `_Memo`, `_RefObjCommon`, `_RemoveClientConfig`, `_STRG_DEL_ITEM_NoTX`, `_TRAINING_CAMP_DELMEMBER`, `_TimedJob`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`, `_User`, `_char`, `_staticavatar`

- **P3 DÖNGÜ** — L25 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L15 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1698105090"></a>
### `dbo._DeleteCharTemporal` · P3
70 satır · SELECT×1 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 1698105090 · son DDL 2021-02-23

Başvurular — `_DeletedChar`, `_char`

- **P3 İŞLEM** — L44 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1876618174"></a>
### `dbo._DeleteCharTrijobSafeTradeData` · İzle
17 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1876618174 · son DDL 2021-02-23

Başvurular — `_CharTrijobSafeTrade`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1714105147"></a>
### `dbo._DeleteChestItem` · P3
45 satır · SELECT×6 UPDATE×1 EXEC×2 · 3 bağımlılık kaydı · ID 1714105147 · son DDL 2021-02-23

Başvurular — `_Chest`, `_GETJID_BY_CHARNAME`, `_STRG_FREE_ITEM_NoTX`

- **P3 İŞLEM** — L23 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o934150969"></a>
### `dbo._DeleteGPHistory` · P3
43 satır · SELECT×2 EXEC×1 · 2 bağımlılık kaydı · ID 934150969 · son DDL 2021-02-23

Başvurular — `_GPHistory`, `_Guild`

- **P3 DİNAMİK** — L31 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 İŞLEM** — L29 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1730105204"></a>
### `dbo._DeleteInventoryItem` · P3
21 satır · SELECT×3 EXEC×1 · 2 bağımlılık kaydı · ID 1730105204 · son DDL 2021-02-23

Başvurular — `_Char`, `_STRG_DEL_ITEM`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1272443657"></a>
### `dbo._DeleteOldTrijobData` · P3
9 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1272443657 · son DDL 2021-02-23

Başvurular — `_OldTrijob`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1158659571"></a>
### `dbo._DeleteServerEventReward` · P3
16 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1158659571 · son DDL 2021-02-23

Başvurular — `_ServerEventReward`

- **P3 YILDIZ** — L9 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o902150855"></a>
### `dbo._DelExpiredRentItemInStorage` · P2
203 satır · SELECT×15 INSERT×5 UPDATE×7 DELETE×1 EXEC×1 · 9 bağımlılık kaydı · ID 902150855 · son DDL 2021-02-23

Başvurular — `Log_DB.dbo._AddLogItem`, `_Chest`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_InventoryForAvatar`, `_ItemPool`, `_Items`, `_RentItemInfo`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `Log_DB.dbo._AddLogItem` için ortam eşlemesini doğrula.
- **P3 YILDIZ** — L100 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L22 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1746105261"></a>
### `dbo._EditCharPK` · P3
20 satır · SELECT×3 UPDATE×1 · 1 bağımlılık kaydı · ID 1746105261 · son DDL 2021-02-23

Başvurular — `_Char`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1762105318"></a>
### `dbo._EditCharStat` · P3
39 satır · SELECT×3 UPDATE×2 · 2 bağımlılık kaydı · ID 1762105318 · son DDL 2021-02-23

Başvurular — `_Char`, `_GuildMember`

- **P3 OKUMA** — L20 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1778105375"></a>
### `dbo._EditGuildStat` · İzle
29 satır · SELECT×4 UPDATE×1 · 1 bağımlılık kaydı · ID 1778105375 · son DDL 2021-02-23

Başvurular — `_guild`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o973819127"></a>
### `dbo._EXCHANGE_ITEM_BY_COUPON` · P3
317 satır · SELECT×15 INSERT×21 UPDATE×4 DELETE×2 MERGE×1 EXEC×2 · 11 bağımlılık kaydı · ID 973819127 · son DDL 2026-12-13

Başvurular — `_Char`, `_ExchangeItem_Payment_Data`, `_Inventory`, `_Items`, `_RefGift_ExchangeCoupon`, `_RefGift_ExchangeItem`, `_RefObjCommon`, `_RefRentItem`, `_RentIteminfo`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_DEL_ITEM_NoTX`

- **P3 DÖNGÜ** — L179 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L32 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L306 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L165 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L29 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1794105432"></a>
### `dbo._ExchangeTestClientData` · P3
196 satır · SELECT×5 UPDATE×4 EXEC×2 · 6 bağımlılık kaydı · ID 1794105432 · son DDL 2021-02-23

Başvurular — `_Char`, `_CharStorage`, `_FindRefObjCommonID`, `_RefObjChar`, `_RefObjCommon`, `_SelectRandomEquip`

- **P3 DÖNGÜ** — L98 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1172771831"></a>
### `dbo._ExistsServiceOffRentItem` · P3
7 satır · SELECT×2 · 2 bağımlılık kaydı · ID 1172771831 · son DDL 2022-04-24

Başvurular — `_Items`, `_RefRentItem`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L4 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1923134242"></a>
### `dbo._ExpandChestSlot` · P3
30 satır · SELECT×4 INSERT×2 · 2 bağımlılık kaydı · ID 1923134242 · son DDL 2021-02-23

Başvurular — `_Chest`, `_RefDummySlot`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L20 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1810105489"></a>
### `dbo._FillTestClientData` · P3
135 satır · SELECT×12 EXEC×4 · 3 bağımlılık kaydı · ID 1810105489 · son DDL 2021-02-23

Başvurular — `Tab_RefNest`, `_Char`, `_ExchangeTestClientData`

- **P3 DÖNGÜ** — L31 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L62 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L16 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1097159054"></a>
### `dbo._FIND_FIRST_EMPTY_SLOTINDEX_INVENTORY` · İzle
30 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1097159054 · son DDL 2021-02-23

Başvurular — `_Inventory`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1113159111"></a>
### `dbo._FIND_FIRST_EMPTY_SLOTINDEX_INVENTORY_COS` · İzle
30 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1113159111 · son DDL 2021-02-23

Başvurular — `_Invcos`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1032442802"></a>
### `dbo._FindDuplicatedItemID` · P3
271 satır · SELECT×51 INSERT×10 · 7 bağımlılık kaydı · ID 1032442802 · son DDL 2021-02-23

Başvurular — `_Char`, `_Chest`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_Items`, `_RefObjCommon`

- **P3 DÖNGÜ** — L20 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 YILDIZ** — L268 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L13 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1826105546"></a>
### `dbo._FindRefObjCommonID` · İzle
38 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1826105546 · son DDL 2021-02-23

Başvurular — `_RefObjCommon`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1842105603"></a>
### `dbo._FindRefShopTab` · P2
9 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1842105603 · son DDL 2021-02-23

Başvurular — `_RefShopTab`

- **P2 SQL207** — L7 · `Invalid column name 'TabID'.` Canlı tablo sütunlarını prosedürle eşleştir.

<a id="o937158484"></a>
### `dbo._FleaMarketNetworkDeleteCharAll` · P3
23 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 937158484 · son DDL 2021-02-23

Başvurular — `_FleaMarketNetwork`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L10 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o921158427"></a>
### `dbo._FleaMarketNetworkDeleteOne` · P3
24 satır · SELECT×1 DELETE×1 · 1 bağımlılık kaydı · ID 921158427 · son DDL 2021-02-23

Başvurular — `_FleaMarketNetwork`

- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o873158256"></a>
### `dbo._FleaMarketNetworkInsert` · P3
36 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 873158256 · son DDL 2021-02-23

Başvurular — `_FleaMarketNetwork`

- **P3 OKUMA** — L18 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L17 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o905158370"></a>
### `dbo._FleaMarketNetworkUpdateCash` · P3
25 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 905158370 · son DDL 2021-02-23

Başvurular — `_FleaMarketNetwork`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L12 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o889158313"></a>
### `dbo._FleaMarketNetworkUpdateState` · P3
25 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 889158313 · son DDL 2021-02-23

Başvurular — `_FleaMarketNetwork`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L12 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1858105660"></a>
### `dbo._FN_ADD_INITIAL_EQUIP` · İzle
53 satır · SELECT×3 UPDATE×2 EXEC×1 · 4 bağımlılık kaydı · ID 1858105660 · son DDL 2021-02-23

Başvurular — `_Chest`, `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1874105717"></a>
### `dbo._ForceDeleteCharacter` · P3
65 satır · SELECT×7 EXEC×1 · 4 bağımlılık kaydı · ID 1874105717 · son DDL 2021-02-23

Başvurular — `_DeleteCharPermanently_NoTX`, `_GuildMember`, `_User`, `_char`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L53 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1890105774"></a>
### `dbo._Friend_Add` · P3
78 satır · SELECT×6 INSERT×2 · 2 bağımlılık kaydı · ID 1890105774 · son DDL 2021-02-23

Başvurular — `_Char`, `_Friend`

- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L58 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1906105831"></a>
### `dbo._Friend_Remove` · P3
30 satır · SELECT×2 DELETE×2 · 1 bağımlılık kaydı · ID 1906105831 · son DDL 2021-02-23

Başvurular — `_Friend`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L15 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1529160593"></a>
### `dbo._GameWorldInitialize` · P3
22 satır · DML işareti yok · 1 bağımlılık kaydı · ID 1529160593 · son DDL 2021-02-23

Başvurular — `_CharInstanceworldData`

- **P3 SATIR** — L17 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.

<a id="o1577160764"></a>
### `dbo._GameWorldInstanceLeave` · İzle
15 satır · DELETE×1 · 1 bağımlılık kaydı · ID 1577160764 · son DDL 2021-02-23

Başvurular — `_CharInstanceworldData`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o169767662"></a>
### `dbo._GET_GUILD_GOLD` · P3
11 satır · SELECT×1 · 1 bağımlılık kaydı · ID 169767662 · son DDL 2021-02-23

Başvurular — `_Guild`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1417160194"></a>
### `dbo._GET_REMAIN_SILK` · P3
25 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1417160194 · son DDL 2021-02-23

Başvurular — `SRO_VT_ACCOUNT.dbo._GETSILKDATAFORGAMESERVER`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GET_REMAIN_SILK_bak` için şema, çağıran ve yetkileri kıyasla.

<a id="o1657161049"></a>
### `dbo._GET_REMAIN_SILK_bak` · P3
20 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1657161049 · son DDL 2021-02-23

Başvurular — `SRO_VT_ACCOUNT.dbo._GETSILKDATAFORGAMESERVER`

- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.
- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GET_REMAIN_SILK` için şema, çağıran ve yetkileri kıyasla.

<a id="o1938105945"></a>
### `dbo._GET_USER_GOLD` · P3
10 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1938105945 · son DDL 2021-02-23

Başvurular — `_AccountJID`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o256264218"></a>
### `dbo._GetAvatarInventoryItem` · P3
18 satır · SELECT×2 · 3 bağımlılık kaydı · ID 256264218 · son DDL 2021-02-23

Başvurular — `_Char`, `_InventoryForAvatar`, `_Items`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o272264275"></a>
### `dbo._GetAvatarInventoryItemBySerial` · İzle
9 satır · SELECT×1 · 0 bağımlılık kaydı · ID 272264275 · son DDL 2008-10-21

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1954106002"></a>
### `dbo._GetCharIDByName` · P3
14 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1954106002 · son DDL 2021-02-23

Başvurular — `_CHAR`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2099746783"></a>
### `dbo._GetCharTrainingCamp` · P3
27 satır · SELECT×3 · 2 bağımlılık kaydı · ID 2099746783 · son DDL 2021-02-23

Başvurular — `_Char`, `_TrainingCampMember`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1970106059"></a>
### `dbo._GetChestItem` · P3
113 satır · SELECT×6 INSERT×2 · 5 bağımlılık kaydı · ID 1970106059 · son DDL 2021-02-23

Başvurular — `_AccountJID`, `_Char`, `_Chest`, `_Items`, `_User`

- **P3 DÖNGÜ** — L92 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L111 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L82 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1986106116"></a>
### `dbo._GetChestItemBySerial` · P3
58 satır · SELECT×4 · 3 bağımlılık kaydı · ID 1986106116 · son DDL 2021-02-23

Başvurular — `_AccountJID`, `_Chest`, `_Items`

- **P3 OKUMA** — L34 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2002106173"></a>
### `dbo._GetEngagedCOSID` · P1
14 satır · SELECT×2 · 1 bağımlılık kaydı · ID 2002106173 · son DDL 2021-02-23

Başvurular — `_CHAR`

- **P1 COS** — ShardManager hedef 4 çağrısında olmayan EngagedCOS alanını okuyor. Etkin COS kaynağını oyun oturumuyla doğrula.
- **P2 SQL207** — L11 · `Invalid column name 'EngagedCOS'.` Canlı tablo sütunlarını prosedürle eşleştir.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o281768061"></a>
### `dbo._GetGuildChestItem` · P3
94 satır · SELECT×3 INSERT×2 · 3 bağımlılık kaydı · ID 281768061 · son DDL 2021-02-23

Başvurular — `_Guild`, `_GuildChest`, `_Items`

- **P3 DÖNGÜ** — L73 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L92 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L63 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o297768118"></a>
### `dbo._GetGuildChestItemBySerial` · İzle
8 satır · SELECT×1 · 0 bağımlılık kaydı · ID 297768118 · son DDL 2006-11-15

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o249767947"></a>
### `dbo._GETGUILDID_BY_GUILDNAME` · P3
19 satır · SELECT×2 · 1 bağımlılık kaydı · ID 249767947 · son DDL 2021-02-23

Başvurular — `_Guild`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2018106230"></a>
### `dbo._GetInventoryItem` · P3
17 satır · SELECT×2 · 3 bağımlılık kaydı · ID 2018106230 · son DDL 2021-02-23

Başvurular — `_Char`, `_Inventory`, `_Items`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o829558339"></a>
### `dbo._GetInventoryItem_sk` · P3
25 satır · SELECT×2 · 3 bağımlılık kaydı · ID 829558339 · son DDL 2021-02-23

Başvurular — `_Inventory`, `_Items`, `_RefObjCommon`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o813558282"></a>
### `dbo._GetInventoryItemByID64_sk` · P3
15 satır · SELECT×1 · 2 bağımlılık kaydı · ID 813558282 · son DDL 2021-02-23

Başvurular — `_Items`, `_RefObjCommon`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2034106287"></a>
### `dbo._GetInventoryItemBySerial` · P3
57 satır · SELECT×4 · 3 bağımlılık kaydı · ID 2034106287 · son DDL 2021-02-23

Başvurular — `_Char`, `_Inventory`, `_Items`

- **P3 OKUMA** — L34 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2050106344"></a>
### `dbo._GetItemList` · P3
28 satır · SELECT×3 · 2 bağımlılık kaydı · ID 2050106344 · son DDL 2021-02-23

Başvurular — `_Inventory`, `_char`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2066106401"></a>
### `dbo._GETJID_BY_CHARNAME` · P3
28 satır · SELECT×5 · 2 bağımlılık kaydı · ID 2066106401 · son DDL 2021-02-23

Başvurular — `_User`, `_char`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1054939130"></a>
### `dbo._GetLatestItemSerial` · İzle
8 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1054939130 · son DDL 2021-02-23

Başvurular — `_LatestItemSerial`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2098106515"></a>
### `dbo._GetLatestRegionID` · P3
9 satır · SELECT×1 · 1 bağımlılık kaydı · ID 2098106515 · son DDL 2021-02-23

Başvurular — `_Char`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1289159738"></a>
### `dbo._GetNeededSlotCountByBuyPackageItem` · P3
83 satır · SELECT×2 EXEC×1 · 3 bağımlılık kaydı · ID 1289159738 · son DDL 2021-02-23

Başvurular — `_GetScrapItemCount`, `_RefObjCommon`, `_RefScrapOfPackageItem`

- **P3 OKUMA** — L33 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o55983576"></a>
### `dbo._GetNPCPosByCodeName` · İzle
57 satır · SELECT×4 · 4 bağımlılık kaydı · ID 55983576 · son DDL 2021-02-23

Başvurular — `Tab_RefHive`, `Tab_RefNest`, `Tab_RefTactics`, `_RefObjCommon`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2114106572"></a>
### `dbo._GetObjCountry` · İzle
18 satır · SELECT×1 · 1 bağımlılık kaydı · ID 2114106572 · son DDL 2021-02-23

Başvurular — `_RefObjCommon`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1256443600"></a>
### `dbo._GetOldTrijobData` · P3
27 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1256443600 · son DDL 2021-02-23

Başvurular — `_OldTrijob`

- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2130106629"></a>
### `dbo._GetRefSkillGroupID` · İzle
8 satır · SELECT×1 · 1 bağımlılık kaydı · ID 2130106629 · son DDL 2021-02-23

Başvurular — `_RefSkillGroup`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2146106686"></a>
### `dbo._GetRefSkillID` · İzle
9 satır · SELECT×1 · 1 bağımlılık kaydı · ID 2146106686 · son DDL 2021-02-23

Başvurular — `_RefSkill`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o982658944"></a>
### `dbo._GetRestrictTeleLink` · P3
28 satır · SELECT×1 · 1 bağımlılık kaydı · ID 982658944 · son DDL 2021-02-23

Başvurular — `_refobjcommon`

- **P3 OKUMA** — L22 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1073959448"></a>
### `dbo._GetScrapItemCount` · P3
22 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1073959448 · son DDL 2021-02-23

Başvurular — `_RefScrapOfPackageItem`

- **P3 OKUMA** — L13 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1593160821"></a>
### `dbo._GetSilkHistory` · P3
58 satır · EXEC×1 · 0 bağımlılık kaydı · ID 1593160821 · son DDL 2007-10-11

- **P3 DİNAMİK** — L55 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.

<a id="o1181819868"></a>
### `dbo._GoriExchange` · İzle
60 satır · SELECT×3 INSERT×1 UPDATE×2 · 6 bağımlılık kaydı · ID 1181819868 · son DDL 2026-12-13

Başvurular — `dbo._Char`, `dbo._GoriChoices`, `dbo._GoriPayment`, `dbo._Inventory`, `dbo._Items`, `dbo._RefObjCommon`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1197819925"></a>
### `dbo._GoriStack` · İzle
41 satır · SELECT×7 INSERT×1 UPDATE×1 EXEC×1 · 6 bağımlılık kaydı · ID 1197819925 · son DDL 2026-12-13

Başvurular — `dbo._Char`, `dbo._GoriChoices`, `dbo._GoriPayment`, `dbo._Inventory`, `dbo._Items`, `dbo._STRG_ADD_EQUIP_NORMAL_NoTX`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o14623095"></a>
### `dbo._Guild_AddMember` · P3
25 satır · SELECT×1 EXEC×1 · 2 bağımlılık kaydı · ID 14623095 · son DDL 2021-02-23

Başvurular — `_Guild`, `_Guild_FnAddMember`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o30623152"></a>
### `dbo._Guild_Create` · P3
50 satır · SELECT×2 INSERT×1 EXEC×2 · 4 bağımlılık kaydı · ID 30623152 · son DDL 2021-02-23

Başvurular — `_Guild`, `_GuildMember`, `_Guild_CreateChest_NoTX`, `_Guild_FnAddMember`

- **P3 KİMLİK** — L23 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L16 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o217767833"></a>
### `dbo._Guild_CreateChest_NoTX` · P3
24 satır · SELECT×1 INSERT×1 · 2 bağımlılık kaydı · ID 217767833 · son DDL 2021-02-23

Başvurular — `_GuildChest`, `_RefDummySlot`

- **P3 OKUMA** — L16 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1118939358"></a>
### `dbo._Guild_Delegate_Master` · P3
79 satır · SELECT×3 UPDATE×2 · 1 bağımlılık kaydı · ID 1118939358 · son DDL 2021-02-23

Başvurular — `_GuildMember`

- **P3 İŞLEM** — L43 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o233767890"></a>
### `dbo._Guild_DeleteChest_NoTX` · P3
36 satır · SELECT×1 DELETE×1 EXEC×1 · 2 bağımlılık kaydı · ID 233767890 · son DDL 2021-02-23

Başvurular — `_GuildChest`, `_STRG_FREE_ITEM_NoTX`

- **P3 DÖNGÜ** — L14 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L9 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o62623266"></a>
### `dbo._Guild_DeleteGuild` · P3
30 satır · EXEC×2 · 2 bağımlılık kaydı · ID 62623266 · son DDL 2021-02-23

Başvurular — `_Guild_DeleteChest_NoTX`, `_Guild_DeleteGuild_NoTX`

- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o78623323"></a>
### `dbo._Guild_DeleteGuild_NoTX` · P3
39 satır · SELECT×3 UPDATE×1 DELETE×2 · 3 bağımlılık kaydı · ID 78623323 · son DDL 2021-02-23

Başvurular — `_Char`, `_Guild`, `_GuildMember`

- **P3 DÖNGÜ** — L25 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L19 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o94623380"></a>
### `dbo._Guild_DelMember` · P3
16 satır · EXEC×1 · 1 bağımlılık kaydı · ID 94623380 · son DDL 2021-02-23

Başvurular — `_Guild_DelMember_NoTX`

- **P3 İŞLEM** — L6 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o110623437"></a>
### `dbo._Guild_DelMember_NoTX` · İzle
32 satır · SELECT×2 UPDATE×1 DELETE×1 · 3 bağımlılık kaydı · ID 110623437 · son DDL 2021-02-23

Başvurular — `_Char`, `_Guild`, `_GuildMember`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1102939301"></a>
### `dbo._Guild_FnAddMember` · P3
73 satır · SELECT×4 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 1102939301 · son DDL 2021-02-23

Başvurular — `_Char`, `_GuildMember`

- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o142623551"></a>
### `dbo._Guild_Is_Master_Candidators` · P3
22 satır · SELECT×2 · 1 bağımlılık kaydı · ID 142623551 · son DDL 2021-02-23

Başvurular — `_char`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o158623608"></a>
### `dbo._Guild_IsExistingGuildName` · P3
11 satır · SELECT×1 · 1 bağımlılık kaydı · ID 158623608 · son DDL 2021-02-23

Başvurular — `_Guild`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o174623665"></a>
### `dbo._Guild_Master_Election_Available` · P3
22 satır · SELECT×2 · 1 bağımlılık kaydı · ID 174623665 · son DDL 2021-02-23

Başvurular — `_char`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o190623722"></a>
### `dbo._Guild_MatchHostileGuild` · P3
22 satır · INSERT×2 · 1 bağımlılık kaydı · ID 190623722 · son DDL 2021-02-23

Başvurular — `_HostileGuild`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 İŞLEM** — L5 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o206623779"></a>
### `dbo._Guild_RefreshMemberStatus` · İzle
20 satır · UPDATE×2 · 1 bağımlılık kaydı · ID 206623779 · son DDL 2021-02-23

Başvurular — `_GuildMember`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1134939415"></a>
### `dbo._Guild_ResetSiegeAuthority` · İzle
12 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1134939415 · son DDL 2021-02-23

Başvurular — `_GuildMember`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o222623836"></a>
### `dbo._GuildWar_AccountCombatResult` · P3
55 satır · SELECT×1 UPDATE×4 · 2 bağımlılık kaydı · ID 222623836 · son DDL 2021-02-23

Başvurular — `_GuildMember`, `_GuildWar`

- **P3 KİMLİK** — L54 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L15 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o238623893"></a>
### `dbo._GuildWar_Begin` · P3
51 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 238623893 · son DDL 2021-02-23

Başvurular — `_GuildWar`

- **P3 KİMLİK** — L46 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L24 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L37 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o254623950"></a>
### `dbo._GuildWar_EndOfWar` · P3
29 satır · SELECT×1 UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 254623950 · son DDL 2021-02-23

Başvurular — `_Guild`, `_GuildWar`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o313768175"></a>
### `dbo._HLP_RemoveForeignkey` · P3
56 satır · SELECT×8 EXEC×2 · 0 bağımlılık kaydı · ID 313768175 · son DDL 2006-11-15

- **P3 DÖNGÜ** — L15 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 DİNAMİK** — L22 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 İMLEÇ** — L9 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o286624064"></a>
### `dbo._InitCharStat` · İzle
23 satır · SELECT×1 UPDATE×2 · 2 bağımlılık kaydı · ID 286624064 · son DDL 2021-02-23

Başvurular — `_Char`, `_CharSkillMastery`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o302624121"></a>
### `dbo._InitializeCharSkill_Invest_n_Withdraw` · P3
46 satır · SELECT×3 INSERT×1 UPDATE×2 DELETE×1 EXEC×2 · 6 bağımlılık kaydı · ID 302624121 · son DDL 2021-02-23

Başvurular — `_CalcCharWithdrawSkill_n_Mastery`, `_CalcInvestedSP_Skill_n_Mastery`, `_Char`, `_CharSkill`, `_CharSkillMastery`, `_RefCharDefault_Skill`

- **P3 DÖNGÜ** — L24 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 YILDIZ** — L42 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L21 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1110659400"></a>
### `dbo._InitializeServerEvent` · P3
48 satır · SELECT×3 INSERT×1 DELETE×2 · 3 bağımlılık kaydı · ID 1110659400 · son DDL 2021-02-23

Başvurular — `_RefServerEvent`, `_ServerEvent`, `_ServerEventReward`

- **P3 DÖNGÜ** — L29 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L23 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1860618117"></a>
### `dbo._InsertCharTrijobSafeTradeData` · İzle
37 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1860618117 · son DDL 2021-02-23

Başvurular — `_CharTrijobSafeTrade`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1827133900"></a>
### `dbo._InsertDummySlotForExtention` · P3
62 satır · SELECT×2 INSERT×1 DELETE×1 · 3 bağımlılık kaydı · ID 1827133900 · son DDL 2021-02-23

Başvurular — `_Char`, `_Inventory`, `_RefDummySlot`

- **P3 İŞLEM** — L42 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1188771888"></a>
### `dbo._InsertEndQuestinCharByName` · P3
19 satır · SELECT×5 INSERT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 1188771888 · son DDL 2022-04-24

Başvurular — `_Char`, `_CharQuest`, `_RefQuest`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1140771717"></a>
### `dbo._InsertQuestinCharByName` · P3
18 satır · SELECT×5 INSERT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 1140771717 · son DDL 2022-04-24

Başvurular — `_Char`, `_CharQuest`, `_RefQuest`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o318624178"></a>
### `dbo._InsertQuotation` · P2
52 satır · SELECT×3 INSERT×1 UPDATE×1 EXEC×1 · 3 bağımlılık kaydı · ID 318624178 · son DDL 2021-02-23

Başvurular — `_FindRefObjCommonID`, `_ItemQuotation`, `_RefShop`

- **P2 SQL207** — L23 · `Invalid column name 'NPCID'.` Canlı tablo sütunlarını prosedürle eşleştir.
- **P3 YILDIZ** — L18 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o950658830"></a>
### `dbo._InsertRefChar` · P3
358 satır · SELECT×18 INSERT×1 UPDATE×1 EXEC×22 · 7 bağımlılık kaydı · ID 950658830 · son DDL 2021-02-23

Başvurular — `_FindRefObjCommonID`, `_GetRefSkillID`, `_InsertRefMonster_AssignedItemDrop`, `_InsertRefObjCommon`, `_RefObjChar`, `_RefObjCommon`, `_RefSkill`

- **P3 KİMLİK** — L254 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L168 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o350624292"></a>
### `dbo._InsertRefCharGen` · P3
25 satır · INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 350624292 · son DDL 2021-02-23

Başvurular — `_FindRefObjCommonID`, `_RefCharGen`

- **P3 İŞLEM** — L13 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o918658716"></a>
### `dbo._InsertRefCustomizingReservedItemDropForMonster` · P3
158 satır · SELECT×2 INSERT×1 · 5 bağımlılık kaydı · ID 918658716 · son DDL 2021-02-23

Başvurular — `_RefCustomizingReservedItemDropForMonster`, `_RefMagicOpt`, `_RefObjCommon`, `dbo.FN_ItemDropCommandFromString`, `dbo.FN_ItemGroupTypeFromString`

- **P3 OKUMA** — L26 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o366624349"></a>
### `dbo._InsertRefDropClassSel_Ammo` · İzle
17 satır · INSERT×1 · 1 bağımlılık kaydı · ID 366624349 · son DDL 2021-02-23

Başvurular — `_RefDropClassSel_Ammo`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o382624406"></a>
### `dbo._InsertRefDropClassSel_Cure` · P2
17 satır · INSERT×1 · 1 bağımlılık kaydı · ID 382624406 · son DDL 2021-02-23

Başvurular — `_RefDropClassSel_Cure`

- **P2 SQL213** — L11 · `Column name or number of supplied values does not match table definition.` INSERT hedef sütunlarını açıkça yaz, değer sayısı ve türlerini kontrol et.

<a id="o398624463"></a>
### `dbo._InsertRefDropClassSel_Enchant` · P3
218 satır · INSERT×1 · 1 bağımlılık kaydı · ID 398624463 · son DDL 2021-02-23

Başvurular — `_RefDropClassSel_Enchant`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o414624520"></a>
### `dbo._InsertRefDropClassSel_Equip` · İzle
62 satır · INSERT×1 · 1 bağımlılık kaydı · ID 414624520 · son DDL 2021-02-23

Başvurular — `_RefDropClassSel_Equip`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o430624577"></a>
### `dbo._InsertRefDropClassSel_RareEquip` · İzle
62 satır · INSERT×1 · 1 bağımlılık kaydı · ID 430624577 · son DDL 2021-02-23

Başvurular — `_RefDropClassSel_RareEquip`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o446624634"></a>
### `dbo._InsertRefDropClassSel_Recover` · İzle
19 satır · INSERT×1 · 1 bağımlılık kaydı · ID 446624634 · son DDL 2021-02-23

Başvurular — `_RefDropClassSel_Recover`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o462624691"></a>
### `dbo._InsertRefDropClassSel_Reinforce` · İzle
13 satır · INSERT×1 · 1 bağımlılık kaydı · ID 462624691 · son DDL 2021-02-23

Başvurular — `_RefDropClassSel_Reinforce`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o478624748"></a>
### `dbo._InsertRefDropClassSel_Scroll` · İzle
11 satır · INSERT×1 · 1 bağımlılık kaydı · ID 478624748 · son DDL 2021-02-23

Başvurular — `_RefDropClassSel_Scroll`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o494624805"></a>
### `dbo._InsertRefDropGold` · P3
39 satır · SELECT×3 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 494624805 · son DDL 2021-02-23

Başvurular — `_RefDropGold`

- **P3 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o510624862"></a>
### `dbo._InsertRefDropItemAssign` · İzle
21 satır · INSERT×1 EXEC×1 · 2 bağımlılık kaydı · ID 510624862 · son DDL 2021-02-23

Başvurular — `_FindRefObjCommonID`, `_RefDropItemAssign`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o526624919"></a>
### `dbo._InsertRefDropOptLevel` · P3
38 satır · SELECT×3 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 526624919 · son DDL 2021-02-23

Başvurular — `_RefDropOptLvlSel`

- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o427968701"></a>
### `dbo._InsertRefEvent` · P3
20 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 427968701 · son DDL 2021-02-23

Başvurular — `_RefEvent`

- **P3 YILDIZ** — L9 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o542624976"></a>
### `dbo._InsertRefEventZone` · İzle
39 satır · SELECT×2 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 542624976 · son DDL 2021-02-23

Başvurular — `_RefEventZone`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o422656949"></a>
### `dbo._InsertRefGameWorld` · P2
91 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 422656949 · son DDL 2021-02-23

Başvurular — `_RefGame_World`

- **P2 SQL207** — L58 · `Invalid column name 'GameConfig1'.` Canlı tablo sütunlarını prosedürle eşleştir.
- **P3 YILDIZ** — L54 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1254152109"></a>
### `dbo._InsertRefGameWorldBindGameWorldGroup` · İzle
43 satır · SELECT×3 INSERT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 1254152109 · son DDL 2021-02-23

Başvurular — `_RefGameWorldBindGameWorldGroup`, `_RefGameWorldGroup`, `_RefGame_World`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1270152166"></a>
### `dbo._InsertRefGameWorldGroup` · İzle
26 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1270152166 · son DDL 2021-02-23

Başvurular — `_RefGameWorldGroup`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1286152223"></a>
### `dbo._InsertRefGameWorldGroupConfig` · İzle
25 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1286152223 · son DDL 2021-02-23

Başvurular — `_RefGameWorldGroup_Config`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o73767320"></a>
### `dbo._InsertRefItem` · P2
286 satır · SELECT×3 INSERT×1 UPDATE×1 EXEC×2 · 4 bağımlılık kaydı · ID 73767320 · son DDL 2021-02-23

Başvurular — `_FindRefObjCommonID`, `_InsertRefObjCommon`, `_RefObjCommon`, `_RefObjItem`

- **P2 SQL213** — L220 · `Column name or number of supplied values does not match table definition.` INSERT hedef sütunlarını açıkça yaz, değer sayısı ve türlerini kontrol et.
- **P3 KİMLİK** — L254 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L138 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o574625090"></a>
### `dbo._InsertRefLevel` · P3
36 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 574625090 · son DDL 2021-02-23

Başvurular — `_RefLevel`

- **P3 YILDIZ** — L15 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L13 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o590625147"></a>
### `dbo._InsertRefMagicOpt` · P3
136 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 590625147 · son DDL 2021-02-23

Başvurular — `_RefMagicOpt`

- **P3 YILDIZ** — L74 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o606625204"></a>
### `dbo._InsertRefMagicOptAssign` · P3
54 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 606625204 · son DDL 2021-02-23

Başvurular — `_RefMagicOptAssign`

- **P3 YILDIZ** — L33 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o934658773"></a>
### `dbo._InsertRefMonster_AssignedItemDrop` · P2
212 satır · SELECT×12 INSERT×1 UPDATE×1 · 3 bağımlılık kaydı · ID 934658773 · son DDL 2021-02-23

Başvurular — `_RefMagicOpt`, `_RefMonster_AssignedItemDrop`, `_RefObjCommon`

- **P2 SQL213** — L191 · `Column name or number of supplied values does not match table definition.` INSERT hedef sütunlarını açıkça yaz, değer sayısı ve türlerini kontrol et.
- **P3 OKUMA** — L53 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L168 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o41767206"></a>
### `dbo._InsertRefObjCommon` · P3
128 satır · SELECT×2 INSERT×1 UPDATE×1 EXEC×1 · 2 bağımlılık kaydı · ID 41767206 · son DDL 2021-02-23

Başvurular — `_FindRefObjCommonID`, `_RefObjCommon`

- **P3 İŞLEM** — L62 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o638625318"></a>
### `dbo._InsertRefQuest` · P3
32 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 638625318 · son DDL 2021-02-23

Başvurular — `_RefQuest`

- **P3 YILDIZ** — L13 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o654625375"></a>
### `dbo._InsertRefRegion` · P3
47 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 654625375 · son DDL 2021-02-23

Başvurular — `_RefRegion`

- **P3 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o670625432"></a>
### `dbo._InsertRefShop` · P2
105 satır · SELECT×1 INSERT×1 UPDATE×1 EXEC×11 · 3 bağımlılık kaydı · ID 670625432 · son DDL 2021-02-23

Başvurular — `_FindRefObjCommonID`, `_FindRefShopTab`, `_RefShop`

- **P2 SQL8101** — L73 · `An explicit value for the identity column in table '_RefShop' can only be specified when a column list is used and IDENTITY_INSERT is ON.` IDENTITY alanına açık değer gönderimini ve hedef sütun listesini düzelt.
- **P3 İŞLEM** — L32 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o686625489"></a>
### `dbo._InsertRefShopGoods` · P2
82 satır · SELECT×1 INSERT×1 UPDATE×1 EXEC×2 · 0 bağımlılık kaydı · ID 686625489 · son DDL 2006-04-07

- **P2 SQL137** — L28 · `Must declare the scalar variable "@tab_ID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 YILDIZ** — L41 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L19 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o702625546"></a>
### `dbo._InsertRefShopItemGroup` · P3
28 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 702625546 · son DDL 2021-02-23

Başvurular — `_RefShopItemGroup`

- **P3 YILDIZ** — L8 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L6 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o718625603"></a>
### `dbo._InsertRefShopTab` · P2
38 satır · SELECT×2 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 718625603 · son DDL 2021-02-23

Başvurular — `_RefShopItemGroup`, `_RefShopTab`

- **P2 SQL207** — L21 · `Invalid column name 'AssocGroupID'.` Canlı tablo sütunlarını prosedürle eşleştir.
- **P3 YILDIZ** — L18 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o734625660"></a>
### `dbo._InsertRefSkill` · İzle
648 satır · SELECT×2 INSERT×1 UPDATE×1 EXEC×21 · 11 bağımlılık kaydı · ID 734625660 · son DDL 2021-02-23

Başvurular — `_FindRefObjCommonID`, `_GetRefSkillGroupID`, `_GetRefSkillID`, `_InsertRefSkillGroupID`, `_RefSkill`, `dbo.FN_BooleanFromString`, `dbo.FN_Param1FromString`, `dbo.FN_RaceFromString`, `dbo.FN_SkillActivityFromString`, `dbo.FN_SkillMasteryFromString`, `dbo.FN_WeaponFromString`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o750625717"></a>
### `dbo._InsertRefSkillGroupID` · P3
19 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 750625717 · son DDL 2021-02-23

Başvurular — `_RefSkillGroup`

- **P3 KİMLİK** — L17 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o89767377"></a>
### `dbo._InsertRefStruct` · P3
116 satır · SELECT×1 INSERT×1 UPDATE×1 EXEC×2 · 4 bağımlılık kaydı · ID 89767377 · son DDL 2021-02-23

Başvurular — `_FindRefObjCommonID`, `_InsertRefObjCommon`, `_RefObjCommon`, `_RefObjStruct`

- **P3 KİMLİK** — L84 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L64 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o998659001"></a>
### `dbo._InsertRefTeleLink` · P3
89 satır · SELECT×3 INSERT×1 UPDATE×1 EXEC×5 · 3 bağımlılık kaydı · ID 998659001 · son DDL 2021-02-23

Başvurular — `_GetRestrictTeleLink`, `_RefTeleLink`, `_RefTeleport`

- **P3 YILDIZ** — L50 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L34 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o966658887"></a>
### `dbo._InsertRefTeleport` · P2
87 satır · SELECT×3 INSERT×1 UPDATE×1 EXEC×1 · 3 bağımlılık kaydı · ID 966658887 · son DDL 2021-02-23

Başvurular — `_FindRefObjCommonID`, `_RefGame_World`, `_RefTeleport`

- **P2 SQL213** — L67 · `Column name or number of supplied values does not match table definition.` INSERT hedef sütunlarını açıkça yaz, değer sayısı ve türlerini kontrol et.
- **P3 YILDIZ** — L53 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L20 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1129575608"></a>
### `dbo._InsertSchedule` · İzle
32 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1129575608 · son DDL 2021-02-23

Başvurular — `_Schedule`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1094659343"></a>
### `dbo._InsertServerEvent` · P3
48 satır · SELECT×4 INSERT×1 · 2 bağımlılık kaydı · ID 1094659343 · son DDL 2021-02-23

Başvurular — `_RefServerEvent`, `_ServerEvent`

- **P3 DÖNGÜ** — L21 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 YILDIZ** — L24 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L15 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1142659514"></a>
### `dbo._InsertServerEventReward` · P3
17 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1142659514 · son DDL 2021-02-23

Başvurular — `_ServerEventReward`

- **P3 YILDIZ** — L10 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o2027466597"></a>
### `dbo._InsertSiegeFortress` · P3
27 satır · SELECT×2 INSERT×1 EXEC×1 · 4 bağımlılık kaydı · ID 2027466597 · son DDL 2021-02-23

Başvurular — `_InsertSiegeFortressStruct`, `_RefSiegeFortress`, `_SiegeFortress`, `dbo._SiegeFortress`

- **P3 DÖNGÜ** — L11 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L13 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L6 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2011466540"></a>
### `dbo._InsertSiegeFortressStruct` · P2
59 satır · SELECT×6 INSERT×1 · 7 bağımlılık kaydı · ID 2011466540 · son DDL 2021-02-23

Başvurular — `_RefEventZone`, `_RefGame_World`, `_RefObjChar`, `_RefObjCommon`, `_RefSiegeFortress`, `_SiegeFortressStruct`, `dbo._SiegeFortressStruct`

- **P2 SQL207** — L18 · `Invalid column name 'GameConfig1'.` Canlı tablo sütunlarını prosedürle eşleştir.
- **P3 DÖNGÜ** — L23 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L46 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L16 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1907134185"></a>
### `dbo._InsertToChestInfo` · P3
22 satır · SELECT×5 INSERT×2 · 3 bağımlılık kaydı · ID 1907134185 · son DDL 2021-02-23

Başvurular — `_Chest`, `_ChestInfo`, `_User`

- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L17 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o814625945"></a>
### `dbo._IsExistingCharName` · P3
26 satır · SELECT×2 · 2 bağımlılık kaydı · ID 814625945 · son DDL 2021-02-23

Başvurular — `_CharNameList`, `_CharNickNameList`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1129159168"></a>
### `dbo._IsValidPaymentDeviceOfPackageItemCost` · İzle
35 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1129159168 · son DDL 2021-02-23

Başvurular — `_RefPricePolicyOfItem`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o757838012"></a>
### `dbo._LinkRefRegions` · P2
191 satır · SELECT×23 UPDATE×23 EXEC×2 · 2 bağımlılık kaydı · ID 757838012 · son DDL 2022-05-04

Başvurular — `_RefRegion`, `_RefRegionBindAssocServer`

- **P2 İŞLEM** — L75 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 DÖNGÜ** — L89 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 DİNAMİK** — L92 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 İMLEÇ** — L97 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o176263933"></a>
### `dbo._Log_SEEK_N_DESTROY_ITEM_SELECT` · P3
17 satır · SELECT×1 · 1 bağımlılık kaydı · ID 176263933 · son DDL 2021-02-23

Başvurular — `_Log_SEEK_N_DESTROY_ITEM_FAST`

- **P3 OKUMA** — L16 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o846626059"></a>
### `dbo._MakeResurrectAbuserList` · P3
97 satır · SELECT×10 INSERT×2 UPDATE×1 DELETE×1 · 3 bağımlılık kaydı · ID 846626059 · son DDL 2022-05-01

Başvurular — `SRO_VT_LOG.dbo._LogEventChar`, `_Char`, `_TempSuspiciousUser`

- **P3 DÖNGÜ** — L36 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L30 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SATIR** — L8 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L6 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L28 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o444893002"></a>
### `dbo._Memo_Add` · P3
58 satır · SELECT×3 INSERT×1 · 2 bağımlılık kaydı · ID 444893002 · son DDL 2021-02-23

Başvurular — `_Char`, `_Memo`

- **P3 KİMLİK** — L57 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L37 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L14 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o903674267"></a>
### `dbo._Memo_Delete` · İzle
12 satır · DELETE×1 · 1 bağımlılık kaydı · ID 903674267 · son DDL 2021-02-23

Başvurular — `_Memo`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1150939472"></a>
### `dbo._ModifyCharPos` · İzle
30 satır · SELECT×4 UPDATE×1 · 1 bağımlılık kaydı · ID 1150939472 · son DDL 2021-02-23

Başvurular — `_char`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o910626287"></a>
### `dbo._MoveRegionCoordSpace` · P3
27 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 910626287 · son DDL 2021-02-23

Başvurular — `_RefRegion`

- **P3 DÖNGÜ** — L16 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L9 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o998151197"></a>
### `dbo._OPEN_MARKET_STATISTIC` · P2
12 satır · SELECT×1 · 2 bağımlılık kaydı · ID 998151197 · son DDL 2021-02-23

Başvurular — `_RefObjCommon`, `__LOG_DB__.dbo._LogEventItem`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `__LOG_DB__.dbo._LogEventItem` için ortam eşlemesini doğrula.
- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o1110151596"></a>
### `dbo._OpenMarket_Cancle` · P3
43 satır · SELECT×2 UPDATE×2 · 3 bağımlılık kaydı · ID 1110151596 · son DDL 2021-02-23

Başvurular — `_Inventory`, `_Items`, `_OpenMarket`

- **P3 İŞLEM** — L24 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1094151539"></a>
### `dbo._OpenMarket_Insert` · P3
61 satır · SELECT×3 INSERT×1 UPDATE×1 · 4 bağımlılık kaydı · ID 1094151539 · son DDL 2021-02-23

Başvurular — `_Char`, `_Inventory`, `_Items`, `_OpenMarket`

- **P3 İŞLEM** — L42 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1158151767"></a>
### `dbo._OpenMarket_Purchase` · P3
67 satır · SELECT×3 UPDATE×2 · 3 bağımlılık kaydı · ID 1158151767 · son DDL 2021-02-23

Başvurular — `_Char`, `_Inventory`, `_OpenMarket`

- **P3 İŞLEM** — L47 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1238152052"></a>
### `dbo._OpenMarket_Receipt` · P3
29 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1238152052 · son DDL 2021-02-23

Başvurular — `_OpenMarket`

- **P3 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1174151824"></a>
### `dbo._OpenMarket_Update` · P3
54 satır · SELECT×1 UPDATE×2 EXEC×1 · 2 bağımlılık kaydı · ID 1174151824 · son DDL 2021-02-23

Başvurular — `_OpenMarket`, `_STRG_DEL_ITEM_OPENMARKET`

- **P3 İŞLEM** — L22 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o926626344"></a>
### `dbo._QueryCharName` · P3
28 satır · SELECT×2 INSERT×1 · 2 bağımlılık kaydı · ID 926626344 · son DDL 2021-02-23

Başvurular — `_Char`, `_User`

- **P3 OKUMA** — L25 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L26 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1240443543"></a>
### `dbo._QueryOldTrijobInfo` · P3
34 satır · SELECT×3 · 1 bağımlılık kaydı · ID 1240443543 · son DDL 2021-02-23

Başvurular — `_OldTrijob`

- **P3 OKUMA** — L18 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o942626401"></a>
### `dbo._QueryStatics_CharLastLogout` · P3
45 satır · SELECT×3 INSERT×1 · 1 bağımlılık kaydı · ID 942626401 · son DDL 2021-02-23

Başvurular — `_Char`

- **P3 DÖNGÜ** — L29 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._ReportCharLastLogout` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L34 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L43 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o958626458"></a>
### `dbo._QueryStatics_GoldAmount` · P3
19 satır · SELECT×4 · 2 bağımlılık kaydı · ID 958626458 · son DDL 2021-02-23

Başvurular — `_AccountJID`, `_Char`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o974626515"></a>
### `dbo._QueryStatics_GoldAmount_Level` · P3
27 satır · SELECT×2 INSERT×1 · 1 bağımlılık kaydı · ID 974626515 · son DDL 2021-02-23

Başvurular — `_Char`

- **P3 DÖNGÜ** — L16 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L25 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o990626572"></a>
### `dbo._QueryStatics_Guild` · P3
14 satır · SELECT×2 INSERT×1 · 2 bağımlılık kaydı · ID 990626572 · son DDL 2021-02-23

Başvurular — `_Guild`, `_GuildMember`

- **P3 YILDIZ** — L12 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1006626629"></a>
### `dbo._QueryStatics_LevelDistribution` · P3
27 satır · SELECT×2 INSERT×1 · 1 bağımlılık kaydı · ID 1006626629 · son DDL 2021-02-23

Başvurular — `_Char`

- **P3 DÖNGÜ** — L15 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L21 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L25 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1022626686"></a>
### `dbo._QueryStatics_UserGoldRanking` · P3
9 satır · SELECT×2 UPDATE×1 · 3 bağımlılık kaydı · ID 1022626686 · son DDL 2021-02-23

Başvurular — `_AccountJID`, `_Char`, `_User`

- **P3 OKUMA** — L4 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1038626743"></a>
### `dbo._QueryUserCharByCharName` · P3
26 satır · SELECT×5 INSERT×1 · 3 bağımlılık kaydı · ID 1038626743 · son DDL 2021-02-23

Başvurular — `_AccountJID`, `_Char`, `_User`

- **P3 YILDIZ** — L24 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1720445253"></a>
### `dbo._QueryUserCharByNickName` · P3
50 satır · SELECT×5 · 4 bağımlılık kaydı · ID 1720445253 · son DDL 2021-02-23

Başvurular — `_AccountJID`, `_Char`, `_CharNickNameList`, `_User`

- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1054626800"></a>
### `dbo._QueryUserCharByUserID` · P3
20 satır · SELECT×4 INSERT×1 · 3 bağımlılık kaydı · ID 1054626800 · son DDL 2021-02-23

Başvurular — `_AccountJID`, `_Char`, `_User`

- **P3 YILDIZ** — L18 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1070626857"></a>
### `dbo._quest_manage` · İzle
14 satır · INSERT×1 DELETE×1 · 1 bağımlılık kaydı · ID 1070626857 · son DDL 2021-02-23

Başvurular — `_CharQuest`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1086626914"></a>
### `dbo._RecoverDeletedChar` · İzle
310 satır · SELECT×1 · 0 bağımlılık kaydı · ID 1086626914 · son DDL 2006-04-07

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1102626971"></a>
### `dbo._RefreshGuildMemberLevel` · P3
26 satır · SELECT×2 UPDATE×1 · 2 bağımlılık kaydı · ID 1102626971 · son DDL 2021-02-23

Başvurular — `_GuildMember`, `_char`

- **P3 DÖNGÜ** — L13 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L6 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1118627028"></a>
### `dbo._REMOVE_ALL_CHAR_DATA` · İzle
5 satır · SELECT×1 · 0 bağımlılık kaydı · ID 1118627028 · son DDL 2006-04-07

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1134627085"></a>
### `dbo._RemoveAllInvalidData` · İzle
49 satır · SELECT×4 UPDATE×1 DELETE×1 EXEC×2 · 6 bağımlılık kaydı · ID 1134627085 · son DDL 2021-02-23

Başvurular — `_Char`, `_ClearAllStaleCharacters`, `_ClearInvalidCOS`, `_DeletedChar`, `_Guild`, `_GuildWar`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o775673811"></a>
### `dbo._RemoveClientConfig` · İzle
6 satır · DELETE×1 · 1 bağımlılık kaydı · ID 775673811 · son DDL 2021-02-23

Başvurular — `_ClientConfig`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1092771546"></a>
### `dbo._RemoveQuestByCharName` · P3
19 satır · SELECT×5 INSERT×1 DELETE×1 · 3 bağımlılık kaydı · ID 1092771546 · son DDL 2022-04-24

Başvurular — `_Char`, `_CharQuest`, `_RefQuest`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1150627142"></a>
### `dbo._RenameCharName` · İzle
29 satır · SELECT×4 EXEC×1 · 2 bağımlılık kaydı · ID 1150627142 · son DDL 2021-02-23

Başvurular — `_RenameCharNameByID`, `_char`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1166627199"></a>
### `dbo._RenameCharNameByID` · P2
130 satır · SELECT×9 INSERT×2 UPDATE×8 · 0 bağımlılık kaydı · ID 1166627199 · son DDL 2006-04-07

- **P2 SQL137** — L9 · `Must declare the scalar variable "@charid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 DÖNGÜ** — L60 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L53 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1182627256"></a>
### `dbo._RenameGuildName` · İzle
39 satır · SELECT×7 UPDATE×1 · 1 bağımlılık kaydı · ID 1182627256 · son DDL 2021-02-23

Başvurular — `_guild`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o886150798"></a>
### `dbo._Rent_Info_Manager` · P2
52 satır · SELECT×1 INSERT×1 UPDATE×1 · 0 bağımlılık kaydı · ID 886150798 · son DDL 2011-07-08

- **P2 SQL137** — L26 · `Must declare the scalar variable "@itemid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 İŞLEM** — L16 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1198627313"></a>
### `dbo._ReportCharLastLogout` · P3
45 satır · SELECT×3 INSERT×1 · 1 bağımlılık kaydı · ID 1198627313 · son DDL 2021-02-23

Başvurular — `_Char`

- **P3 DÖNGÜ** — L29 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._QueryStatics_CharLastLogout` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L34 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L43 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1214627370"></a>
### `dbo._ReportCharLevel` · P3
33 satır · SELECT×2 INSERT×1 · 1 bağımlılık kaydı · ID 1214627370 · son DDL 2021-02-23

Başvurular — `_Char`

- **P3 DÖNGÜ** — L21 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L25 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L31 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1230627427"></a>
### `dbo._ReportDailyLog_All` · İzle
14 satır · SELECT×3 EXEC×3 · 3 bağımlılık kaydı · ID 1230627427 · son DDL 2021-02-23

Başvurular — `_ReportDailyLog_ConcurrentUser`, `_ReportDailyLog_Connection`, `_ReportDailyLog_Level`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1246627484"></a>
### `dbo._ReportDailyLog_ConcurrentUser` · P3
103 satır · SELECT×9 INSERT×2 UPDATE×1 DELETE×2 · 4 bağımlılık kaydı · ID 1246627484 · son DDL 2021-02-23

Başvurular — `_LogChar`, `_LogEventChar`, `_TempConcurrentUser`, `_TempConnectedChar`

- **P3 DÖNGÜ** — L53 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L16 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L66 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1262627541"></a>
### `dbo._ReportDailyLog_Connection` · P3
95 satır · SELECT×7 INSERT×1 UPDATE×3 DELETE×1 · 3 bağımlılık kaydı · ID 1262627541 · son DDL 2021-02-23

Başvurular — `_CharNameList`, `_LogEventChar`, `_TempConnectionLog`

- **P3 DÖNGÜ** — L40 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L5 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L34 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1278627598"></a>
### `dbo._ReportDailyLog_Level` · P3
69 satır · SELECT×8 INSERT×2 UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 1278627598 · son DDL 2021-02-23

Başvurular — `_Char`, `_TempLevelDistribution`

- **P3 DÖNGÜ** — L34 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L5 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L47 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1294627655"></a>
### `dbo._ReportDailyLog_TotalUser` · P3
51 satır · SELECT×4 INSERT×1 DELETE×1 · 2 bağımlılık kaydı · ID 1294627655 · son DDL 2021-02-23

Başvurular — `_LogEventChar`, `_TempConnectedChar`

- **P3 DÖNGÜ** — L34 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L36 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L15 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L28 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1310627712"></a>
### `dbo._ReportGoldAmount` · P3
13 satır · SELECT×4 · 2 bağımlılık kaydı · ID 1310627712 · son DDL 2021-02-23

Başvurular — `_AccountJID`, `_Char`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1326627769"></a>
### `dbo._ResetCharPos` · P3
44 satır · SELECT×3 UPDATE×2 · 3 bağımlılık kaydı · ID 1326627769 · son DDL 2021-02-23

Başvurular — `_Char`, `_RefObjCommon`, `_RefTeleport`

- **P3 DÖNGÜ** — L23 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L19 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L17 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1124771660"></a>
### `dbo._ResetQuestByCharName` · P3
19 satır · SELECT×1 DELETE×1 EXEC×1 · 3 bağımlılık kaydı · ID 1124771660 · son DDL 2022-04-24

Başvurular — `_Char`, `_CharQuest`, `_InsertQuestinCharByName`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1342627826"></a>
### `dbo._RestoreCharNameTable` · P3
44 satır · SELECT×2 EXEC×2 · 2 bağımlılık kaydı · ID 1342627826 · son DDL 2021-02-23

Başvurular — `_Char`, `_User`

- **P3 DÖNGÜ** — L25 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 DİNAMİK** — L14 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 OKUMA** — L30 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L20 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o476893116"></a>
### `dbo._RestoreCharNameTable_Faster` · P3
39 satır · SELECT×4 EXEC×2 · 2 bağımlılık kaydı · ID 476893116 · son DDL 2021-02-23

Başvurular — `_Char`, `_User`

- **P3 DİNAMİK** — L15 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 YILDIZ** — L28 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1358627883"></a>
### `dbo._ReviveChar` · P3
75 satır · SELECT×2 UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 1358627883 · son DDL 2021-02-23

Başvurular — `_Char`, `_deletedchar`

- **P3 İŞLEM** — L49 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1192443372"></a>
### `dbo._Reward_3Job_Related_Item` · P3
219 satır · SELECT×20 UPDATE×3 EXEC×4 · 9 bağımlılık kaydı · ID 1192443372 · son DDL 2021-02-23

Başvurular — `_CharCOS`, `_ClearInvalidCOS`, `_DeleteCharCOS_NoTX`, `_InvCOS`, `_Inventory`, `_Items`, `_RefObjCommon`, `_STRG_FREE_ITEM_NoTX`, `_char`

- **P3 DÖNGÜ** — L37 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L32 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1374627940"></a>
### `dbo._RptGuildMemberLv` · P3
86 satır · SELECT×3 INSERT×1 EXEC×1 · 3 bağımlılık kaydı · ID 1374627940 · son DDL 2021-02-23

Başvurular — `_Char`, `_Guild`, `_GuildMember`

- **P3 DÖNGÜ** — L53 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 DİNAMİK** — L84 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 İMLEÇ** — L39 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o192263990"></a>
### `dbo._SEEK_N_DESTROY_ITEM` · P3
120 satır · SELECT×24 INSERT×2 UPDATE×7 DELETE×1 · 9 bağımlılık kaydı · ID 192263990 · son DDL 2021-02-23

Başvurular — `_Chest`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_InventoryForAvatar`, `_ItemPool`, `_Items`, `_Log_SEEK_N_DESTROY_ITEM_FAST`, `_RefObjCommon`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L24 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L34 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1406628054"></a>
### `dbo._SelectRandomEquip` · P3
74 satır · SELECT×4 · 2 bağımlılık kaydı · ID 1406628054 · son DDL 2021-02-23

Başvurular — `_RefObjCommon`, `_RefObjItem`

- **P3 DÖNGÜ** — L23 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L14 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1422628111"></a>
### `dbo._SetExpOffsetRatio` · İzle
8 satır · SELECT×2 UPDATE×1 · 2 bağımlılık kaydı · ID 1422628111 · son DDL 2021-02-23

Başvurular — `_Char`, `_RefLevel`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o39983519"></a>
### `dbo._SiegeFortressCollectForgedItem` · P3
202 satır · SELECT×2 UPDATE×1 DELETE×1 EXEC×6 · 7 bağımlılık kaydı · ID 39983519 · son DDL 2021-02-23

Başvurular — `_Find_First_Empty_Slotindex_Inventory`, `_RefObjCommon`, `_STRG_ADD_ALCHEMYSTONE_NoTX`, `_STRG_ADD_EQUIP_NORMAL_NoTX`, `_STRG_ADD_EXPENDABLE_NoTX`, `_STRG_ADD_ITEM_MAGIC_NoTX`, `_SiegeFortressItemForge`

- **P3 OKUMA** — L70 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L81 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o950151026"></a>
### `dbo._SiegeFortressEngageBlessBuff` · P3
62 satır · SELECT×3 UPDATE×2 · 3 bağımlılık kaydı · ID 950151026 · son DDL 2021-02-23

Başvurular — `_Char`, `_Guild`, `_RefSiegeBlessBuff`

- **P3 İŞLEM** — L44 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o580769722"></a>
### `dbo._SiegeFortressEntryDungeon` · P3
64 satır · SELECT×3 UPDATE×2 · 3 bağımlılık kaydı · ID 580769722 · son DDL 2021-02-23

Başvurular — `_Char`, `_Guild`, `_RefSiegeDungeon`

- **P3 İŞLEM** — L45 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o135983861"></a>
### `dbo._SiegeFortressFinished` · P3
140 satır · SELECT×3 UPDATE×2 DELETE×7 EXEC×3 · 11 bağımlılık kaydı · ID 135983861 · son DDL 2021-02-23

Başvurular — `_Guild_ResetSiegeAuthority`, `_RefObjCommon`, `_SiegeFortress`, `_SiegeFortressBattleRecord`, `_SiegeFortressItemForge`, `_SiegeFortressObject`, `_SiegeFortressRequest`, `_SiegeFortressResetStructUpgradeLevel_NoTx`, `_SiegeFortressResetStruct_NoTx`, `_SiegeFortressStoneState`, `_SiegeFortressStruct`

- **P3 OKUMA** — L42 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L21 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2043466654"></a>
### `dbo._SiegeFortressHireNPC` · P3
65 satır · SELECT×2 UPDATE×3 · 3 bağımlılık kaydı · ID 2043466654 · son DDL 2021-02-23

Başvurular — `_Char`, `_Guild`, `_SiegeFortress`

- **P3 İŞLEM** — L41 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2059466711"></a>
### `dbo._SiegeFortressRequestSiege` · P3
51 satır · SELECT×2 INSERT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 2059466711 · son DDL 2021-02-23

Başvurular — `_Char`, `_SiegeFortressRequest`

- **P3 YILDIZ** — L28 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L33 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2123466939"></a>
### `dbo._SiegeFortressResetStruct_NoTx` · P3
32 satır · SELECT×6 UPDATE×1 · 3 bağımlılık kaydı · ID 2123466939 · son DDL 2021-02-23

Başvurular — `_RefObjChar`, `_RefObjCommon`, `_SiegeFortressStruct`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2139466996"></a>
### `dbo._SiegeFortressResetStructUpgradeLevel_NoTx` · P3
33 satır · EXEC×1 · 1 bağımlılık kaydı · ID 2139466996 · son DDL 2021-02-23

Başvurular — `_SiegeFortressResetStruct_NoTx`

- **P3 DÖNGÜ** — L21 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o71983633"></a>
### `dbo._SiegeFortressResetTempStruct_NoTx` · P3
65 satır · SELECT×10 UPDATE×1 · 4 bağımlılık kaydı · ID 71983633 · son DDL 2021-02-23

Başvurular — `_RefObjChar`, `_RefObjCommon`, `_RefSiegeStructUpgrade`, `_SiegeFortressStruct`

- **P3 DÖNGÜ** — L26 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L48 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L19 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o87983690"></a>
### `dbo._SiegeFortressResetTempStructAll_NoTx` · P3
33 satır · EXEC×1 · 1 bağımlılık kaydı · ID 87983690 · son DDL 2021-02-23

Başvurular — `_SiegeFortressResetTempStruct_NoTx`

- **P3 DÖNGÜ** — L21 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o23983462"></a>
### `dbo._SiegeFortressStatusUpdateForWeb` · P3
98 satır · SELECT×20 EXEC×1 · 6 bağımlılık kaydı · ID 23983462 · son DDL 2021-02-23

Başvurular — `SRO_VT_ACCOUNT.dbo._UpdateSiegeFortressStatus`, `_AlliedClans`, `_Guild`, `_GuildMember`, `_RefSiegeFortress`, `_SiegeFortress`

- **P3 DÖNGÜ** — L26 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L22 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L21 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2107466882"></a>
### `dbo._SiegeFortressStructInsert` · P3
33 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 2107466882 · son DDL 2021-02-23

Başvurular — `_SiegeFortressStruct`

- **P3 OKUMA** — L12 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L22 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2075466768"></a>
### `dbo._SiegeFortressTaxCollect` · P3
39 satır · SELECT×1 UPDATE×2 · 2 bağımlılık kaydı · ID 2075466768 · son DDL 2021-02-23

Başvurular — `_Char`, `_SiegeFortress`

- **P3 İŞLEM** — L21 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o103983747"></a>
### `dbo._SiegeFortressTempFinished` · P3
77 satır · SELECT×2 UPDATE×1 DELETE×3 EXEC×2 · 7 bağımlılık kaydı · ID 103983747 · son DDL 2021-02-23

Başvurular — `_RefObjCommon`, `_SiegeFortress`, `_SiegeFortressObject`, `_SiegeFortressResetStruct_NoTx`, `_SiegeFortressResetTempStructAll_NoTx`, `_SiegeFortressStoneState`, `_SiegeFortressStruct`

- **P3 OKUMA** — L27 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L21 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1666469361"></a>
### `dbo._Skill_BaoHiem_Cong_TNET` · P2
18 satır · SELECT×2 UPDATE×2 · 0 bağımlılık kaydı · ID 1666469361 · son DDL 2009-09-22

- **P2 SQL137** — L7 · `Must declare the scalar variable "@charid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 İŞLEM** — L5 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1698469475"></a>
### `dbo._Skill_BaoHiem_DangKi_TNET` · P2
18 satır · SELECT×2 INSERT×1 UPDATE×1 · 0 bağımlılık kaydı · ID 1698469475 · son DDL 2009-09-22

- **P2 SQL137** — L8 · `Must declare the scalar variable "@charid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 İŞLEM** — L7 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1682469418"></a>
### `dbo._Skill_BaoHiem_Tru_TNET` · P2
18 satır · SELECT×2 UPDATE×2 · 0 bağımlılık kaydı · ID 1682469418 · son DDL 2009-09-22

- **P2 SQL137** — L7 · `Must declare the scalar variable "@charid".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 İŞLEM** — L5 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1438628168"></a>
### `dbo._skill_manage` · İzle
32 satır · INSERT×2 UPDATE×2 DELETE×2 · 2 bağımlılık kaydı · ID 1438628168 · son DDL 2021-02-23

Başvurular — `_CharSkill`, `_CharSkillMastery`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o208264047"></a>
### `dbo._SMC_ADD_ITEM` · P2
277 satır · SELECT×31 UPDATE×6 EXEC×1 · 0 bağımlılık kaydı · ID 208264047 · son DDL 2008-10-21

- **P2 SQL137** — L256 · `Must declare the scalar variable "@OwnerID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.

<a id="o806150513"></a>
### `dbo._SMC_DEL_ITEM` · P2
154 satır · SELECT×23 UPDATE×4 DELETE×1 EXEC×1 · 0 bağımlılık kaydı · ID 806150513 · son DDL 2011-07-08

- **P2 SQL137** — L101 · `Must declare the scalar variable "@OwnerID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.
- **P3 OKUMA** — L122 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L91 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o112263705"></a>
### `dbo._SMC_DEL_TRAINING_CAMP` · P3
23 satır · SELECT×3 EXEC×1 · 2 bağımlılık kaydı · ID 112263705 · son DDL 2021-02-23

Başvurular — `_TRAINING_CAMP_DELCAMP`, `_TrainingCampMember`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o144263819"></a>
### `dbo._SMC_DEL_TRAINING_CAMP_MEMBER` · P3
24 satır · SELECT×3 EXEC×1 · 2 bağımlılık kaydı · ID 144263819 · son DDL 2021-02-23

Başvurular — `_Char`, `_TRAINING_CAMP_DELMEMBER`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o265768004"></a>
### `dbo._SMC_EDIT_GUILDGOLD` · İzle
22 satır · SELECT×4 UPDATE×1 · 1 bağımlılık kaydı · ID 265768004 · son DDL 2021-02-23

Başvurular — `_Guild`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1108771603"></a>
### `dbo._SMC_EDIT_GUILDNICK` · P3
26 satır · SELECT×6 UPDATE×1 · 3 bağımlılık kaydı · ID 1108771603 · son DDL 2022-04-24

Başvurular — `_Char`, `_Guild`, `_GuildMember`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o240264161"></a>
### `dbo._SMC_EDIT_ITEM` · P2
146 satır · SELECT×20 UPDATE×2 · 0 bağımlılık kaydı · ID 240264161 · son DDL 2008-10-21

- **P2 SQL137** — L81 · `Must declare the scalar variable "@itemID".` Değişken bildirimi ve büyük/küçük I/İ yazımını sunucu harmanlamasıyla karşılaştır.

<a id="o96263648"></a>
### `dbo._SMC_EDIT_TRAINING_CAMP` · İzle
22 satır · SELECT×2 UPDATE×1 · 1 bağımlılık kaydı · ID 96263648 · son DDL 2021-02-23

Başvurular — `_TrainingCamp`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o128263762"></a>
### `dbo._SMC_EDIT_TRAINING_CAMP_MEMBER` · P3
29 satır · SELECT×4 UPDATE×1 · 2 bağımlılık kaydı · ID 128263762 · son DDL 2021-02-23

Başvurular — `_Char`, `_TrainingCampMember`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1752445367"></a>
### `dbo._SMC_EDIT_TRIJOB` · P3
27 satır · SELECT×4 UPDATE×1 · 2 bağımlılık kaydı · ID 1752445367 · son DDL 2021-02-23

Başvurular — `_Char`, `_CharTrijob`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1736445310"></a>
### `dbo._SMC_EDIT_TRIJOBNICK` · İzle
20 satır · SELECT×4 UPDATE×1 · 2 bağımlılık kaydı · ID 1736445310 · son DDL 2021-02-23

Başvurular — `_Char`, `_CharNickNameList`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1502628396"></a>
### `dbo._SMC_EDIT_USERGOLD` · İzle
23 satır · SELECT×4 UPDATE×1 · 1 bağımlılık kaydı · ID 1502628396 · son DDL 2021-02-23

Başvurular — `_AccountJID`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1768445424"></a>
### `dbo._SMC_GOLD_INCREMENT_BY_TRADE` · P2
7 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1768445424 · son DDL 2021-02-23

Başvurular — `Log_DB.dbo._Statistics_Gold_Increment_By_Trade`

- **P2 DIŞ-DB** — Yerel katalogda veritabanı adı bulunamadı. `Log_DB.dbo._Statistics_Gold_Increment_By_Trade` için ortam eşlemesini doğrula.

<a id="o1350152451"></a>
### `dbo._SMC_UPDATE_COLLECTION_BOOK` · İzle
57 satır · SELECT×6 DELETE×3 EXEC×1 · 3 bağımlılık kaydı · ID 1350152451 · son DDL 2021-02-23

Başvurular — `_AddCollectionBook_Item`, `_Char`, `_CharCollectionBook`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1145159225"></a>
### `dbo._STRG_ADD_ALCHEMYSTONE` · P3
44 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1145159225 · son DDL 2021-02-23

Başvurular — `_STRG_ADD_ALCHEMYSTONE_NoTX`

- **P3 İŞLEM** — L27 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o721958194"></a>
### `dbo._STRG_ADD_ALCHEMYSTONE_NoTX` · P3
136 satır · SELECT×2 UPDATE×3 EXEC×2 · 5 bağımlılık kaydı · ID 721958194 · son DDL 2021-02-23

Başvurular — `_InvCOS`, `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

- **P3 OKUMA** — L62 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o713769600"></a>
### `dbo._STRG_ADD_CASH_PACKAGEITEM` · İzle
35 satır · EXEC×1 · 1 bağımlılık kaydı · ID 713769600 · son DDL 2021-02-23

Başvurular — `_STRG_ADD_PACKAGEITEM_CORE`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1177159339"></a>
### `dbo._STRG_ADD_EQUIP_NORMAL` · P3
45 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1177159339 · son DDL 2021-02-23

Başvurular — `_STRG_ADD_EQUIP_NORMAL_NoTX`

- **P3 İŞLEM** — L27 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o673958023"></a>
### `dbo._STRG_ADD_EQUIP_NORMAL_NoTX` · P3
155 satır · SELECT×2 UPDATE×3 EXEC×2 · 5 bağımlılık kaydı · ID 673958023 · son DDL 2021-02-23

Başvurular — `_InvCos`, `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

Yerel statik çağıran / başvuran (1) — `dbo._GoriStack`

- **P3 OKUMA** — L70 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1209159453"></a>
### `dbo._STRG_ADD_EXPENDABLE` · P3
40 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1209159453 · son DDL 2021-02-23

Başvurular — `_STRG_ADD_EXPENDABLE_NoTX`

- **P3 İŞLEM** — L24 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o737958251"></a>
### `dbo._STRG_ADD_EXPENDABLE_NoTX` · P3
151 satır · SELECT×2 UPDATE×3 EXEC×2 · 5 bağımlılık kaydı · ID 737958251 · son DDL 2021-02-23

Başvurular — `_InvCOS`, `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

- **P3 OKUMA** — L70 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1257159624"></a>
### `dbo._STRG_ADD_ITEM_MAGIC` · P3
52 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1257159624 · son DDL 2021-02-23

Başvurular — `_STRG_ADD_ITEM_MAGIC_NoTX`

- **P3 İŞLEM** — L38 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o705958137"></a>
### `dbo._STRG_ADD_ITEM_MAGIC_NoTX` · P3
160 satır · SELECT×2 UPDATE×5 EXEC×2 · 5 bağımlılık kaydı · ID 705958137 · son DDL 2021-02-23

Başvurular — `_InvCOS`, `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

- **P3 OKUMA** — L73 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o534149544"></a>
### `dbo._STRG_ADD_LINKED_STORAGE` · P3
76 satır · SELECT×6 INSERT×1 UPDATE×1 · 6 bağımlılık kaydı · ID 534149544 · son DDL 2021-02-23

Başvurular — `_Inventory`, `_InventoryForLinkedStorage`, `_Items`, `_RefDummySlot`, `_RefObjCommon`, `_RefObjItem`

- **P3 OKUMA** — L53 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L49 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1321159852"></a>
### `dbo._STRG_ADD_PACKAGEITEM` · İzle
38 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1321159852 · son DDL 2021-02-23

Başvurular — `_STRG_ADD_PACKAGEITEM_CORE`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o657957966"></a>
### `dbo._STRG_ADD_PACKAGEITEM_CORE` · P3
655 satır · SELECT×23 INSERT×2 UPDATE×5 DELETE×2 EXEC×12 · 23 bağımlılık kaydı · ID 657957966 · son DDL 2021-02-23

Başvurular — `_Char`, `_CharCos`, `_Find_First_Empty_Slotindex_Inventory`, `_Find_First_Empty_Slotindex_Inventory_Cos`, `_GetNeededSlotCountByBuyPackageItem`, `_GetScrapItemCount`, `_InvCos`, `_Inventory`, `_ItemPool`, `_Items`, `_RefObjChar`, `_RefObjCommon`, `_RefPackageItem`, `_RefPricePolicyOfItem`, `_RefScrapOfPackageItem`, `_ResultOfPackageItemToMappingWithServerSide`, `_STRG_ADD_ALCHEMYSTONE_NoTX`, `_STRG_ADD_EQUIP_NORMAL_NoTX`, `_STRG_ADD_EXPENDABLE_NoTX`, `_STRG_ADD_ITEM_MAGIC_NoTX`, `_STRG_ADD_SPECIALTY_NoTX`, `_STRG_DEL_ITEM`, `_UPDATE_COST`

- **P3 DÖNGÜ** — L171 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L92 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L154 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L152 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1337159909"></a>
### `dbo._STRG_ADD_PACKAGEITEM_WITH_STOCKQUANTITY` · P3
112 satır · SELECT×3 UPDATE×1 EXEC×3 · 6 bağımlılık kaydı · ID 1337159909 · son DDL 2021-02-23

Başvurular — `_GetNeededSlotCountByBuyPackageItem`, `_GetScrapItemCount`, `_RefPackageItem`, `_RefShopGroup`, `_STRG_ADD_PACKAGEITEM_CORE`, `_ShopItemStockQuantity`

- **P3 İŞLEM** — L53 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1353159966"></a>
### `dbo._STRG_ADD_SPECIALTY` · P3
41 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1353159966 · son DDL 2021-02-23

Başvurular — `_STRG_ADD_SPECIALTY_NoTX`

- **P3 İŞLEM** — L25 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1369160023"></a>
### `dbo._STRG_ADD_SPECIALTY_NoTX` · P3
98 satır · SELECT×1 UPDATE×2 EXEC×1 · 3 bağımlılık kaydı · ID 1369160023 · son DDL 2021-02-23

Başvurular — `_InvCOS`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`

- **P3 OKUMA** — L37 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o854150684"></a>
### `dbo._STRG_ALLOC_ITEM_NoTX` · P3
59 satır · SELECT×2 INSERT×2 UPDATE×2 DELETE×1 EXEC×1 · 4 bağımlılık kaydı · ID 854150684 · son DDL 2021-02-23

Başvurular — `_BindingOptionWithItem`, `_GetLatestItemSerial`, `_ItemPool`, `_Items`

Yerel statik çağıran / başvuran (2) — `ItemChest.DeliverPending`, `ItemChest.TakeLive`

- **P3 KİMLİK** — L26 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L45 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1385160080"></a>
### `dbo._STRG_BUY_CASHITEM_EQUIP_NORMAL` · P1
77 satır · SELECT×1 EXEC×3 · 4 bağımlılık kaydı · ID 1385160080 · son DDL 2021-02-23

Başvurular — `SRO_VT_ACCOUNT.DBO._ConsumeSilkByGameServer`, `SRO_VT_ACCOUNT.DBO.sk_silk`, `_STRG_ADD_EQUIP_NORMAL_NoTX`, `_STRG_DEL_ITEM`

- **P1 ÖDEME** — L61 · Sekiz zorunlu parametreden dördü gönderiliyor. Eşya onayı ödemeden önce. Ana rapordaki atomik işlem testini uygula.
- **P3 İŞLEM** — L49 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1401160137"></a>
### `dbo._STRG_BUY_CASHITEM_EXP` · P1
76 satır · SELECT×1 EXEC×3 · 4 bağımlılık kaydı · ID 1401160137 · son DDL 2021-02-23

Başvurular — `SRO_VT_ACCOUNT.DBO._ConsumeSilkByGameServer`, `SRO_VT_ACCOUNT.DBO.sk_silk`, `_STRG_ADD_EXPENDABLE_NoTX`, `_STRG_DEL_ITEM`

- **P1 ÖDEME** — L60 · Sekiz zorunlu parametreden dördü gönderiliyor. Eşya onayı ödemeden önce. Ana rapordaki atomik işlem testini uygula.
- **P3 İŞLEM** — L48 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1646628909"></a>
### `dbo._STRG_CHECKITEM_CANBE_EQUIPED` · P3
139 satır · SELECT×2 · 2 bağımlılık kaydı · ID 1646628909 · son DDL 2021-02-23

Başvurular — `_Items`, `_RefObjCommon`

- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o566149658"></a>
### `dbo._STRG_DEL_ITEM` · P3
83 satır · SELECT×1 UPDATE×1 EXEC×2 · 4 bağımlılık kaydı · ID 566149658 · son DDL 2022-04-24

Başvurular — `_Char`, `_CharCOS`, `_STRG_DEL_ITEM_NoTX`, `_STRG_MINIMAL_CHECK_VALIDITY`

- **P3 İŞLEM** — L39 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o790150456"></a>
### `dbo._STRG_DEL_ITEM_NoTX` · P3
122 satır · SELECT×8 UPDATE×4 DELETE×2 EXEC×2 · 9 bağımlılık kaydı · ID 790150456 · son DDL 2022-04-24

Başvurular — `_DeleteCharCOS_NoTX`, `_InvCOS`, `_Inventory`, `_InventoryForLinkedStorage`, `_ItemPool`, `_Items`, `_RefObjCommon`, `_RentItemInfo`, `_STRG_FREE_ITEM_NoTX`

- **P3 OKUMA** — L97 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1142151710"></a>
### `dbo._STRG_DEL_ITEM_OPENMARKET` · İzle
27 satır · SELECT×1 EXEC×1 · 2 bağımlılık kaydı · ID 1142151710 · son DDL 2021-02-23

Başvurular — `_OpenMarket`, `_STRG_DEL_ITEM_OPENMARKET_NoTX`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1126151653"></a>
### `dbo._STRG_DEL_ITEM_OPENMARKET_NoTX` · P3
93 satır · SELECT×5 UPDATE×2 DELETE×2 EXEC×2 · 8 bağımlılık kaydı · ID 1126151653 · son DDL 2021-02-23

Başvurular — `_BindingOptionWithItem`, `_DeleteCharCOS_NoTX`, `_InventoryForLinkedStorage`, `_ItemPool`, `_Items`, `_OpenMarket`, `_RefObjCommon`, `_STRG_FREE_ITEM_NoTX`

- **P3 OKUMA** — L74 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o849958650"></a>
### `dbo._STRG_FREE_ITEM_NoTX` · P3
28 satır · SELECT×1 UPDATE×2 · 2 bağımlılık kaydı · ID 849958650 · son DDL 2021-02-23

Başvurular — `_ItemPool`, `_Items`

- **P3 OKUMA** — L21 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o822150570"></a>
### `dbo._STRG_MERGE_ITEM` · P3
155 satır · SELECT×9 UPDATE×6 DELETE×1 EXEC×1 · 7 bağımlılık kaydı · ID 822150570 · son DDL 2021-02-23

Başvurular — `_Chest`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_Items`, `_RentItemInfo`, `_STRG_FREE_ITEM_NoTX`

- **P3 OKUMA** — L125 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L83 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o689958080"></a>
### `dbo._STRG_MINIMAL_CHECK_VALIDITY` · İzle
114 satır · DML işareti yok · 0 bağımlılık kaydı · ID 689958080 · son DDL 2011-01-17

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o582149715"></a>
### `dbo._STRG_MOVE_ITEM` · P3
335 satır · SELECT×17 UPDATE×17 EXEC×2 · 9 bağımlılık kaydı · ID 582149715 · son DDL 2022-04-24

Başvurular — `_Chest`, `_GuildChest`, `_ITEMS`, `_InvCOS`, `_Inventory`, `_InventoryForAvatar`, `_InventoryForLinkedStorage`, `_STRG_CHECKITEM_CANBE_EQUIPED`, `_STRG_FREE_ITEM_NoTX`

- **P3 İŞLEM** — L173 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o492893173"></a>
### `dbo._STRG_MOVEITEM_NEW` · P3
232 satır · SELECT×11 UPDATE×11 EXEC×2 · 8 bağımlılık kaydı · ID 492893173 · son DDL 2021-02-23

Başvurular — `_Chest`, `_GuildChest`, `_ITEMS`, `_InvCOS`, `_Inventory`, `_InventoryForAvatar`, `_STRG_CHECKITEM_CANBE_EQUIPED`, `_STRG_FREE_ITEM_NoTX`

- **P3 İŞLEM** — L133 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1758629308"></a>
### `dbo._STRG_MOVEITEM_P2P` · P3
76 satır · SELECT×6 UPDATE×3 · 3 bağımlılık kaydı · ID 1758629308 · son DDL 2021-02-23

Başvurular — `_Char`, `_Inventory`, `_Items`

- **P3 İŞLEM** — L42 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o649769372"></a>
### `dbo._STRG_MOVEITEM_PC_PET` · P3
79 satır · SELECT×6 UPDATE×3 · 5 bağımlılık kaydı · ID 649769372 · son DDL 2021-02-23

Başvurular — `_Char`, `_CharCOS`, `_InvCOS`, `_Inventory`, `_Items`

- **P3 İŞLEM** — L44 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o665769429"></a>
### `dbo._STRG_MOVEITEM_PET_PC` · P3
79 satır · SELECT×6 UPDATE×3 · 5 bağımlılık kaydı · ID 665769429 · son DDL 2021-02-23

Başvurular — `_Char`, `_CharCOS`, `_InvCOS`, `_Inventory`, `_Items`

- **P3 İŞLEM** — L45 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1880393768"></a>
### `dbo._STRG_MUTATE_ITEM` · P3
100 satır · SELECT×1 UPDATE×4 · 2 bağımlılık kaydı · ID 1880393768 · son DDL 2021-02-23

Başvurular — `_Inventory`, `_Items`

- **P3 OKUMA** — L39 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1433160251"></a>
### `dbo._STRG_RESTORE_SOLDITEM_ALCHEMYSTONE` · P3
53 satır · UPDATE×1 EXEC×1 · 2 bağımlılık kaydı · ID 1433160251 · son DDL 2021-02-23

Başvurular — `_Char`, `_STRG_ADD_ALCHEMYSTONE_NoTX`

- **P3 İŞLEM** — L20 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o817958536"></a>
### `dbo._STRG_RESTORE_SOLDITEM_EQUIP_NORMAL` · P3
84 satır · UPDATE×2 EXEC×1 · 3 bağımlılık kaydı · ID 817958536 · son DDL 2021-02-23

Başvurular — `_BindingOptionWithItem`, `_Char`, `_STRG_ADD_EQUIP_NORMAL_NoTX`

- **P3 İŞLEM** — L28 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1465160365"></a>
### `dbo._STRG_RESTORE_SOLDITEM_EXPENDABLE` · P3
50 satır · UPDATE×1 EXEC×1 · 2 bağımlılık kaydı · ID 1465160365 · son DDL 2021-02-23

Başvurular — `_Char`, `_STRG_ADD_EXPENDABLE_NoTX`

- **P3 İŞLEM** — L20 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o833958593"></a>
### `dbo._STRG_RESTORE_SOLDITEM_ITEM_MAGIC` · P3
99 satır · UPDATE×2 EXEC×1 · 3 bağımlılık kaydı · ID 833958593 · son DDL 2021-02-23

Başvurular — `_BindingOptionWithItem`, `_Char`, `_STRG_ADD_ITEM_MAGIC_NoTX`

- **P3 İŞLEM** — L42 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1806629479"></a>
### `dbo._STRG_SPLIT_ITEM` · P3
118 satır · SELECT×3 UPDATE×3 EXEC×1 · 3 bağımlılık kaydı · ID 1806629479 · son DDL 2021-02-23

Başvurular — `_Inventory`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`

- **P3 OKUMA** — L53 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L75 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o598149772"></a>
### `dbo._STRG_SPLIT_ITEM_BETWEEN_STORAGE` · P3
121 satır · SELECT×3 UPDATE×3 EXEC×1 · 4 bağımlılık kaydı · ID 598149772 · son DDL 2021-02-23

Başvurular — `_Inventory`, `_InventoryForLinkedStorage`, `_Items`, `_STRG_ALLOC_ITEM_NoTX`

- **P3 OKUMA** — L51 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L73 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1822629536"></a>
### `dbo._STRG_SWAP_ITEM` · P3
194 satır · SELECT×10 UPDATE×10 EXEC×2 · 6 bağımlılık kaydı · ID 1822629536 · son DDL 2021-02-23

Başvurular — `_Chest`, `_GuildChest`, `_ITEMS`, `_InvCOS`, `_Inventory`, `_STRG_CHECKITEM_CANBE_EQUIPED`

- **P3 İŞLEM** — L98 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o263306"></a>
### `dbo._TRAINING_CAMP_ADDMEMBER` · P3
50 satır · SELECT×3 DELETE×1 EXEC×1 · 4 bağımlılık kaydı · ID 263306 · son DDL 2021-02-23

Başvurular — `_TrainingCamp`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`, `_TrainingCamp_FnAddMember`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L21 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2131746897"></a>
### `dbo._TRAINING_CAMP_CREATE` · P3
57 satır · SELECT×2 INSERT×1 DELETE×1 EXEC×1 · 4 bağımlılık kaydı · ID 2131746897 · son DDL 2021-02-23

Başvurular — `_TrainingCamp`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`, `_TrainingCamp_FnAddMember`

- **P3 KİMLİK** — L35 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L16 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o48263477"></a>
### `dbo._TRAINING_CAMP_DELCAMP` · P3
58 satır · SELECT×3 INSERT×1 DELETE×3 · 4 bağımlılık kaydı · ID 48263477 · son DDL 2021-02-23

Başvurular — `_TrainingCamp`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L20 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o16263363"></a>
### `dbo._TRAINING_CAMP_DELMEMBER` · P3
81 satır · SELECT×3 INSERT×1 DELETE×2 · 4 bağımlılık kaydı · ID 16263363 · son DDL 2021-02-23

Başvurular — `_TrainingCamp`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L21 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o32263420"></a>
### `dbo._TRAINING_CAMP_MEMBER_GRADUATE` · P3
126 satır · SELECT×4 INSERT×1 UPDATE×4 DELETE×2 · 4 bağımlılık kaydı · ID 32263420 · son DDL 2021-02-23

Başvurular — `_TrainingCamp`, `_TrainingCampBuffStatus`, `_TrainingCampMember`, `_TrainingCampSubMentorHonorPoint`

- **P3 OKUMA** — L9 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L21 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o64263534"></a>
### `dbo._TRAINING_CAMP_REFRESHMEMBERSTATUS` · İzle
34 satır · UPDATE×2 · 1 bağımlılık kaydı · ID 64263534 · son DDL 2021-02-23

Başvurular — `_TrainingCampMember`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o160263876"></a>
### `dbo._TRAINING_CAMP_STARTUP_HONOR_UPDATE_NEEDED` · İzle
21 satır · SELECT×2 · 1 bağımlılık kaydı · ID 160263876 · son DDL 2021-02-23

Başvurular — `_TrainingCampHonorRankUpdateDate`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o80263591"></a>
### `dbo._TRAINING_CAMP_UPDATEHONORRANK` · P3
108 satır · SELECT×2 INSERT×1 UPDATE×5 · 3 bağımlılık kaydı · ID 80263591 · son DDL 2021-02-23

Başvurular — `_TrainingCamp`, `_TrainingCampHonorRank`, `_TrainingCampHonorRankUpdateDate`

- **P3 DÖNGÜ** — L42 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L16 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L15 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.
- **P3 İŞLEM** — L13 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2115746840"></a>
### `dbo._TrainingCamp_FnAddMember` · P3
162 satır · SELECT×10 INSERT×4 · 4 bağımlılık kaydı · ID 2115746840 · son DDL 2021-02-23

Başvurular — `_Char`, `_RefDummySlot`, `_TrainingCampBuffStatus`, `_TrainingCampMember`

- **P3 OKUMA** — L18 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o368264617"></a>
### `dbo._TrainingCampRanking` · İzle
10 satır · SELECT×1 · 2 bağımlılık kaydı · ID 368264617 · son DDL 2021-02-23

Başvurular — `_TrainingCampHonorRank`, `_TrainingCampMember`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o201767776"></a>
### `dbo._UPDATE_CHAR_GOLD_FOR_GUILDCHEST` · P3
22 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 201767776 · son DDL 2021-02-23

Başvurular — `_Char`

- **P3 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o753958308"></a>
### `dbo._UPDATE_COST` · İzle
262 satır · SELECT×4 INSERT×5 UPDATE×3 EXEC×1 · 9 bağımlılık kaydı · ID 753958308 · son DDL 2021-02-23

Başvurular — `SRO_VT_ACCOUNT.DBO._ConsumeSilkByGameServer`, `_Char`, `_CharCOS`, `_Guild`, `_GuildMember`, `_ResultOfPackageItemToMappingWithServerSide`, `_TrainingCampMember`, `_User`, `dbo._RefPackageItem`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o185767719"></a>
### `dbo._UPDATE_GUILD_N_CHAR_GOLD` · P3
30 satır · UPDATE×2 · 2 bağımlılık kaydı · ID 185767719 · son DDL 2021-02-23

Başvurular — `_Char`, `_Guild`

- **P3 İŞLEM** — L14 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1838629593"></a>
### `dbo._UPDATE_USER_N_CHAR_GOLD` · P3
30 satır · UPDATE×2 · 2 bağımlılık kaydı · ID 1838629593 · son DDL 2021-02-23

Başvurular — `_AccountJID`, `_Char`

- **P3 İŞLEM** — L13 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o977959106"></a>
### `dbo._UpdateAssociationReputation` · P3
46 satır · UPDATE×4 · 1 bağımlılık kaydı · ID 977959106 · son DDL 2021-02-23

Başvurular — `_AssociationReputation`

- **P3 İŞLEM** — L9 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1126659457"></a>
### `dbo._UpdateServerEvent` · P3
24 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1126659457 · son DDL 2021-02-23

Başvurular — `_ServerEvent`

- **P3 YILDIZ** — L11 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1174659628"></a>
### `dbo._UpdateServerEventReward` · P3
20 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 1174659628 · son DDL 2021-02-23

Başvurular — `_ServerEventReward`

- **P3 YILDIZ** — L10 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o119983804"></a>
### `dbo._UpdateSiegeFortressTaxRatio` · P3
23 satır · SELECT×1 UPDATE×1 EXEC×1 · 3 bağımlılık kaydı · ID 119983804 · son DDL 2021-02-23

Başvurular — `SRO_VT_ACCOUNT.dbo._UpdateSiegeFortressTaxRatio`, `_RefSiegeFortress`, `_SiegeFortress`

- **P3 OKUMA** — L18 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1854629650"></a>
### `dbo._UpdateSkillMastery` · P3
8 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1854629650 · son DDL 2021-02-23

Başvurular — `Tab_CharSkillMastery`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

<a id="o1908618288"></a>
### `dbo._UpdateTriangleJobWeekly` · P3
291 satır · SELECT×26 INSERT×6 UPDATE×7 DELETE×6 · 10 bağımlılık kaydı · ID 1908618288 · son DDL 2021-02-23

Başvurular — `Tab_RefRanking_HunterActivity`, `Tab_RefRanking_HunterContribution`, `Tab_RefRanking_RobberActivity`, `Tab_RefRanking_RobberContribution`, `Tab_RefRanking_TraderActivity`, `Tab_RefRanking_TraderContribution`, `_Char`, `_CharTrijob`, `_RefObjCommon`, `_TrijobRewards`

- **P3 DÖNGÜ** — L43 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L30 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İMLEÇ** — L38 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1832445652"></a>
### `dbo._UpdateTrijobRanking4Web` · P3
99 satır · SELECT×13 INSERT×8 UPDATE×3 DELETE×1 EXEC×2 · 12 bağımlılık kaydı · ID 1832445652 · son DDL 2021-02-23

Başvurular — `SRO_VT_ACCOUNT.dbo._UpdateTrijobRankingStatus`, `SRO_VT_ACCOUNT.dbo.__TrijobRanking__`, `Tab_RefRanking_HunterActivity`, `Tab_RefRanking_HunterContribution`, `Tab_RefRanking_RobberActivity`, `Tab_RefRanking_RobberContribution`, `Tab_RefRanking_TraderActivity`, `Tab_RefRanking_TraderContribution`, `_Char`, `_CharNickNameList`, `_RefObjCommon`, `_TrijobRanking4WEB`

- **P3 DÖNGÜ** — L48 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L44 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L87 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L43 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1318152337"></a>
### `dbo.CompansateItemSellingPriceByRefItemID` · P3
171 satır · SELECT×24 INSERT×9 UPDATE×6 EXEC×1 · 10 bağımlılık kaydı · ID 1318152337 · son DDL 2021-02-23

Başvurular — `_AccountJID`, `_Char`, `_Guild`, `_InvCOS`, `_Inventory`, `_RefObjCommon`, `_SEEK_N_DESTROY_ITEM`, `_chest`, `_guildchest`, `_items`

- **P3 DÖNGÜ** — L49 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 YILDIZ** — L25 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1048442859"></a>
### `dbo.DeleteDuplicatedItem` · P3
230 satır · SELECT×10 UPDATE×16 DELETE×20 · 6 bağımlılık kaydı · ID 1048442859 · son DDL 2021-02-23

Başvurular — `_Chest`, `_GuildChest`, `_InvCOS`, `_Inventory`, `_ItemPool`, `_Items`

- **P3 DÖNGÜ** — L16 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L9 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2033494373"></a>
### `dbo.Find_Charname` · P3
7 satır · SELECT×1 · 2 bağımlılık kaydı · ID 2033494373 · son DDL 2021-02-23

Başvurular — `SR_ShardCharNames`, `TB_Net2e`

- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o2049494430"></a>
### `dbo.Find_ItemChest` · P3
5 satır · SELECT×1 · 6 bağımlılık kaydı · ID 2049494430 · son DDL 2021-02-23

Başvurular — `_AccountJID`, `_Char`, `_Chest`, `_Items`, `_RefObjCommon`, `_User`

- **P3 OKUMA** — L5 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L5 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o2065494487"></a>
### `dbo.haipao` · P3
12 satır · SELECT×1 · 5 bağımlılık kaydı · ID 2065494487 · son DDL 2021-02-23

Başvurular — `_Char`, `_Chest`, `_Items`, `_RefObjCommon`, `_User`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o955918527"></a>
### `dbo.InitializeShardDB` · P3
43 satır · UPDATE×1 DELETE×6 EXEC×1 · 25 bağımlılık kaydı · ID 955918527 · son DDL 2021-02-23

Başvurular — `_AccountJID`, `_AlliedClans`, `_Char`, `_CharCOS`, `_CharNameList`, `_CharQuest`, `_CharSkill`, `_CharSkillMastery`, `_Chest`, `_ClientConfig`, `_DeletedChar`, `_Friend`, `_Guild`, `_GuildChest`, `_GuildMember`, `_GuildWar`, `_InvCOS`, `_Inventory`, `_ItemPool`, `_Items`, `_LinkRefRegions`, `_Memo`, `_StaticAvatar`, `_TimedJob`, `_User`

- **P3 SATIR** — L5 · Tam boşaltma yolunun çalışma ortamını ve yetki sınırını kontrol et.

<a id="o2017494316"></a>
### `dbo.ItemOnChar_TNET` · P3
31 satır · SELECT×3 · 4 bağımlılık kaydı · ID 2017494316 · son DDL 2021-02-23

Başvurular — `_Inventory`, `_Items`, `_RefObjCommon`, `_char`

- **P3 OKUMA** — L10 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o845558396"></a>
### `dbo.pg_ChangePassL1` · P2
29 satır · SELECT×1 UPDATE×2 · 2 bağımlılık kaydı · ID 845558396 · son DDL 2021-02-23

Başvurular — `TB_Net2E`, `TB_User`

- **P2 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L12 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o861558453"></a>
### `dbo.pg_ChangePassL2` · P2
26 satır · SELECT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 861558453 · son DDL 2021-02-23

Başvurular — `TB_Net2E`, `TB_User`

- **P2 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L12 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1870629707"></a>
### `dbo.SP_DeleteRefHive` · P2
24 satır · SELECT×4 DELETE×1 · 2 bağımlılık kaydı · ID 1870629707 · son DDL 2021-02-23

Başvurular — `Tab_RefHive`, `Tab_RefNest`

- **P2 İŞLEM** — L19 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1886629764"></a>
### `dbo.SP_DeleteRefNest` · P2
16 satır · SELECT×2 DELETE×1 · 1 bağımlılık kaydı · ID 1886629764 · son DDL 2021-02-23

Başvurular — `Tab_RefNest`

- **P2 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1902629821"></a>
### `dbo.SP_DeleteRefTactics` · P2
18 satır · SELECT×2 DELETE×1 · 1 bağımlılık kaydı · ID 1902629821 · son DDL 2021-02-23

Başvurular — `Tab_RefTactics`

- **P2 İŞLEM** — L13 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1918629878"></a>
### `dbo.SP_InsertRefClimate` · İzle
23 satır · SELECT×2 INSERT×1 · 1 bağımlılık kaydı · ID 1918629878 · son DDL 2021-02-23

Başvurular — `_RefClimate`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1934629935"></a>
### `dbo.SP_InsertRefHive` · P2
25 satır · SELECT×2 INSERT×1 · 1 bağımlılık kaydı · ID 1934629935 · son DDL 2021-02-23

Başvurular — `Tab_RefHive`

- **P2 SQL213** — L15 · `Column name or number of supplied values does not match table definition.` INSERT hedef sütunlarını açıkça yaz, değer sayısı ve türlerini kontrol et.
- **P3 KİMLİK** — L23 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L13 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1950629992"></a>
### `dbo.SP_InsertRefNest` · P2
65 satır · SELECT×9 INSERT×1 · 4 bağımlılık kaydı · ID 1950629992 · son DDL 2021-02-23

Başvurular — `Tab_RefHive`, `Tab_RefNest`, `Tab_RefTactics`, `_RefRegion`

- **P2 SQL213** — L55 · `Column name or number of supplied values does not match table definition.` INSERT hedef sütunlarını açıkça yaz, değer sayısı ve türlerini kontrol et.
- **P3 KİMLİK** — L63 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L45 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1966630049"></a>
### `dbo.SP_InsertRefTactics` · P3
160 satır · SELECT×9 INSERT×1 EXEC×1 · 3 bağımlılık kaydı · ID 1966630049 · son DDL 2021-02-23

Başvurular — `Tab_RefTactics`, `_FindRefObjCommonID`, `_RefObjCommon`

- **P3 İŞLEM** — L58 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1982630106"></a>
### `dbo.SP_RefSpawnToolLogin` · İzle
19 satır · SELECT×3 UPDATE×1 · 1 bağımlılık kaydı · ID 1982630106 · son DDL 2021-02-23

Başvurular — `Tab_DBSafe_CheckState`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1998630163"></a>
### `dbo.SP_RefSpawnToolLogOff` · İzle
21 satır · SELECT×3 UPDATE×1 · 1 bağımlılık kaydı · ID 1998630163 · son DDL 2021-02-23

Başvurular — `Tab_DBSafe_CheckState`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2014630220"></a>
### `dbo.SP_UpdateRefHive` · İzle
24 satır · SELECT×2 UPDATE×1 · 1 bağımlılık kaydı · ID 2014630220 · son DDL 2021-02-23

Başvurular — `Tab_RefHive`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2030630277"></a>
### `dbo.SP_UpdateRefNest` · İzle
55 satır · SELECT×7 UPDATE×1 · 3 bağımlılık kaydı · ID 2030630277 · son DDL 2021-02-23

Başvurular — `Tab_RefHive`, `Tab_RefNest`, `_RefRegion`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2046630334"></a>
### `dbo.SP_UpdateRefTactics` · P3
142 satır · SELECT×7 INSERT×1 DELETE×1 EXEC×1 · 3 bağımlılık kaydı · ID 2046630334 · son DDL 2021-02-23

Başvurular — `Tab_RefTactics`, `_FindRefObjCommonID`, `_RefObjCommon`

- **P3 İŞLEM** — L92 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2001494259"></a>
### `dbo.TimItemChest_TNET` · P3
112 satır · SELECT×6 INSERT×2 · 6 bağımlılık kaydı · ID 2001494259 · son DDL 2021-02-23

Başvurular — `_AccountJID`, `_Char`, `_Chest`, `_Items`, `_RefObjCommon`, `_User`

- **P3 DÖNGÜ** — L92 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L111 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L81 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2029822889"></a>
### `ItemChest.DeliverPending` · P3
54 satır · SELECT×3 UPDATE×3 EXEC×2 · 8 bağımlılık kaydı · ID 2029822889 · son DDL 2026-12-14

Başvurular — `ItemChest.Entry`, `dbo._Char`, `dbo._Inventory`, `dbo._Items`, `dbo._RefObjCommon`, `dbo._RefObjItem`, `dbo._STRG_ALLOC_ITEM_NoTX`, `dbo._User`

- **P3 DÖNGÜ** — L16 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o1997822775"></a>
### `ItemChest.Deposit` · İzle
83 satır · SELECT×12 INSERT×3 EXEC×2 · 8 bağımlılık kaydı · ID 1997822775 · son DDL 2026-12-14

Başvurular — `ItemChest.Entry`, `ItemChest.Purchase`, `SRO_VT_ACCOUNT.dbo._ConsumeSilkByGameServer`, `SRO_VT_ACCOUNT.dbo.sk_silk`, `dbo._RefObjCommon`, `dbo._RefObjItem`, `dbo._User`, `n.value`

L63–79 · Sipariş ve teslim satırlarıyla ödeme aynı işlemde. Sekiz parametre gönderiliyor. Hata yolunda ROLLBACK mevcut.

Yerel statik çağıran / başvuran (2) — `ItemChest.GrantReward`, `ItemChest.RollBook`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2141823288"></a>
### `ItemChest.Gift` · P3
30 satır · SELECT×5 INSERT×3 UPDATE×1 EXEC×1 · 5 bağımlılık kaydı · ID 2141823288 · son DDL 2026-12-14

Başvurular — `ItemChest.GiftBatch`, `ItemChest.GrantReward`, `dbo._Char`, `dbo._User`, `n.value`

- **P3 DÖNGÜ** — L19 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 İMLEÇ** — L16 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2061823003"></a>
### `ItemChest.GrantReward` · İzle
30 satır · SELECT×3 UPDATE×1 EXEC×1 · 4 bağımlılık kaydı · ID 2061823003 · son DDL 2026-12-14

Başvurular — `ItemChest.Deposit`, `ItemChest.Purchase`, `dbo._RefObjCommon`, `dbo._RefObjItem`

Yerel statik çağıran / başvuran (1) — `ItemChest.Gift`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2045822946"></a>
### `ItemChest.RequestAll` · İzle
12 satır · SELECT×2 UPDATE×1 · 2 bağımlılık kaydı · ID 2045822946 · son DDL 2026-12-14

Başvurular — `ItemChest.Entry`, `dbo._User`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2013822832"></a>
### `ItemChest.RequestClaim` · İzle
11 satır · SELECT×2 UPDATE×1 · 2 bağımlılık kaydı · ID 2013822832 · son DDL 2026-12-14

Başvurular — `ItemChest.Entry`, `dbo._User`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o170340267"></a>
### `ItemChest.RollBook` · P3
62 satır · SELECT×13 INSERT×3 EXEC×2 · 7 bağımlılık kaydı · ID 170340267 · son DDL 2026-12-14

Başvurular — `ItemChest.Attendance`, `ItemChest.Deposit`, `ItemChest.RollClaim`, `ItemChest.RollReward`, `dbo._RefObjCommon`, `dbo._RefObjItem`, `dbo._User`

- **P3 YILDIZ** — L55 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o186340324"></a>
### `ItemChest.TakeLive` · P3
66 satır · SELECT×8 INSERT×1 UPDATE×5 EXEC×2 · 8 bağımlılık kaydı · ID 186340324 · son DDL 2026-12-14

Başvurular — `ItemChest.Entry`, `dbo._Char`, `dbo._Inventory`, `dbo._Items`, `dbo._RefObjCommon`, `dbo._RefObjItem`, `dbo._STRG_ALLOC_ITEM_NoTX`, `dbo._User`

Hesap kilidi, karakter sahipliği ve ReceivedAt filtresi mevcut. İki istemciyle aynı ödülü tekrar isteme testi gerekli.

- **P3 DÖNGÜ** — L41 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o1570469019"></a>
### `nhatnh._InsertRefItem_Nhat_Test` · P3
344 satır · SELECT×3 INSERT×1 UPDATE×1 EXEC×2 · 4 bağımlılık kaydı · ID 1570469019 · son DDL 2021-02-23

Başvurular — `_FindRefObjCommonID`, `_InsertRefObjCommon`, `_RefObjCommon`, `_RefObjItem`

- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.
- **P3 KİMLİK** — L313 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 İŞLEM** — L167 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o588893515"></a>
### `nhatnh._STRG_BUY_CASHITEM_EQUIP_NORMAL_NHAT` · P3
66 satır · EXEC×1 · 1 bağımlılık kaydı · ID 588893515 · son DDL 2021-02-23

Başvurular — `_STRG_ADD_EQUIP_NORMAL_NoTX`

- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.
- **P3 İŞLEM** — L44 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1538468905"></a>
### `nhatnh._STRG_BUY_CASHITEM_EXP_NHAT` · P3
70 satır · EXEC×1 · 1 bağımlılık kaydı · ID 1538468905 · son DDL 2021-02-23

Başvurular — `_STRG_ADD_EXPENDABLE_NoTX`

- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.
- **P3 İŞLEM** — L48 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1554468962"></a>
### `nhatnh.NHAT_TEST` · P3
10 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1554468962 · son DDL 2021-02-23

Başvurular — `_Inventory`

- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.

<a id="o628561673"></a>
### `nhatnh.SP_Test` · P3
3 satır · SELECT×1 · 1 bağımlılık kaydı · ID 628561673 · son DDL 2021-02-23

Başvurular — `_Inventory`

- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.

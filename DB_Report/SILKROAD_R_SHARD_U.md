# SILKROAD_R_SHARD · Tablo incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o315252278"></a>
### `dbo.20100329_BUYBUGUSER2_E12G` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 315252278 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o299252221"></a>
### `dbo.20100329_BUYBUGUSER_LOG_E12G` · P3
0 satır · 0 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 299252221 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1068634950"></a>
### `dbo.__GoldTrace` · P3
0 satır · 0 KiB · 12 sütun · PK idx · 2 indeks · 0 FK · 0 CHECK · ID 1068634950 · son DDL 2023-04-06

İndeksler — `PK____GoldTr__DC501A7814B773E5` (idx) UQ O/Y ?/? / `IX___GoldTrace_dEventTime` (dEventTime) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo.__GetGoldTraceOffset`, `dbo.__GoldTracePerMin`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1100635064"></a>
### `dbo.__Statistics_AbnormalChar` · P3
0 satır · 0 KiB · 9 sütun · PK nIdx · 2 indeks · 0 FK · 0 CHECK · ID 1100635064 · son DDL 2023-04-06

İndeksler — `PK____Statis__2EF602B2A13987E2` (nIdx) UQ O/Y ?/? / `IX___Statistics_AbnormalChar_dEventTime` (dEventTime) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._Query_Statistics_AbnormalChar`, `dbo._WeeklyStatistics`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1132635178"></a>
### `dbo.__Statistics_CharLastLogout` · P3
0 satır · 0 KiB · 10 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1132635178 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._QueryStatics_CharLastLogout`, `dbo._WeeklyStatistics_CharLastLogout`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1148635235"></a>
### `dbo.__Statistics_Gacha` · P3
0 satır · 0 KiB · 5 sütun · PK nIdx · 1 indeks · 0 FK · 0 CHECK · ID 1148635235 · son DDL 2023-04-06

İndeksler — `PK____Statis__2EF602B2FD412DF8` (nIdx) UQ O/Y ?/?

Yerel statik çağıran / başvuran (7) — `dbo._Query_Statistics_Gacha`, `dbo._Query_Statistics_Gacha_AllShard`, `dbo._Query_Statistics_Gacha_AllShard_Channeling`, `dbo._Query_Statistics_Gacha_WithChanneling`, `dbo._WeeklyStatistics`, `dbo._WeeklyStatistics_Gacha`, `dbo._WeeklyStatistics_GachaWithChanneling`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1180635349"></a>
### `dbo.__Statistics_ItemsAboveOpt8` · P3
0 satır · 0 KiB · 6 sütun · PK nIdx · 2 indeks · 0 FK · 0 CHECK · ID 1180635349 · son DDL 2023-04-06

İndeksler — `PK____Statistics_Ite__738E10B1` (nIdx) UQ O/Y ?/? / `IX___Statistics_ItemsAboveOpt8_dEventTime` (dEventTime) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._Query_Statistics_ItemsAboveOpt8`, `dbo._WeeklyStatistics`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1212635463"></a>
### `dbo.__Statistics_ItemsCountInMall` · P3
0 satır · 0 KiB · 4 sütun · PK nIdx · 2 indeks · 0 FK · 0 CHECK · ID 1212635463 · son DDL 2023-04-06

İndeksler — `PK____Statistics_Ite__748234EA` (nIdx) UQ O/Y ?/? / `IX___Statistics_ItemsCountInMall_dEventTime` (dEventTime) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._Query_Statistics_ItemsCountInMall`, `dbo._WeeklyStatistics`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1244635577"></a>
### `dbo.__Statistics_ItemsGradeOptLevelRare` · P3
0 satır · 0 KiB · 5 sütun · PK nIdx · 2 indeks · 0 FK · 0 CHECK · ID 1244635577 · son DDL 2023-04-06

İndeksler — `PK____Statistics_Ite__75765923` (nIdx) UQ O/Y ?/? / `IX___Statistics_ItemsGradeOptLevelRare_dEventTime` (dEventTime) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._Query_Statistics_ItemsGradeOptLevelRare`, `dbo._WeeklyStatistics`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1276635691"></a>
### `dbo.__Statistics_ItemsGradeOptLvRareMagOpt` · P3
0 satır · 0 KiB · 7 sütun · PK nIdx · 2 indeks · 0 FK · 0 CHECK · ID 1276635691 · son DDL 2023-04-06

İndeksler — `pk_nidx` (nIdx) UQ O/Y ?/? / `IX__Statistics_ItemsGradeOptLvRareMagOpt_dEventITime` (dEventTime) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._WeeklyStatistics_ItemsGradeOptLvRareMagOpt`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1308635805"></a>
### `dbo.__Statistics_ItemsOptLevel` · P3
0 satır · 0 KiB · 5 sütun · PK nIdx · 2 indeks · 0 FK · 0 CHECK · ID 1308635805 · son DDL 2023-04-06

İndeksler — `PK____Statistics_Ite__775EA195` (nIdx) UQ O/Y ?/? / `IX___Statistics_ItemsOptLevel_dEventTime` (dEventTime) O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._Query_Statistics_ItemsOptLevel_Normal`, `dbo._Query_Statistics_ItemsOptLevel_Rare`, `dbo._WeeklyStatistics`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1340635919"></a>
### `dbo.__Statistics_PerformanceLog` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1340635919 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._WeeklyStatistics`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1356635976"></a>
### `dbo.__Statistics_PetCount` · P3
0 satır · 0 KiB · 4 sütun · PK nIdx · 2 indeks · 0 FK · 0 CHECK · ID 1356635976 · son DDL 2023-04-06

İndeksler — `PK____Statistics_Pet__7852C5CE` (nIdx) UQ O/Y ?/? / `IX___Statistics_PetCount_dEventTime` (dEventTime) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._Query_Statistics_PetCount`, `dbo._WeeklyStatistics`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1388636090"></a>
### `dbo.__Statistics_RentItem` · P3
0 satır · 0 KiB · 5 sütun · PK nIdx · 1 indeks · 0 FK · 0 CHECK · ID 1388636090 · son DDL 2023-04-06

İndeksler — `PK____Statis__2EF602B2A9EEDB72` (nIdx) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._Query_Statistics_RentItem`, `dbo._WeeklyStatistics`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1420636204"></a>
### `dbo.__Statistics_SystemExchageCoupon` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1420636204 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._Query_Statistics_SystemExchageCoupon`, `dbo._WeeklyStatistics_SystemItemExchange`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1436636261"></a>
### `dbo.__StatisticsGachaByChanneling` · P3
0 satır · 0 KiB · 6 sütun · PK nIdx · 1 indeks · 0 FK · 0 CHECK · ID 1436636261 · son DDL 2023-04-06

İndeksler — `PK____Statis__2EF602B2A363A8BB` (nIdx) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._Query_Statistics_Gacha_AllShard_Channeling`, `dbo._Query_Statistics_Gacha_WithChanneling`, `dbo._WeeklyStatistics_GachaWithChanneling`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1468636375"></a>
### `dbo.__TRACE_ITEM` · P3
0 satır · 0 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1468636375 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo.__TraceRareItem`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1484636432"></a>
### `dbo._AccountJID` · P3
0 satır · 32 KiB · 4 sütun · PK AccountID,ServiceCompany · 2 indeks · 0 FK · 0 CHECK · ID 1484636432 · son DDL 2023-04-06

İndeksler — `PK__AccountJID` (AccountID, ServiceCompany) UQ O/Y ?/? / `IX__AccountJID` (JID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (36) — `dbo._ADD_BADGE_ITEM_CHEST_CT_FORTRESS_OCCUPY_GUILDMEMBER`, `dbo._ADD_ITEM_EXTERN_CHEST`, `dbo._ADD_ITEM_EXTERN_CHEST_FGT2`, `dbo._ADD_ITEM_EXTERN_CHEST_FGT_TEMP`, `dbo._AddNewUser`, `dbo._AddNewUser_Channel`, `dbo._AddNewUser_FGT2`, `dbo._AddNewUser_FGT_TEMP`, `dbo._AddPremiumItemToChest`, `dbo._BuildAccountDataDup`, `dbo._CalcServerGoldStatistics`, `dbo._EditGMChar`, `dbo._GET_USER_GOLD`, `dbo._GetChestItem`, `dbo._GoldTracePerMin`, `dbo._InsertEntryTicketWinnerList`, `dbo._MakeupGMChar`, `dbo._QueryStatics_GoldAmount`, `dbo._QueryStatics_UserGoldRanking`, `dbo._QueryUserCharByCharName`, `dbo._QueryUserCharByJID`, `dbo._QueryUserCharByNickName`, `dbo._QueryUserCharByUserID`, `dbo._QueryUserTradeConflictJob`, `dbo._RIGID_ADD_GOLD_BY_CHARNAME`, `dbo._RankRefresh`, `dbo._ReportGoldAmount`, `dbo._SEEK_N_DESTROY_ITEM_N_PAY_GOLD`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._SMC_EDIT_USERGOLD`, `dbo._SilkItemRepair_Exp_N_Pet_For_Global`, `dbo._UPDATE_USER_N_CHAR_GOLD`, `dbo._UpdateCharJobLevelOverCharacter`, `dbo._UpdateUserFestivalScore`, `dbo._WeeklyStatistics`, `dbo.__GoldTracePerMin`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1516636546"></a>
### `dbo._Achievement` · P3
0 satır · 48 KiB · 4 sütun · PK ID · 2 indeks · 1 FK · 0 CHECK · ID 1516636546 · son DDL 2023-04-06

İndeksler — `PK__Achievement_ID` (ID) UQ O/Y ?/? / `IX__Achievement_CharID_RefAchievementID` (CharID, RefAchievementID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (10) — `dbo._Achievement_AddNewChar`, `dbo._Achievement_CharLevelUP`, `dbo._Achievement_Impossible`, `dbo._Achievement_InsertData`, `dbo._Achievement_LoadAchievement`, `dbo._Achievement_ManageAchievement`, `dbo._Achievement_PlayingData`, `dbo._Achievement_UnregisterTradeConflictJob`, `dbo._Achievement_UnregisterTradeConflictJob_DEC19`, `dbo._DeleteCharPermanently_NoTX`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1548636660"></a>
### `dbo._AchievementCondition` · P3
0 satır · 0 KiB · 5 sütun · PK ID · 3 indeks · 2 FK · 0 CHECK · ID 1548636660 · son DDL 2023-04-06

İndeksler — `PK__AchievementCondition_ID` (ID) UQ O/Y ?/? / `IX__AchievementCondition_AchievementID` (AchievementID) O/Y ?/? / `IX__AchievementCondition_CharID` (CharID) O/Y ?/?

Yerel statik çağıran / başvuran (10) — `dbo._Achievement_AddNewChar`, `dbo._Achievement_CharLevelUP`, `dbo._Achievement_Impossible`, `dbo._Achievement_InsertData`, `dbo._Achievement_LoadAchievementCondtion`, `dbo._Achievement_ManageAchievement`, `dbo._Achievement_PlayingData`, `dbo._Achievement_UnregisterTradeConflictJob`, `dbo._Achievement_UnregisterTradeConflictJob_DEC19`, `dbo._DeleteCharPermanently_NoTX`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1580636774"></a>
### `dbo._ActiveUser` · P3
0 satır · 0 KiB · 6 sütun · PK — · 2 indeks · 0 FK · 0 CHECK · ID 1580636774 · son DDL 2023-04-06

İndeksler — `IX__ActiveUser` (ShardID) O/Y ?/? / `IX__ActiveUser_1` (ShardID, LoginMonthDay) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._RecordLoginWithUserJIDAndLoginTime`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1596636831"></a>
### `dbo._ActiveUser_1` · P3
0 satır · 0 KiB · 5 sütun · PK UserJID · 1 indeks · 0 FK · 0 CHECK · ID 1596636831 · son DDL 2023-04-06

İndeksler — `PK___ActiveU__2929F26E65471F4E` (UserJID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._RecordLoginWithCharID`, `dbo._RecordLoginWithUserJID`, `dbo._RecordLoginWithUserJIDWithSchedule`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1628636945"></a>
### `dbo._ActiveUser_2` · P3
0 satır · 0 KiB · 5 sütun · PK UserJID · 1 indeks · 0 FK · 0 CHECK · ID 1628636945 · son DDL 2023-04-06

İndeksler — `PK___ActiveU__2929F26E71DCE794` (UserJID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._RecordLoginWithCharID`, `dbo._RecordLoginWithUserJID`, `dbo._RecordLoginWithUserJIDWithSchedule`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1660637059"></a>
### `dbo._ActiveUser_3` · P3
0 satır · 0 KiB · 5 sütun · PK UserJID · 1 indeks · 0 FK · 0 CHECK · ID 1660637059 · son DDL 2023-04-06

İndeksler — `PK___ActiveU__2929F26E92F1BA93` (UserJID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._RecordLoginWithCharID`, `dbo._RecordLoginWithUserJID`, `dbo._RecordLoginWithUserJIDWithSchedule`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1692637173"></a>
### `dbo._ActiveUser_4` · P3
0 satır · 0 KiB · 5 sütun · PK UserJID · 1 indeks · 0 FK · 0 CHECK · ID 1692637173 · son DDL 2023-04-06

İndeksler — `PK___ActiveU__2929F26EC4D782B0` (UserJID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._RecordLoginWithCharID`, `dbo._RecordLoginWithUserJID`, `dbo._RecordLoginWithUserJIDWithSchedule`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1724637287"></a>
### `dbo._ActiveUser_5` · P3
0 satır · 0 KiB · 5 sütun · PK UserJID · 1 indeks · 0 FK · 0 CHECK · ID 1724637287 · son DDL 2023-04-06

İndeksler — `PK___ActiveU__2929F26E0FC50B64` (UserJID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._RecordLoginWithCharID`, `dbo._RecordLoginWithUserJID`, `dbo._RecordLoginWithUserJIDWithSchedule`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1756637401"></a>
### `dbo._ActiveUser_6` · P3
0 satır · 0 KiB · 5 sütun · PK UserJID · 1 indeks · 0 FK · 0 CHECK · ID 1756637401 · son DDL 2023-04-06

İndeksler — `PK___ActiveU__2929F26EFE6AD9DB` (UserJID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._RecordLoginWithCharID`, `dbo._RecordLoginWithUserJID`, `dbo._RecordLoginWithUserJIDWithSchedule`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1788637515"></a>
### `dbo._ActiveUser_7` · P3
0 satır · 0 KiB · 5 sütun · PK UserJID · 1 indeks · 0 FK · 0 CHECK · ID 1788637515 · son DDL 2023-04-06

İndeksler — `PK___ActiveU__2929F26E80BE9CFF` (UserJID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._RecordLoginWithCharID`, `dbo._RecordLoginWithUserJID`, `dbo._RecordLoginWithUserJIDWithSchedule`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1820637629"></a>
### `dbo._ActiveUser_Rigid` · P3
0 satır · 0 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1820637629 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo.OnlinePlayers`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1836637686"></a>
### `dbo._All_Inventory_Item` · P3
0 satır · 0 KiB · 4 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1836637686 · son DDL 2023-04-06

İndeksler — `IX__All_Inventory_Item_1` (ID64) O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1852637743"></a>
### `dbo._AllianceCrest` · P3
0 satır · 0 KiB · 2 sütun · PK AllianceID · 1 indeks · 1 FK · 0 CHECK · ID 1852637743 · son DDL 2023-04-06

İndeksler — `PK__AllianceCrest` (AllianceID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._AllianceRemove`, `dbo._UpdateCrestData`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1884637857"></a>
### `dbo._AlliedClans` · İzle
1 satır · 16 KiB · 8 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1884637857 · son DDL 2023-04-06

İndeksler — `PK__AlliedClans` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo._AllianceCreate`, `dbo._AllianceRemove`, `dbo._SiegeFortressStatusUpdateForWeb`, `dbo._UpdateCrestData`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1916637971"></a>
### `dbo._AlliedClans_8` · P3
0 satır · 0 KiB · 12 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1916637971 · son DDL 2023-04-06

İndeksler — `PK__AlliedClans_copy1` (ID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1948638085"></a>
### `dbo._AssociationReputation` · İzle
4 satır · 32 KiB · 4 sütun · PK AssociationCodeName,AssociationTypeName · 2 indeks · 0 FK · 0 CHECK · ID 1948638085 · son DDL 2023-04-06

İndeksler — `PK__AssociationReputation` (AssociationCodeName, AssociationTypeName) UQ O/Y ?/? / `IX__AssociationReputation_AssociationCodeName` (AssociationCodeName) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._UpdateAssociationReputation`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1980638199"></a>
### `dbo._BindingOptionWithItem` · P3
0 satır · 0 KiB · 8 sütun · PK nItemDBID,bOptType,nSlot · 1 indeks · 0 FK · 0 CHECK · ID 1980638199 · son DDL 2023-04-06

İndeksler — `PK__BindingOptionWithItem` (nItemDBID, bOptType, nSlot) UQ O/Y ?/?

Yerel statik çağıran / başvuran (11) — `dbo._Bind_Option_Manager`, `dbo._GetCharItemPoints`, `dbo._GetCharItemPoints_test`, `dbo._STRG_ALLOC_ITEM_NoTX`, `dbo._STRG_DEL_ITEM_NoTX`, `dbo._STRG_DEL_ITEM_OPENMARKET_NoTX`, `dbo._STRG_EQUIP_ITEM_UPGRADE`, `dbo._STRG_FREE_ITEM_LIST_NoTX`, `dbo._STRG_ITEM_CLASS_UPGRADE`, `dbo._STRG_RESTORE_SOLDITEM_EQUIP_NORMAL`, `dbo._STRG_RESTORE_SOLDITEM_ITEM_MAGIC`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2012638313"></a>
### `dbo._BlockedPartyInviter` · P3
0 satır · 0 KiB · 2 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 2012638313 · son DDL 2023-04-06

İndeksler — `BP_NIDX_CID_BN` (CharID, BlockedName) O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._BlockedPartyInviter_Add`, `dbo._BlockedPartyInviter_Remove`, `dbo._DeleteCharPermanently_NoTX`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2028638370"></a>
### `dbo._BlockedWhisperers` · P3
0 satır · 0 KiB · 2 sütun · PK — · 0 indeks · 1 FK · 0 CHECK · ID 2028638370 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (4) — `dbo._BlockedWhisperer_Add`, `dbo._BlockedWhisperer_Remove`, `dbo._DeleteCharPermanently_NoTX`, `dbo._RenameCharNameByID`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK___BlockedW__Owner__7D85288D` `OwnerID` → `dbo._Char` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2044638427"></a>
### `dbo._BuyCashItemList_By_Web` · P3
0 satır · 0 KiB · 14 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 2044638427 · son DDL 2023-04-06

İndeksler — `IX__BuyCashItemList_By_Web_JID` (JID) O/Y ?/?

Yerel statik çağıran / başvuran (8) — `dbo._GetWebInventoryItemData_By_ReqIndex`, `dbo._GetWebInventoryItemData_By_ReqPage`, `dbo._RIGID_ADD_ITEM_BY_CHARNAME_CASH`, `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA`, `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA_test`, `dbo._UpdateBuyCashItemList_By_WebItemMall`, `dbo._UpdateBuyCashItemList_By_WebItemMall_Old`, `dbo._UpdateBuyCashItemList_By_WebItemMall_R`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2060638484"></a>
### `dbo._CalcCharExpLog` · P3
0 satır · 0 KiB · 10 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2060638484 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._CalcCharExp`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2076638541"></a>
### `dbo._Char` · İzle
1 satır · 48 KiB · 52 sütun · PK CharID · 3 indeks · 0 FK · 0 CHECK · ID 2076638541 · son DDL 2023-05-04

İndeksler — `PK__Char_1` (CharID) UQ O/Y ?/? / `IX__Char` (CharName16) UQ O/Y ?/? / `IX__Char_1` (NickName16) O/Y ?/?

Yerel statik çağıran / başvuran (184) — `dbo.QUERY_EXTRACT_EU_CHARACTER_MASTERY`, `dbo._ADD_BADGE_ITEM_CHEST_CT_FORTRESS_OCCUPY_GUILDMEMBER`, `dbo._ADD_ITEM_EXTERN`, `dbo._ADD_ITEM_EXTERN_FOR_EVENT`, `dbo._ADD_SOMETHING_FOR_JCPLANET`, `dbo._ASSIGN_GM_EQUIPS`, `dbo._Achievement_InsertData`, `dbo._Achievement_ManageAchievement`, `dbo._AddGPHistory`, `dbo._AddLogUnique`, `dbo._AddNewChar`, `dbo._AddNewCharForEvent`, `dbo._AddTimedJob`, `dbo._AddTimedJob_copy`, `dbo._CalcCharExp`, `dbo._CalcCharWithdrawSkill_n_Mastery`, `dbo._CalcServerGoldStatistics`, `dbo._Char_Delete_MK_Recipe`, `dbo._Char_Learn_MK_Recipe`, `dbo._CheckMaxLevelCharacter`, `dbo._ClearAllStaleCharacters`, `dbo._ClearEngagedAllCOS_NoTX`, `dbo._ClearInvalidCOS`, `dbo._ClearInvalidGuildMember`, `dbo._DeleteCharData_NoTX`, `dbo._DeleteCharPermanently`, `dbo._DeleteCharPermanently_Directly`, `dbo._DeleteCharPermanently_NoTX`, `dbo._DeleteCharTemporal`, `dbo._DeleteInventoryItem`, `dbo._DeleteItemChest`, `dbo._DeletedCharNameForReuse`, `dbo._DeletedCharNameForReuse_1`, `dbo._EXCHANGE_ITEM_BY_COUPON`, `dbo._EditCharPK`, `dbo._EditCharStat`, `dbo._EditGMChar`, `dbo._ExchangeTestClientData`, `dbo._FillTestClientData`, `dbo._ForceDeleteCharacter`, `dbo._Friend_Add`, `dbo._GETJID_BY_CHARNAME`, `dbo._GetAvatarInventoryItem`, `dbo._GetCharIDByName`, `dbo._GetCharIDByNonDeleteName`, `dbo._GetCharItemPoints`, `dbo._GetCharItemPoints_test`, `dbo._GetCharTrainingCamp`, `dbo._GetCharTrainingCamp_ISROR`, `dbo._GetChestItem`, `dbo._GetEngagedCOSID`, `dbo._GetInventoryItem`, `dbo._GetItemList`, `dbo._GetLatestRegionID`, `dbo._GetRecvWebCashItemHistory`, `dbo._GetRecvWebCashItemHistory_ISROR`, `dbo._GetRecvWebCashItemHistory_NEW`, `dbo._GetSroMacroData_Hunting`, `dbo._GetSroMacroData_Potion`, `dbo._GetSroMacroData_Skill`, `dbo._GetStyria_Statistics`, `dbo._GetSurvivalPVPHallOfFame_LastSurviving`, `dbo._GetSurvivalPVPHallOfFame_LastSurviving_Char_SMC`, `dbo._GetSurvivalPVPHallOfFame_PartyMatching`, `dbo._GetSurvivalPVPHallOfFame_PartyMatching_Char_SMC`, `dbo._GetSurvivalPVPRecord_LastSurviving`, `dbo._GetSurvivalPVPRecord_LastSurviving_Char_SMC`, `dbo._GetSurvivalPVPRecord_PartyMatching`, `dbo._GetSurvivalPVPRecord_PartyMatching_Char_SMC`, `dbo._GetTradeInventoryItem`, `dbo._GetTradeInventoryItemBySerial`, `dbo._GoldTracePerMin`, `dbo._Guild_CanAddMember`, `dbo._Guild_DelMember_NoTX`, `dbo._Guild_DeleteGuild_NoTX`, `dbo._Guild_FnAddMember`, `dbo._Guild_Is_Master_Candidators`, `dbo._Guild_Master_Election_Available`, `dbo._InitCharStat`, `dbo._InitializeCharSkill_Invest_n_Withdraw`, `dbo._Initialize_All_Skill`, `dbo._InsertCreateNewSroMacro_Hunting`, `dbo._InsertCreateNewSroMacro_Potion`, `dbo._InsertCreateNewSroMacro_Skill`, `dbo._InsertDummySlotForExtention`, `dbo._InsertEndQuestinCharByName`, `dbo._InsertMemoBlock`, `dbo._InsertQuestinCharByName`, `dbo._MakeResultItem_By_Recipe`, `dbo._MakeResurrectAbuserList`, `dbo._MakeupGMChar`, `dbo._Memo_Add`, `dbo._ModifyCharPos`, `dbo._NewPet_Evolution`, `dbo._NewPet_LevelMove`, `dbo._OpenMarket_Insert`, `dbo._OpenMarket_Purchase`, `dbo._ProcessCraftedMacroUser`, `dbo._QueryCharName`, `dbo._QueryStatics_CharDistribution`, `dbo._QueryStatics_CharLastLogoutRealTime`, `dbo._QueryStatics_GetLevelRank`, `dbo._QueryStatics_GoldAmount`, `dbo._QueryStatics_GoldAmount_Level`, `dbo._QueryStatics_LevelDistribution`, `dbo._QueryStatics_UserGoldRanking`, `dbo._QueryUserCharByCharName`, `dbo._QueryUserCharByJID`, `dbo._QueryUserCharByNickName`, `dbo._QueryUserCharByUserID`, `dbo._QueryUserTradeConflictJob`, `dbo._RIGID_ADD_GOLD_BY_CHARNAME`, `dbo._RIGID_ADD_ITEM_BY_CHARNAME`, `dbo._RIGID_ADD_ITEM_BY_CHARNAME_CASH`, `dbo._RIGID_ADD_SILK_BY_CHARNAME`, `dbo._RankRefresh`, `dbo._RefreshGuildMemberLevel`, `dbo._RemoveAllInvalidData`, `dbo._RenameCharName`, `dbo._RenameCharNameByID`, `dbo._ReportCharLastLogout`, `dbo._ReportCharLevel`, `dbo._ReportDailyLog_Level`, `dbo._ReportGoldAmount`, `dbo._ResetAllSkill`, `dbo._ResetAllSkillByCountry`, `dbo._ResetCharPos`, `dbo._ResetQuestByCharName`, `dbo._ResolveFellowPetState_Chest_GuildChest`, `dbo._RestoreCharNameTable`, `dbo._ReviveChar`, `dbo._Reward_3Job_Related_Item`, `dbo._RptGuildMemberLv`, `dbo._SEEK_N_DESTROY_ITEM_N_PAY_GOLD`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._SMC_ADD_ITEM`, `dbo._SMC_CASHITEM_PERLEVEL`, `dbo._SMC_CASHITEM_PERLEVEL_OLD`, `dbo._SMC_DEL_ITEM`, `dbo._SMC_DEL_TRAINING_CAMP_MEMBER`, `dbo._SMC_EDIT_GUILDNICK`, `dbo._SMC_EDIT_ITEM`, `dbo._SMC_EDIT_TRADE_CONFLICT_JOB`, `dbo._SMC_EDIT_TRAINING_CAMP_MEMBER`, `dbo._SMC_EDIT_USERGOLD`, `dbo._SMC_UPDATE_COLLECTION_BOOK`, `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA`, `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA_test`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_DEL_COS_SKILL_ITEM`, `dbo._STRG_DEL_ITEM`, `dbo._STRG_EQUIP_ITEM_UPGRADE`, `dbo._STRG_ITEM_CLASS_UPGRADE`, `dbo._STRG_MOVEITEM_P2P`, `dbo._STRG_MOVEITEM_PC_PET`, `dbo._STRG_MOVEITEM_PET_PC`, `dbo._STRG_RESTORE_SOLDITEM_ALCHEMYSTONE`, `dbo._STRG_RESTORE_SOLDITEM_EQUIP_NORMAL`, `dbo._STRG_RESTORE_SOLDITEM_EXPENDABLE`, `dbo._STRG_RESTORE_SOLDITEM_ITEM_MAGIC`, `dbo._SetExpOffsetRatio`, `dbo._SiegeFortressCollectForgedItem`, `dbo._SiegeFortressEngageBlessBuff`, `dbo._SiegeFortressEntryDungeon`, `dbo._SiegeFortressHireNPC`, `dbo._SiegeFortressRequestSiege`, `dbo._SiegeFortressTaxCollect`, `dbo._SilkItemRepair_Exp_N_Pet_For_Global`, `dbo._SurvivalPVPSeasonEndAndStart`, `dbo._TRAINING_CAMP_CAN_ADD_MEMBER`, `dbo._TRAINING_CAMP_CAN_ADD_MEMBER_ISROR`, `dbo._UPDATE_CHAR_GOLD_FOR_GUILDCHEST`, `dbo._UPDATE_COST`, `dbo._UPDATE_GUILD_N_CHAR_GOLD`, `dbo._UPDATE_USER_N_CHAR_GOLD`, `dbo._UnregisterTradeConflict_UserJob`, `dbo._UpdateCharJobLevelOverCharacter`, `dbo._UpdateCharRemainGold`, `dbo._UpdateTradeConflictJobWeekly`, `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`, `dbo._WeeklyStatistics`, `dbo._WeeklyStatistics_CharLastLogout`, `dbo.__GoldTracePerMin`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2108638655"></a>
### `dbo._CharAlchemy_MK_Recipe` · P3
0 satır · 0 KiB · 2 sütun · PK CharID,RC_ID · 1 indeks · 1 FK · 0 CHECK · ID 2108638655 · son DDL 2023-04-06

İndeksler — `PK_CharAlchemy_MK_Recipe` (CharID, RC_ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (5) — `dbo._AddNewCharForEvent`, `dbo._Char_Delete_MK_Recipe`, `dbo._Char_Learn_MK_Recipe`, `dbo._DeleteCharPermanently_NoTX`, `dbo._MakeResultItem_By_Recipe`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2140638769"></a>
### `dbo._CharCollectionBook` · P3
0 satır · 0 KiB · 4 sütun · PK CharID,ThemeID,SlotIndex · 1 indeks · 0 FK · 0 CHECK · ID 2140638769 · son DDL 2023-04-06

İndeksler — `PK__CharCollectionBook` (CharID, ThemeID, SlotIndex) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._AddCollectionBook_Item`, `dbo._DeleteCharPermanently_NoTX`, `dbo._SMC_UPDATE_COLLECTION_BOOK`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o25155235"></a>
### `dbo._CharCOS` · İzle
1 satır · 48 KiB · 17 sütun · PK ID · 3 indeks · 0 FK · 0 CHECK · ID 25155235 · son DDL 2023-04-06

İndeksler — `PK__CharCOS` (ID) UQ O/Y ?/? / `IX__CharCOS` (OwnerCharID) O/Y ?/? / `IX__CharCOS_1` (CharName) O/Y ?/?

Yerel statik çağıran / başvuran (28) — `dbo._ActivateCharCOS`, `dbo._AddNewCOS`, `dbo._AddTimedJobForPet`, `dbo._AddTimedJobForPet_copy`, `dbo._COS_Naming`, `dbo._ChangeCOSState`, `dbo._CheckTradeConflict_UnregisterUserJob`, `dbo._ClearEngagedAllCOS_NoTX`, `dbo._ClearInvalidCOS`, `dbo._DeleteCharCOS`, `dbo._DeleteCharCOS_NoTX`, `dbo._DeleteCharData_NoTX`, `dbo._DeleteCharPermanently_NoTX`, `dbo._DeleteCharTemporal`, `dbo._GetEngagedCOSID`, `dbo._NewPet_Evolution`, `dbo._NewPet_LevelMove`, `dbo._ResolveFellowPetState_Chest_GuildChest`, `dbo._Reward_3Job_Related_Item`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._SMC_EDIT_NEWPET`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_DEL_ITEM`, `dbo._STRG_DEL_ITEM_BOUND_DATA_NoTX`, `dbo._STRG_MOVEITEM_PC_PET`, `dbo._STRG_MOVEITEM_PET_PC`, `dbo._SilkItemRepair_Exp_N_Pet_For_Global`, `dbo._UPDATE_COST`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o57155349"></a>
### `dbo._CharFestivalBalloonLevel` · P3
0 satır · 16 KiB · 3 sütun · PK CharID · 1 indeks · 1 FK · 0 CHECK · ID 57155349 · son DDL 2023-04-06

İndeksler — `PK__CharFestivalBalloonLevel` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._DeleteCharFestivalBalloonLevel`, `dbo._DeleteCharPermanently_NoTX`, `dbo._UpdateCharFestivalBalloonLevel`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o314588309"></a>
### `dbo._CharFestivalReceipt` · P3
0 satır · 0 KiB · 2 sütun · PK CharID · 1 indeks · 1 FK · 0 CHECK · ID 314588309 · son DDL 2023-05-04

İndeksler — `PK__CharFestivalReceipt` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._DeleteCharPermanently_NoTX`, `dbo._UpdateCharFestivalReceipt`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o121155577"></a>
### `dbo._CharImprisonment` · P3
0 satır · 0 KiB · 2 sütun · PK CharID · 1 indeks · 0 FK · 0 CHECK · ID 121155577 · son DDL 2023-04-06

İndeksler — `PK__CharImprisonment` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._Prison_UpdateTime`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o153155691"></a>
### `dbo._CharInstanceWorldData` · P3
0 satır · 0 KiB · 12 sütun · PK CharID,WorldID · 1 indeks · 0 FK · 0 CHECK · ID 153155691 · son DDL 2023-04-06

İndeksler — `PK__CharInstanceWorldData` (CharID, WorldID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (6) — `dbo._CharInstanceWorldDataMarkUpLastWorld`, `dbo._CharInstanceWorldDataUpdate`, `dbo._GameWorldInitialize`, `dbo._GameWorldInstanceCreate`, `dbo._GameWorldInstanceEntrance`, `dbo._GameWorldInstanceLeave`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o185155805"></a>
### `dbo._CharNameList` · P3
0 satır · 0 KiB · 2 sütun · PK CharName16,CharID · 2 indeks · 0 FK · 0 CHECK · ID 185155805 · son DDL 2023-04-06

İndeksler — `PK__CharNameList` (CharName16, CharID) UQ O/Y ?/? / `IX_CharID` (CharID) O/Y ?/?

Yerel statik çağıran / başvuran (13) — `dbo._AddNewChar`, `dbo._AddNewCharForEvent`, `dbo._BlockedPartyInviter_Add`, `dbo._BlockedWhisperer_Add`, `dbo._ClearAllStaleCharacters`, `dbo._DeleteCharData_NoTX`, `dbo._DeletedCharNameForReuse`, `dbo._DeletedCharNameForReuse_1`, `dbo._InsertMemoBlock`, `dbo._IsExistingCharName`, `dbo._RenameCharNameByID`, `dbo._ReportDailyLog_Connection`, `dbo._RequestNameOfPreccupancy`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o201155862"></a>
### `dbo._CharNewTrade` · P3
0 satır · 0 KiB · 3 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 201155862 · son DDL 2023-04-06

İndeksler — `UQ___CharNewTrade__3B14AD64` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo._AddNewChar`, `dbo._AddNewCharForEvent`, `dbo._DeleteCharPermanently_NoTX`, `dbo._UnregisterTradeConflict_UserJob`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o217155919"></a>
### `dbo._CharNickNameList` · P3
0 satır · 0 KiB · 2 sütun · PK NickName16,CharID · 2 indeks · 0 FK · 0 CHECK · ID 217155919 · son DDL 2023-04-06

İndeksler — `PK__CharNickNameList` (NickName16, CharID) UQ O/Y ?/? / `IX_CharNickNameList` (CharID) O/Y ?/?

Yerel statik çağıran / başvuran (5) — `dbo._AssignNickName`, `dbo._IsExistingCharName`, `dbo._QueryUserCharByNickName`, `dbo._RequestNameOfPreccupancy`, `dbo._UpdateTrijobRanking4Web`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o249156033"></a>
### `dbo._CharQuest` · P3
0 satır · 0 KiB · 10 sütun · PK CharID,QuestID · 1 indeks · 0 FK · 0 CHECK · ID 249156033 · son DDL 2023-04-06

İndeksler — `PK__CharQuest` (CharID, QuestID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (12) — `dbo._AddNewChar`, `dbo._AddNewCharForEvent`, `dbo._CheckTradeConflict_UnregisterUserJob`, `dbo._ClearAllStaleCharacters`, `dbo._DeleteCharData_NoTX`, `dbo._DeleteCharPermanently_NoTX`, `dbo._InitDailyQuestStatus`, `dbo._InsertEndQuestinCharByName`, `dbo._InsertQuestinCharByName`, `dbo._ResetQuestByCharName`, `dbo._UnregisterTradeConflict_UserJob`, `dbo._quest_manage`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o281156147"></a>
### `dbo._CharSkill` · P3
0 satır · 0 KiB · 3 sütun · PK CharID,SkillID · 1 indeks · 1 FK · 0 CHECK · ID 281156147 · son DDL 2023-04-06

İndeksler — `PK__CharSkill` (CharID, SkillID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (11) — `dbo._AddNewChar`, `dbo._AddNewCharForEvent`, `dbo._CalcInvestedSP_Skill_n_Mastery`, `dbo._ClearAllStaleCharacters`, `dbo._DeleteCharData_NoTX`, `dbo._DeleteCharPermanently_NoTX`, `dbo._InitializeCharSkill_Invest_n_Withdraw`, `dbo._Initialize_All_Skill`, `dbo._ResetAllSkill`, `dbo._UnregisterTradeConflict_UserJob`, `dbo._skill_manage`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o313156261"></a>
### `dbo._CharSkillMastery` · P3
0 satır · 0 KiB · 3 sütun · PK CharID,MasteryID · 1 indeks · 1 FK · 0 CHECK · ID 313156261 · son DDL 2023-04-06

İndeksler — `PK__CharSkillMastery` (CharID, MasteryID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (13) — `dbo.QUERY_EXTRACT_EU_CHARACTER_MASTERY`, `dbo._AddNewChar`, `dbo._AddNewCharForEvent`, `dbo._CalcInvestedSP_Skill_n_Mastery`, `dbo._ClearAllStaleCharacters`, `dbo._DeleteCharData_NoTX`, `dbo._DeleteCharPermanently_NoTX`, `dbo._InitCharStat`, `dbo._InitializeCharSkill_Invest_n_Withdraw`, `dbo._Initialize_All_Skill`, `dbo._RankRefresh`, `dbo._ResetAllSkill`, `dbo._skill_manage`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o345156375"></a>
### `dbo._CharSupportItemByLevel` · P3
0 satır · 0 KiB · 2 sütun · PK CharID · 1 indeks · 0 FK · 0 CHECK · ID 345156375 · son DDL 2023-04-06

İndeksler — `PK__CharSupportItemByLevel` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._InsertCharLevelSupportItem`, `dbo._UpdateCharLevelSupportItem`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o377156489"></a>
### `dbo._CharTeleport` · P3
0 satır · 0 KiB · 7 sütun · PK CharID,Index · 1 indeks · 0 FK · 0 CHECK · ID 377156489 · son DDL 2023-04-06

İndeksler — `PK__CharTeleport` (CharID, Index) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._InsertCharTeleport`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o409156603"></a>
### `dbo._CharTitle` · P3
0 satır · 0 KiB · 4 sütun · PK CharID,TitleID · 1 indeks · 0 FK · 0 CHECK · ID 409156603 · son DDL 2023-04-06

İndeksler — `PK_CharTitle` (CharID, TitleID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (8) — `dbo._Achievement_InsertData`, `dbo._Achievement_ManageAchievement`, `dbo._Achievement_UnregisterTradeConflictJob`, `dbo._Achievement_UnregisterTradeConflictJob_DEC19`, `dbo._DeleteCharPermanently_NoTX`, `dbo._DeleteCharTitle`, `dbo._InsertCharTitle`, `dbo._UpdateCharTitle`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o441156717"></a>
### `dbo._CharTradeConflictJob` · P3
0 satır · 0 KiB · 9 sütun · PK CharID · 1 indeks · 0 FK · 0 CHECK · ID 441156717 · son DDL 2023-04-06

İndeksler — `PK__CharTradeConflictJob` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (10) — `dbo._Achievement_InsertData`, `dbo._AddNewChar`, `dbo._AddNewCharForEvent`, `dbo._DeleteCharPermanently_NoTX`, `dbo._QueryUserTradeConflictJob`, `dbo._RankRefresh`, `dbo._SMC_EDIT_TRADE_CONFLICT_JOB`, `dbo._UnregisterTradeConflict_UserJob`, `dbo._UpdateCharJobLevelOverCharacter`, `dbo._UpdateTradeConflictJobWeekly`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o473156831"></a>
### `dbo._CharTradeConflictJob_Kill` · P3
0 satır · 0 KiB · 3 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 473156831 · son DDL 2023-04-06

İndeksler — `IX_CharTradeConflictJob_Kill` (CharID) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._DeleteCharPermanently_NoTX`, `dbo._ManageCharTradeConflictJob_Kill`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o489156888"></a>
### `dbo._CharTrijob` · P3
0 satır · 16 KiB · 6 sütun · PK CharID · 1 indeks · 1 FK · 0 CHECK · ID 489156888 · son DDL 2023-04-06

İndeksler — `PK__CharTrijob` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (5) — `dbo._AddNewChar`, `dbo._AddNewCharForEvent`, `dbo._CalcServerGoldStatistics`, `dbo._DeleteCharPermanently_NoTX`, `dbo._UpdateTriangleJobWeekly`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o521157002"></a>
### `dbo._CharTrijobSafeTrade` · P3
0 satır · 0 KiB · 4 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 521157002 · son DDL 2023-04-06

İndeksler — `IX__CharTrijobSafeTrade` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._DeleteCharPermanently_NoTX`, `dbo._DeleteCharTrijobSafeTradeData`, `dbo._InsertCharTrijobSafeTradeData`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o553157116"></a>
### `dbo._CharUniqueKill` · P3
0 satır · 0 KiB · 3 sütun · PK CharID,EventDate · 1 indeks · 0 FK · 0 CHECK · ID 553157116 · son DDL 2023-04-06

İndeksler — `PK___CharUni__1C28F59B5F15CBE1` (CharID, EventDate ↓) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._AddLogUnique`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o585157230"></a>
### `dbo._Chest` · P3
0 satır · 0 KiB · 3 sütun · PK UserJID,Slot · 1 indeks · 1 FK · 0 CHECK · ID 585157230 · son DDL 2023-04-06

İndeksler — `PK__Chest` (UserJID, Slot) UQ O/Y ?/?

Yerel statik çağıran / başvuran (27) — `dbo._ADD_BADGE_ITEM_CHEST_CT_FORTRESS_OCCUPY_GUILDMEMBER`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT2`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT_TEMP`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FULL_DATA`, `dbo._AddNewUser_FGT2`, `dbo._AddNewUser_FGT_TEMP`, `dbo._DelExpiredRentItemInStorage`, `dbo._DeleteChestItem`, `dbo._DeleteItemChest`, `dbo._ExpandChestSlot`, `dbo._GetChestItem`, `dbo._InsertToChestInfo`, `dbo._ResolveFellowPetState_Chest_GuildChest`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._SEEK_N_DESTROY_ITEM_FAST`, `dbo._SEEK_N_DESTROY_ITEM_N_PAY_GOLD`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._SMC_ADD_ITEM`, `dbo._SMC_DEL_ITEM`, `dbo._SMC_EDIT_ITEM`, `dbo._STRG_MERGE_ITEM`, `dbo._STRG_MOVEITEM_NEW`, `dbo._STRG_MOVE_ITEM`, `dbo._STRG_SWAP_ITEM`, `dbo._STRG_WITHDRAW_OLDCHEST_ITEM`, `dbo._WeeklyStatistics`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__Chest__Items` `ItemID` → `dbo._Items` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o617157344"></a>
### `dbo._ChestInfo` · P3
0 satır · 0 KiB · 2 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 617157344 · son DDL 2023-04-06

İndeksler — `IX__ChestInfo__JID` (JID) O/Y ?/?

Yerel statik çağıran / başvuran (10) — `dbo._ADD_BADGE_ITEM_CHEST_CT_FORTRESS_OCCUPY_GUILDMEMBER`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT2`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT_TEMP`, `dbo._AddNewUser`, `dbo._AddNewUser_Channel`, `dbo._AddNewUser_FGT2`, `dbo._AddNewUser_FGT_TEMP`, `dbo._DeleteItemChest`, `dbo._InsertToChestInfo`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o633157401"></a>
### `dbo._ClientConfig` · P3
0 satır · 0 KiB · 5 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 633157401 · son DDL 2023-04-06

İndeksler — `IX__ClientConfig` (CharID) O/Y ?/?

Yerel statik çağıran / başvuran (8) — `dbo._AddNewClientConfig`, `dbo._DeleteClientConfig`, `dbo._Initialize_All_Skill`, `dbo._Insert_ClientConfig_ForPet`, `dbo._RemoveClientConfig`, `dbo._ResetAllSkill`, `dbo._SaveClientConfig`, `dbo._UnregisterTradeConflict_UserJob`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o649157458"></a>
### `dbo._ConsignmentTrade_Invest` · P3
0 satır · 0 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 649157458 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (7) — `dbo._CheckPrevReward_ConsignmentTrade`, `dbo._CheckTradeConflict_UnregisterUserJob`, `dbo._Delete_ConsignmentTrade_Invest_Rewareded`, `dbo._GetReward_ConsignmentTrade`, `dbo._Invest_ConsignmentTrade`, `dbo._QueryUserTradeConflictJob`, `dbo._UnregisterTradeConflict_UserJob`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o665157515"></a>
### `dbo._ConsignmentTrade_PrevInvestCharLog` · P3
0 satır · 0 KiB · 6 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 665157515 · son DDL 2023-04-06

İndeksler — `PK___ConsignmentTrade_PrevInvestCharLog__ID` (ID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o697157629"></a>
### `dbo._ConsignmentTrade_Progress` · İzle
2 satır · 16 KiB · 10 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 697157629 · son DDL 2023-04-06

İndeksler — `PK__ConsignmentTrade_Progress__ID` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (11) — `dbo._CheckIntergrityConsignmentTrade`, `dbo._CheckPrevReward_ConsignmentTrade`, `dbo._CheckTradeConflict_UnregisterUserJob`, `dbo._GetReward_ConsignmentTrade`, `dbo._Insert_ConsignmentTrade`, `dbo._Invest_ConsignmentTrade`, `dbo._QueryUserTradeConflictJob`, `dbo._UpdateProcessState_ConsignmentTrade_CONSIGNMENT_INFO`, `dbo._UpdateProcessState_ConsignmentTrade_CONSIGNMENT_STATE_ONLY`, `dbo._UpdateProcessState_ConsignmentTrade_PATH_PATROL_INFO`, `dbo._UpdateProcessState_ConsignmentTrade_REWARD_MAGNIFICATION_RATIO_INFO`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o729157743"></a>
### `dbo._ConsignmentTrade_Progress_RuntimeLog` · P3
0 satır · 0 KiB · 4 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 729157743 · son DDL 2023-04-06

İndeksler — `PK__ConsignmentTrade_Progress_RuntimeLog__ID` (ID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o761157857"></a>
### `dbo._ConsignmentTrade_Reward` · P3
0 satır · 0 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 761157857 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o777157914"></a>
### `dbo._ContentConfig` · P3
53 satır · 16 KiB · 6 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 777157914 · son DDL 2023-04-06

İndeksler — `IX__ContentService` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._UpdateRefShardContentConfig`

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o809158028"></a>
### `dbo._CraftedMacroUser` · P3
0 satır · 0 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 809158028 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._AddCraftedMacroUser`, `dbo._ProcessCraftedMacroUser`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o825158085"></a>
### `dbo._CrestInitFlag` · P3
0 satır · 0 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 825158085 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._GetCrestInitFlag`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o841158142"></a>
### `dbo._DeletedChar` · P3
0 satır · 0 KiB · 3 sütun · PK CharID · 2 indeks · 0 FK · 0 CHECK · ID 841158142 · son DDL 2023-04-06

İndeksler — `PK__DeletedChar` (CharID) UQ O/Y ?/? / `IX__DeletedChar` (UserJID) O/Y ?/?

Yerel statik çağıran / başvuran (10) — `dbo._ClearAllStaleCharacters`, `dbo._DeleteCharData_NoTX`, `dbo._DeleteCharPermanently`, `dbo._DeleteCharPermanently_NoTX`, `dbo._DeleteCharTemporal`, `dbo._GetCharIDByNonDeleteName`, `dbo._QueryStatics_CharDistribution`, `dbo._QueryStatics_UserGoldRanking`, `dbo._RemoveAllInvalidData`, `dbo._ReviveChar`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o873158256"></a>
### `dbo._DeleteEventItemList` · P3
0 satır · 0 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 873158256 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._SEEK_N_DESTROY_ITEM`, `dbo._SEEK_N_DESTROY_ITEM_N_PAY_GOLD`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o889158313"></a>
### `dbo._DeleteItemChestLog` · P3
0 satır · 0 KiB · 8 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 889158313 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._DeleteItemChest`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o905158370"></a>
### `dbo._DelItem_N_RewardList` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 905158370 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o921158427"></a>
### `dbo._EntryTicketCandidatesList` · P3
0 satır · 0 KiB · 8 sütun · PK — · 2 indeks · 0 FK · 0 CHECK · ID 921158427 · son DDL 2023-04-06

İndeksler — `IX__EntryTicketCandidatesList_EventID` (EventID) O/Y ?/? / `IX__EntryTicketCandidatesList_JID` (JID) O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._ClearEntryTicketOldWinnerList`, `dbo._InsertEntryTicketCandidatesList`, `dbo._UpdateEntryTicketCandidatesList`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o937158484"></a>
### `dbo._EntryTicketDrawingList` · P3
0 satır · 0 KiB · 2 sütun · PK ID · 2 indeks · 0 FK · 0 CHECK · ID 937158484 · son DDL 2023-04-06

İndeksler — `PK__EntryTicketDrawingList` (ID) UQ O/Y ?/? / `IX__EntryTicketDrawingList_EventID` (EventID) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._InsertEntryTicketDrawingList`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o953158541"></a>
### `dbo._EntryTicketWinnerList` · P3
0 satır · 0 KiB · 7 sütun · PK — · 2 indeks · 0 FK · 0 CHECK · ID 953158541 · son DDL 2023-04-06

İndeksler — `IX__EntryticketWinnerlist_EventID` (EventID) O/Y ?/? / `IX__EntryticketWinnerlist_JID` (JID) O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._ClearEntryTicketOldWinnerList`, `dbo._InsertEntryTicketWinnerList`, `dbo._UpdateEntryTicketWinnerList`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o969158598"></a>
### `dbo._EquipErrorCOS` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 969158598 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o985158655"></a>
### `dbo._EquipInvCOS` · P3
0 satır · 0 KiB · 3 sütun · PK NewCOSID,Slot · 1 indeks · 1 FK · 0 CHECK · ID 985158655 · son DDL 2023-04-06

İndeksler — `PK__EquipInvCos` (NewCOSID, Slot) UQ O/Y ?/?

Yerel statik çağıran / başvuran (6) — `dbo._ClearCOSEquipInvItems`, `dbo._DelExpiredRentItemInStorage`, `dbo._FN_ADD_INITIAL_COS_EQUIP`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._STRG_DEL_ITEM_NoTX`, `dbo._STRG_MOVEITEM_NEW`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__EquipInvCOS__Items` `ItemID` → `dbo._Items` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1017158769"></a>
### `dbo._Event_HiSilkRoad_PrizeList` · P3
0 satır · 0 KiB · 4 sütun · PK JID · 1 indeks · 0 FK · 0 CHECK · ID 1017158769 · son DDL 2023-04-06

İndeksler — `PK__Event_HiSilkRoad_PrizeList` (JID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1049158883"></a>
### `dbo._EventBuffReceipt` · P3
0 satır · 0 KiB · 2 sütun · PK CharID · 1 indeks · 0 FK · 0 CHECK · ID 1049158883 · son DDL 2023-04-06

İndeksler — `PK__EventBuffReceipt` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._DeleteEventBuffReceipt`, `dbo._UpdateEventBuffReceipt`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1081158997"></a>
### `dbo._EventForgottenWorld` · P3
0 satır · 0 KiB · 2 sütun · PK CharID · 1 indeks · 0 FK · 0 CHECK · ID 1081158997 · son DDL 2023-04-06

İndeksler — `PK__EventForgottenWorld` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._UpdateEventForgottenWorld`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1113159111"></a>
### `dbo._EVENTNPCCOUNT` · P3
0 satır · 8 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1113159111 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._AddEventSpawnCount`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1129159168"></a>
### `dbo._EventRamadanVoucher` · P3
0 satır · 0 KiB · 7 sütun · PK CharID · 1 indeks · 0 FK · 0 CHECK · ID 1129159168 · son DDL 2023-04-06

İndeksler — `PK__EventRamadanVoucher` (CharID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1145159225"></a>
### `dbo._EventSupportHighLevelUser` · P3
0 satır · 0 KiB · 4 sütun · PK UserJID · 1 indeks · 0 FK · 0 CHECK · ID 1145159225 · son DDL 2023-04-06

İndeksler — `PK__EventSupportHighLevelUser` (UserJID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._AddNewCharForEvent`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1177159339"></a>
### `dbo._EventSurvivalReward` · P3
0 satır · 0 KiB · 3 sütun · PK CharID · 1 indeks · 0 FK · 0 CHECK · ID 1177159339 · son DDL 2023-04-06

İndeksler — `PK__EventSurvivalReward` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._UpdateEventSurvivalReward`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1209159453"></a>
### `dbo._EventTicket_Participants` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1209159453 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._AddEventTicket`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1225159510"></a>
### `dbo._ExchangeItem_Payment_Data` · P3
0 satır · 0 KiB · 21 sütun · PK CharID,Slot · 1 indeks · 0 FK · 0 CHECK · ID 1225159510 · son DDL 2023-04-06

İndeksler — `PK__ExchangeItem_Payment_Data` (CharID, Slot) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._EXCHANGE_ITEM_BY_COUPON`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1257159624"></a>
### `dbo._ExploitLog` · P3
0 satır · 0 KiB · 5 sütun · PK ID,CharID · 1 indeks · 0 FK · 0 CHECK · ID 1257159624 · son DDL 2023-04-06

İndeksler — `PK__ExploitLog` (ID, CharID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1289159738"></a>
### `dbo._Fatigue_For_Shard` · P3
0 satır · 0 KiB · 4 sütun · PK — · 2 indeks · 0 FK · 0 CHECK · ID 1289159738 · son DDL 2023-04-06

İndeksler — `IX__Fatigue_For_Shard` (ID) UQ O/Y ?/? / `IX_Fatigue_For_Shard_UserID` (UserID) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._GetFatigueForShard`, `dbo._UpdateFatigueForShard`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1321159852"></a>
### `dbo._FlagWorld_CoinRewardLog` · P3
0 satır · 0 KiB · 4 sütun · PK JID,CharID,LogTime · 1 indeks · 0 FK · 0 CHECK · ID 1321159852 · son DDL 2023-04-06

İndeksler — `PK__FlagWorld_CoinRewardLog` (JID, CharID, LogTime) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._GetFlagWorldTotalCoins`, `dbo._ResetFlagWorldTotalCoins`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1353159966"></a>
### `dbo._FlagWorld_EventParticipants` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1353159966 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._AddFlagEventParticipant`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1369160023"></a>
### `dbo._FleaMarketNetwork` · P3
0 satır · 0 KiB · 8 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 1369160023 · son DDL 2023-04-06

İndeksler — `CIX__FleaMarketNetwork` (CharID, Slot) O/Y ?/?

Yerel statik çağıran / başvuran (5) — `dbo._FleaMarketNetworkDeleteCharAll`, `dbo._FleaMarketNetworkDeleteOne`, `dbo._FleaMarketNetworkInsert`, `dbo._FleaMarketNetworkUpdateCash`, `dbo._FleaMarketNetworkUpdateState`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1385160080"></a>
### `dbo._FortressTemp` · P3
0 satır · 0 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1385160080 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._ADD_BADGE_ITEM_CHEST_CT_FORTRESS_OCCUPY_GUILDMEMBER`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1401160137"></a>
### `dbo._FreeAccessBanLvl` · P3
0 satır · 0 KiB · 3 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1401160137 · son DDL 2023-04-06

İndeksler — `IX__FreeAccessBanLvl_EndTime` (EndTime) O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo._GetAllFreeAccessBanLvl`, `dbo._InitializeFreeAccessBanLvl`, `dbo._InsertFreeAccessBanLvl_CashItemUsed`, `dbo._InsertFreeAccessBanLvl_SilkPurchased`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1417160194"></a>
### `dbo._Friend` · P3
0 satır · 0 KiB · 5 sütun · PK — · 2 indeks · 2 FK · 0 CHECK · ID 1417160194 · son DDL 2023-04-06

İndeksler — `IX__Friend` (CharID) O/Y ?/? / `IX_FriendCharID` (FriendCharID) O/Y ?/?

Yerel statik çağıran / başvuran (8) — `dbo._CheckFriendValidity`, `dbo._DeleteCharData_NoTX`, `dbo._DeleteCharPermanently_NoTX`, `dbo._FriendGroupAddMember`, `dbo._FriendGroupDel`, `dbo._Friend_Add`, `dbo._Friend_Remove`, `dbo._RenameCharNameByID`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1433160251"></a>
### `dbo._FriendGroup` · P3
0 satır · 0 KiB · 3 sütun · PK — · 2 indeks · 0 FK · 0 CHECK · ID 1433160251 · son DDL 2023-04-06

İndeksler — `NC_IDX_FG_CharID` (CharID) O/Y ?/? / `NC_IDX_FG_CharID_GroupID` (CharID, GroupID) O/Y ?/?

Yerel statik çağıran / başvuran (5) — `dbo._AddNewCharForEvent`, `dbo._DeleteCharPermanently_NoTX`, `dbo._FriendGroupAdd`, `dbo._FriendGroupAddMember`, `dbo._FriendGroupDel`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1449160308"></a>
### `dbo._GoldTrace` · P3
0 satır · 0 KiB · 7 sütun · PK idx · 2 indeks · 0 FK · 0 CHECK · ID 1449160308 · son DDL 2023-04-06

İndeksler — `PK___GoldTra__DC501A78CC065E53` (idx) UQ O/Y ?/? / `IX__GoldTrace_dEventTime` (dEventTime) O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo.S_GetGoldTrace`, `dbo._GetGoldTraceOffset`, `dbo._GetSumTotalGold_`, `dbo._GoldTracePerMin`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1481160422"></a>
### `dbo._GPHistory` · P3
0 satır · 0 KiB · 6 sütun · PK ID · 3 indeks · 0 FK · 0 CHECK · ID 1481160422 · son DDL 2023-04-06

İndeksler — `PK___GPHisto__3214EC2713BC92E8` (ID) UQ O/Y ?/? / `IX_GPHistory_GuildID` (GuildID) O/Y ?/? / `IX_GPHistory_UsedTime` (UsedTime) O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._AddGPHistory`, `dbo._DeleteGPHistory`, `dbo._MaintainanceGPHistory`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1513160536"></a>
### `dbo._Guild` · P3
1 satır · 32 KiB · 13 sütun · PK ID · 2 indeks · 1 FK · 0 CHECK · ID 1513160536 · son DDL 2023-04-06

İndeksler — `PK__Guild` (ID) UQ O/Y ?/? / `IX__Guild` (Name) UQ O/Y ?/?

Yerel statik çağıran / başvuran (45) — `dbo._ADD_BADGE_ITEM_CHEST_CT_FORTRESS_OCCUPY_GUILDMEMBER`, `dbo._AddGPHistory`, `dbo._AllianceCreate`, `dbo._AllianceRemove`, `dbo._CalcServerGoldStatistics`, `dbo._ClearAllStaleCharacters`, `dbo._DeleteCharData_NoTX`, `dbo._DeleteCharPermanently_NoTX`, `dbo._DeleteGPHistory`, `dbo._EditGuildStat`, `dbo._GETGUILDID_BY_GUILDNAME`, `dbo._GET_GUILD_GOLD`, `dbo._GetGuildChestItem`, `dbo._GoldTracePerMin`, `dbo._GuildWar_EndOfWar`, `dbo._Guild_AddMember`, `dbo._Guild_Create`, `dbo._Guild_DelMember`, `dbo._Guild_DeleteGuild_NoTX`, `dbo._Guild_IsExistingGuildName`, `dbo._QueryStatics_GoldAmount`, `dbo._QueryStatics_Guild`, `dbo._RankRefresh`, `dbo._RemoveAllInvalidData`, `dbo._RenameGuildName`, `dbo._RequestNameChange`, `dbo._RequestNameOfPreccupancy`, `dbo._RptGuildMemberLv`, `dbo._SEEK_N_DESTROY_ITEM_N_PAY_GOLD`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._SMC_ADD_ITEM`, `dbo._SMC_DEL_ITEM`, `dbo._SMC_EDIT_GUILDGOLD`, `dbo._SMC_EDIT_GUILDNICK`, `dbo._SMC_EDIT_ITEM`, `dbo._SiegeFortressEngageBlessBuff`, `dbo._SiegeFortressEntryDungeon`, `dbo._SiegeFortressHireNPC`, `dbo._SiegeFortressStatusUpdateForWeb`, `dbo._UPDATE_COST`, `dbo._UPDATE_GUILD_N_CHAR_GOLD`, `dbo._UPDATE_MASTER_COMMENT`, `dbo._UpdateCrestData`, `dbo._WeeklyStatistics`, `dbo.__GoldTracePerMin`

- **P3 FK-IX** — `FK__Guild__AlliedClans` `Alliance` → `dbo._AlliedClans` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1545160650"></a>
### `dbo._GuildChest` · P2
0 satır · 0 KiB · 3 sütun · PK GuildID,Slot · 1 indeks · 1 FK · 0 CHECK · ID 1545160650 · son DDL 2023-04-06

İndeksler — `PK__GuildChest` (GuildID, Slot) UQ O/Y ?/?

Yerel statik çağıran / başvuran (16) — `dbo._DelExpiredRentItemInStorage`, `dbo._GetGuildChestItem`, `dbo._Guild_DeleteChest_NoTX`, `dbo._ResolveFellowPetState_Chest_GuildChest`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._SEEK_N_DESTROY_ITEM_FAST`, `dbo._SEEK_N_DESTROY_ITEM_N_PAY_GOLD`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._SMC_ADD_ITEM`, `dbo._SMC_DEL_ITEM`, `dbo._SMC_EDIT_ITEM`, `dbo._STRG_MERGE_ITEM`, `dbo._STRG_MOVEITEM_NEW`, `dbo._STRG_MOVE_ITEM`, `dbo._STRG_SWAP_ITEM`, `dbo._WeeklyStatistics`

- **P2 KISIT** — `FK__GuildChest_Guild` güvenilir işaretli değil. İhlalleri say, temiz kopyada yeniden doğrula.
- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1577160764"></a>
### `dbo._GuildCrest` · P3
0 satır · 0 KiB · 2 sütun · PK GuildID · 1 indeks · 1 FK · 0 CHECK · ID 1577160764 · son DDL 2023-04-06

İndeksler — `PK__GuildCrest` (GuildID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._Guild_DeleteGuild_NoTX`, `dbo._UpdateCrestData`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1609160878"></a>
### `dbo._GuildLogGuildChest` · P3
0 satır · 0 KiB · 7 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1609160878 · son DDL 2023-04-06

İndeksler — `IX__GuildLogGuildChest` (GuildID, Date ↓) O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._GetGuildLogForType`, `dbo._GuildLog_DeleteLog`, `dbo._SetGuildLog_GuildChest`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1625160935"></a>
### `dbo._GuildLogGuildMain` · P3
0 satır · 0 KiB · 5 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1625160935 · son DDL 2023-04-06

İndeksler — `IX__GuildLogGuildMain` (GuildID, Date ↓) O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._GetGuildLogForType`, `dbo._GuildLog_DeleteLog`, `dbo._SetGuildLog_GuildMain`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1641160992"></a>
### `dbo._GuildLogGuildPoint` · P3
0 satır · 0 KiB · 6 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1641160992 · son DDL 2023-04-06

İndeksler — `IX__GuildLogGuildPoint` (GuildID, Date ↓) O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._GetGuildLogForType`, `dbo._GuildLog_DeleteLog`, `dbo._SetGuildLog_GuildPoint`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1657161049"></a>
### `dbo._GuildMember` · P3
0 satır · 0 KiB · 17 sütun · PK GuildID,CharID · 2 indeks · 2 FK · 0 CHECK · ID 1657161049 · son DDL 2023-04-06

İndeksler — `PK__GuildMember` (GuildID, CharID) UQ O/Y ?/? / `IX_CharID_GuildMember` (CharID) O/Y ?/?

Yerel statik çağıran / başvuran (23) — `dbo._ClearAllStaleCharacters`, `dbo._ClearInvalidGuildMember`, `dbo._EditCharStat`, `dbo._ForceDeleteCharacter`, `dbo._GuildWar_AccountCombatResult`, `dbo._Guild_CanAddMember`, `dbo._Guild_Create`, `dbo._Guild_DelMember`, `dbo._Guild_DelMember_NoTX`, `dbo._Guild_Delegate_Master`, `dbo._Guild_DeleteGuild_NoTX`, `dbo._Guild_FnAddMember`, `dbo._Guild_RefreshMemberStatus`, `dbo._Guild_ResetSiegeAuthority`, `dbo._QueryStatics_Guild`, `dbo._RankRefresh`, `dbo._RefreshGuildMemberLevel`, `dbo._RenameCharNameByID`, `dbo._ResolveFellowPetState_Chest_GuildChest`, `dbo._RptGuildMemberLv`, `dbo._SMC_EDIT_GUILDNICK`, `dbo._SiegeFortressStatusUpdateForWeb`, `dbo._UPDATE_COST`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1689161163"></a>
### `dbo._GuildWar` · P3
0 satır · 0 KiB · 11 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1689161163 · son DDL 2023-04-06

İndeksler — `PK__GuildWar` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (8) — `dbo._CalcServerGoldStatistics`, `dbo._GoldTracePerMin`, `dbo._GuildWar_AccountCombatResult`, `dbo._GuildWar_Begin`, `dbo._GuildWar_EndOfWar`, `dbo._QueryStatics_GoldAmount`, `dbo._RemoveAllInvalidData`, `dbo.__GoldTracePerMin`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1721161277"></a>
### `dbo._HostileGuild` · P3
0 satır · 0 KiB · 2 sütun · PK — · 0 indeks · 2 FK · 0 CHECK · ID 1721161277 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._Guild_MatchHostileGuild`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__HostileGuild__Guild1` `HostileGuildID` → `dbo._Guild` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__HostileGuild__Guild` `GuildID` → `dbo._Guild` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1737161334"></a>
### `dbo._InvCOS` · P2
0 satır · 0 KiB · 3 sütun · PK COSID,Slot · 1 indeks · 2 FK · 0 CHECK · ID 1737161334 · son DDL 2023-04-06

İndeksler — `PK__InvCOS` (COSID, Slot) UQ O/Y ?/?

Yerel statik çağıran / başvuran (24) — `dbo._ClearCOSInvItems`, `dbo._DelExpiredRentItemInStorage`, `dbo._DeleteCharPermanently_NoTX`, `dbo._FIND_FIRST_EMPTY_SLOTINDEX_INVENTORY_COS`, `dbo._Reward_3Job_Related_Item`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._SEEK_N_DESTROY_ITEM_FAST`, `dbo._SEEK_N_DESTROY_ITEM_N_PAY_GOLD`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._STRG_ADD_ALCHEMYSTONE_NoTX`, `dbo._STRG_ADD_EQUIP_NORMAL_NoTX`, `dbo._STRG_ADD_EXPENDABLE_NoTX`, `dbo._STRG_ADD_ITEM_INVCOS_NoTX`, `dbo._STRG_ADD_ITEM_MAGIC_NoTX`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_ADD_SPECIALTY_NoTX`, `dbo._STRG_DEL_ITEM_NoTX`, `dbo._STRG_MERGE_ITEM`, `dbo._STRG_MOVEITEM_NEW`, `dbo._STRG_MOVEITEM_PC_PET`, `dbo._STRG_MOVEITEM_PET_PC`, `dbo._STRG_MOVE_ITEM`, `dbo._STRG_SWAP_ITEM`, `dbo._WeeklyStatistics`

- **P2 KISIT** — `FK__InvCOS__CharCOS` güvenilir işaretli değil. İhlalleri say, temiz kopyada yeniden doğrula.
- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__InvCOS__Items` `ItemID` → `dbo._Items` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1769161448"></a>
### `dbo._Inventory` · P2
0 satır · 0 KiB · 3 sütun · PK CharID,Slot · 1 indeks · 2 FK · 0 CHECK · ID 1769161448 · son DDL 2023-04-06

İndeksler — `PK__Inventory` (CharID, Slot) UQ O/Y ?/?

Yerel statik çağıran / başvuran (57) — `dbo._ADD_ITEM_EXTERN`, `dbo._ADD_ITEM_EXTERN_FOR_EVENT`, `dbo._CheckTradeConflict_UnregisterUserJob`, `dbo._ClearAllStaleCharacters`, `dbo._DelExpiredRentItemInStorage`, `dbo._DeleteCharData_NoTX`, `dbo._DeleteCharPermanently_NoTX`, `dbo._DeleteCharTemporal`, `dbo._EXCHANGE_ITEM_BY_COUPON`, `dbo._EditGMChar`, `dbo._FIND_FIRST_EMPTY_SLOTINDEX_INVENTORY`, `dbo._FN_ADD_INITIAL_EQUIP`, `dbo._FN_ADD_INITIAL_INVENTORY_ITEM`, `dbo._GetCharItemPoints`, `dbo._GetCharItemPoints_test`, `dbo._GetInventoryItem`, `dbo._GetItemList`, `dbo._GetSroMacroData_Skill`, `dbo._Initialize_All_Skill`, `dbo._InsertDummySlotForExtention`, `dbo._MakeResultItem_By_Recipe`, `dbo._OpenMarket_Cancel`, `dbo._OpenMarket_Insert`, `dbo._OpenMarket_Purchase`, `dbo._RIGID_ADD_ITEM_BY_CHARNAME`, `dbo._Reward_3Job_Related_Item`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._SEEK_N_DESTROY_ITEM_FAST`, `dbo._SEEK_N_DESTROY_ITEM_N_PAY_GOLD`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._SMC_ADD_ITEM`, `dbo._SMC_DEL_ITEM`, `dbo._SMC_EDIT_ITEM`, `dbo._STRG_ADD_ALCHEMYSTONE_NoTX`, `dbo._STRG_ADD_EQUIP_NORMAL_NoTX`, `dbo._STRG_ADD_EXPENDABLE_NoTX`, `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA`, `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA_test`, `dbo._STRG_ADD_ITEM_INVENTORY_NoTX`, `dbo._STRG_ADD_ITEM_MAGIC_NoTX`, `dbo._STRG_ADD_LINKED_STORAGE`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_DEL_COS_SKILL_ITEM`, `dbo._STRG_DEL_ITEM_NoTX`, `dbo._STRG_EQUIP_ITEM_UPGRADE`, `dbo._STRG_ITEM_CLASS_UPGRADE`, `dbo._STRG_MERGE_ITEM`, `dbo._STRG_MOVEITEM_NEW`, `dbo._STRG_MOVEITEM_P2P`, `dbo._STRG_MOVEITEM_PC_PET`, `dbo._STRG_MOVEITEM_PET_PC`, `dbo._STRG_MOVE_ITEM`, `dbo._STRG_SPLIT_ITEM`, `dbo._STRG_SPLIT_ITEM_BETWEEN_STORAGE`, `dbo._STRG_SWAP_ITEM`, `dbo._SiegeFortressCollectForgedItem`, `dbo._WeeklyStatistics`

- **P2 KISIT** — `FK__Inventory__Char` güvenilir işaretli değil. İhlalleri say, temiz kopyada yeniden doğrula.
- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__Inventory__Items` `ItemID` → `dbo._Items` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1801161562"></a>
### `dbo._InventoryForAvatar` · P2
0 satır · 0 KiB · 3 sütun · PK CharID,Slot · 1 indeks · 2 FK · 0 CHECK · ID 1801161562 · son DDL 2023-04-06

İndeksler — `PK__InventoryForAvatar` (CharID, Slot) UQ O/Y ?/?

Yerel statik çağıran / başvuran (14) — `dbo._DelExpiredRentItemInStorage`, `dbo._DeleteCharData_NoTX`, `dbo._DeleteCharPermanently_NoTX`, `dbo._FN_ADD_INITIAL_AVATAR`, `dbo._GetAvatarInventoryItem`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._SEEK_N_DESTROY_ITEM_N_PAY_GOLD`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._SMC_ADD_ITEM`, `dbo._SMC_DEL_ITEM`, `dbo._SMC_EDIT_ITEM`, `dbo._STRG_MOVEITEM_NEW`, `dbo._STRG_MOVE_ITEM`, `dbo._WeeklyStatistics`

- **P2 KISIT** — `FK__InventoryForAvatar__Char` güvenilir işaretli değil. İhlalleri say, temiz kopyada yeniden doğrula.
- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__InventoryForAvatar__Items` `ItemID` → `dbo._Items` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1833161676"></a>
### `dbo._InventoryForLinkedStorage` · P3
0 satır · 0 KiB · 3 sütun · PK LinkedItemID,Slot · 1 indeks · 0 FK · 0 CHECK · ID 1833161676 · son DDL 2023-04-06

İndeksler — `PK__InventoryForLinkedStorage` (LinkedItemID, Slot) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._STRG_SPLIT_ITEM_BETWEEN_STORAGE`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1865161790"></a>
### `dbo._ItemPool` · P3
0 satır · 0 KiB · 2 sütun · PK ItemID · 2 indeks · 1 FK · 0 CHECK · ID 1865161790 · son DDL 2023-04-06

İndeksler — `PK_ItemPool` (ItemID) UQ O/Y ?/? / `IX__ItemPool` (InUse) O/Y ?/?

Yerel statik çağıran / başvuran (17) — `dbo._ClearAllStaleCharacters`, `dbo._ClearCOSEquipInvItems`, `dbo._ClearCOSInvItems`, `dbo._DelExpiredRentItemInStorage`, `dbo._DeleteCharData_NoTX`, `dbo._DeleteCharPermanently_NoTX`, `dbo._DeleteItemChest`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._SEEK_N_DESTROY_ITEM_FAST`, `dbo._SEEK_N_DESTROY_ITEM_N_PAY_GOLD`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA`, `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA_test`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_ALLOC_ITEM_NoTX`, `dbo._STRG_FREE_ITEM_NoTX`, `dbo._UnregisterTradeConflict_UserJob`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1897161904"></a>
### `dbo._ItemQuotation` · P3
0 satır · 0 KiB · 10 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1897161904 · son DDL 2023-04-06

İndeksler — `PK__ItemQuotation` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._InsertQuotation`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1929162018"></a>
### `dbo._Items` · İzle
1 satır · 24 KiB · 20 sütun · PK ID64 · 1 indeks · 0 FK · 0 CHECK · ID 1929162018 · son DDL 2023-04-06

İndeksler — `PK__Items_ID64_SPARSE` (ID64) UQ O/Y ?/?

Yerel statik çağıran / başvuran (69) — `dbo.STATISTICS_COUNT_OPT_GRADE_RARE_ITEM`, `dbo.STATISTICS_ITEM_COUNT`, `dbo._ADD_BADGE_ITEM_CHEST_CT_FORTRESS_OCCUPY_GUILDMEMBER`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT2`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT_TEMP`, `dbo._AddNewCOS`, `dbo._AddNewChar`, `dbo._CheckTradeConflict_UnregisterUserJob`, `dbo._DelExpiredRentItemInStorage`, `dbo._DeleteCharCOS`, `dbo._DeleteCharPermanently_NoTX`, `dbo._DeleteCharTemporal`, `dbo._DeleteItemChest`, `dbo._EXCHANGE_ITEM_BY_COUPON`, `dbo._ExistsServiceOffRentItem`, `dbo._GetAvatarInventoryItem`, `dbo._GetCharItemPoints`, `dbo._GetCharItemPoints_test`, `dbo._GetChestItem`, `dbo._GetGuildChestItem`, `dbo._GetInventoryItem`, `dbo._GetSroMacroData_Skill`, `dbo._GetTradeInventoryItem`, `dbo._GetTradeInventoryItemBySerial`, `dbo._Initialize_All_Skill`, `dbo._MakeResultItem_By_Recipe`, `dbo._NewPet_Evolution`, `dbo._NewPet_LevelMove`, `dbo._OpenMarket_Cancel`, `dbo._OpenMarket_Insert`, `dbo._RentItemRepair`, `dbo._ResolveFellowPetState_Chest_GuildChest`, `dbo._Reward_3Job_Related_Item`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._SEEK_N_DESTROY_ITEM_FAST`, `dbo._SEEK_N_DESTROY_ITEM_N_PAY_GOLD`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._SMC_ADD_ITEM`, `dbo._SMC_EDIT_ITEM`, `dbo._STRG_ADD_ALCHEMYSTONE_NoTX`, `dbo._STRG_ADD_EQUIP_NORMAL_NoTX`, `dbo._STRG_ADD_EXPENDABLE_NoTX`, `dbo._STRG_ADD_ITEM_MAGIC_NoTX`, `dbo._STRG_ADD_LINKED_STORAGE`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_ADD_SPECIALTY_NoTX`, `dbo._STRG_ALLOC_ITEM_NoTX`, `dbo._STRG_CHECKITEM_CANBE_EQUIPED`, `dbo._STRG_DEL_COS_SKILL_ITEM`, `dbo._STRG_DEL_ITEM_BOUND_DATA_NoTX`, `dbo._STRG_EQUIP_ITEM_UPGRADE`, `dbo._STRG_FREE_ITEM_LIST_NoTX`, `dbo._STRG_FREE_ITEM_NoTX`, `dbo._STRG_ITEM_CLASS_UPGRADE`, `dbo._STRG_MERGE_ITEM`, `dbo._STRG_MOVEITEM_NEW`, `dbo._STRG_MOVEITEM_P2P`, `dbo._STRG_MOVEITEM_PC_PET`, `dbo._STRG_MOVEITEM_PET_PC`, `dbo._STRG_MOVE_ITEM`, `dbo._STRG_SPLIT_ITEM`, `dbo._STRG_SPLIT_ITEM_BETWEEN_STORAGE`, `dbo._STRG_SWAP_ITEM`, `dbo._SilkItemRepair_Exp_N_Pet_For_Global`, `dbo._SilkRentItemRepair`, `dbo._WeeklyStatistics`, `dbo._WeeklyStatistics_ItemsGradeOptLvRareMagOpt`, `dbo._WeeklyStatistics_SystemItemExchange`, `dbo.__TraceRareItem`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1961162132"></a>
### `dbo._KeepDelCharName` · P3
0 satır · 0 KiB · 2 sütun · PK CharName · 1 indeks · 0 FK · 0 CHECK · ID 1961162132 · son DDL 2023-04-06

İndeksler — `PK__KeepDelCHarName_CharName` (CharName) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._DeletedCharNameForReuse`, `dbo._DeletedCharNameForReuse_1`, `dbo._InsertKeepDelCharName`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1993162246"></a>
### `dbo._LastestOpenMarketPesnalID` · P3
0 satır · 0 KiB · 2 sütun · PK JID · 1 indeks · 0 FK · 0 CHECK · ID 1993162246 · son DDL 2023-04-06

İndeksler — `PK__LastestOpenMarketPesnalID_JID` (JID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._GetLatestOpenMarketPersnalID`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2025162360"></a>
### `dbo._LatestItemSerial` · P3
1 satır · 16 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2025162360 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT2`, `dbo._GetLatestItemSerial`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2041162417"></a>
### `dbo._LOG_DEL_ITEM_N_REWARD_AMOUNT` · P3
0 satır · 0 KiB · 11 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 2041162417 · son DDL 2023-04-06

İndeksler — `_LOG_DEL_ITEM_N_REWARD_AMOUNT_INDEX` (StorageType, OwnerID) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2057162474"></a>
### `dbo._LOG_EVENT_LEVEL_RIGID` · P3
0 satır · 0 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2057162474 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2073162531"></a>
### `dbo._LOG_EVENT_PAYMENT_ITEM_OCCUPY_SIEGEFORTRESS` · P3
0 satır · 0 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2073162531 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._ADD_BADGE_ITEM_CHEST_CT_FORTRESS_OCCUPY_GUILDMEMBER`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2089162588"></a>
### `dbo._LOG_EVENT_PAYMENT_ITEM_OCCUPY_SIEGEFORTRESS_TEMP` · P3
0 satır · 0 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2089162588 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2105162645"></a>
### `dbo._LOG_RESULT_REWARD_SILK` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2105162645 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2121162702"></a>
### `dbo._Log_SEEK_N_DESTROY_ITEM_FAST` · P3
0 satır · 0 KiB · 8 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2121162702 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (4) — `dbo._Log_SEEK_N_DESTROY_ITEM_SELECT`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._SEEK_N_DESTROY_ITEM_FAST`, `dbo._SEEK_N_DESTROY_ITEM_N_PAY_GOLD`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2137162759"></a>
### `dbo._LogBot` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2137162759 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o5679168"></a>
### `dbo._LogEventGold` · P3
0 satır · 0 KiB · 5 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 5679168 · son DDL 2023-04-06

İndeksler — `_LogEventGold_IDX_CharID` (CharID) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._QueryStatics_GoldChange`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o21679225"></a>
### `dbo._LogEventGold_new` · P3
0 satır · 0 KiB · 8 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 21679225 · son DDL 2023-04-06

İndeksler — `_LogEventGold_new_IDX_EventTime` (EventTime) O/Y ?/?

Yerel statik çağıran / başvuran (7) — `dbo._AccountJID_TR_U`, `dbo._Char_TR_U`, `dbo._GuildWar_TR_U`, `dbo._Guild_TR_U`, `dbo._OpenMarket_TR_U`, `dbo._QueryStatistic_LogEventGold`, `dbo._SiegeFortress_TR_U`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o37679282"></a>
### `dbo._LogEventGoldInfo` · P3
0 satır · 0 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 37679282 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._Char_TR_U`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o53679339"></a>
### `dbo._LogEventItem_1` · P3
0 satır · 0 KiB · 9 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 53679339 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o69679396"></a>
### `dbo._LogEventItem_1_tt` · P3
0 satır · 0 KiB · 12 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 69679396 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o85679453"></a>
### `dbo._LogRepairList_Reward_3Job_Related_Item` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 85679453 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._Reward_3Job_Related_Item`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o101679510"></a>
### `dbo._Memo` · P3
0 satır · 0 KiB · 7 sütun · PK ID64 · 2 indeks · 1 FK · 0 CHECK · ID 101679510 · son DDL 2023-04-06

İndeksler — `IX__Memo` (CharID) O/Y ?/? / `PK__Memo` (ID64) UQ O/Y ?/?

Yerel statik çağıran / başvuran (5) — `dbo._DeleteCharData_NoTX`, `dbo._DeleteCharPermanently_NoTX`, `dbo._Memo_Add`, `dbo._Memo_Delete`, `dbo._RenameCharNameByID`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o117679567"></a>
### `dbo._MemoBlock` · P3
0 satır · 0 KiB · 2 sütun · PK — · 2 indeks · 1 FK · 0 CHECK · ID 117679567 · son DDL 2023-04-06

İndeksler — `IX_MemoBlock_OwnerID` (OwnerID) O/Y ?/? / `IX_MemoBlock_TargetCharName` (TargetCharName) O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo._DeleteCharPermanently_NoTX`, `dbo._DeleteMemoBlock`, `dbo._InsertMemoBlock`, `dbo._Memo_Add`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o133679624"></a>
### `dbo._Notice` · P3
0 satır · 0 KiB · 5 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 133679624 · son DDL 2023-04-06

İndeksler — `IX_Notice` (CodeName128) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._CopyNotice`, `dbo._DeleteNotice`, `dbo._InsertNotice`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o165679738"></a>
### `dbo._Notice_Detail` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 165679738 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (3) — `dbo._CopyNotice`, `dbo._DeleteNotice_Detail`, `dbo._InsertNotice_Detail`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o181679795"></a>
### `dbo._OffsetItemUpgradeNReinforceRatio` · P3
12 satır · 16 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 181679795 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (4) — `dbo._EditItemUpgradeNReinforceRatio`, `dbo._InitializeOffsetItemUpgradeNReinforceRatio`, `dbo._LoadItemUpgradeNReinforceRatio`, `dbo._RollbackItemUpgradeNReinforceRatio`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o197679852"></a>
### `dbo._OffsetItemUpgradeNReinforceRatio_Backup` · İzle
12 satır · 16 KiB · 3 sütun · PK RatioType,RatioSubType · 1 indeks · 0 FK · 0 CHECK · ID 197679852 · son DDL 2023-04-06

İndeksler — `PK__OffsetItemUpgradeNReinforceRatio_Backup` (RatioType, RatioSubType) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._EditItemUpgradeNReinforceRatio`, `dbo._RollbackItemUpgradeNReinforceRatio`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o229679966"></a>
### `dbo._OldTrijob` · P3
0 satır · 0 KiB · 7 sütun · PK CharID · 1 indeks · 0 FK · 0 CHECK · ID 229679966 · son DDL 2023-04-06

İndeksler — `PK__OldTrijob` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._DeleteOldTrijobData`, `dbo._GetOldTrijobData`, `dbo._QueryOldTrijobInfo`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o261680080"></a>
### `dbo._OpenMarket` · P3
0 satır · 0 KiB · 16 sütun · PK JID,PersnalID · 4 indeks · 1 FK · 0 CHECK · ID 261680080 · son DDL 2023-04-06

İndeksler — `PK__OpenMarket_JID_PersnalID` (JID, PersnalID) UQ O/Y ?/? / `IX__OpenMarket_For_SMC` (Status, TidGroupID, ItemClass, RegDate) O/Y ?/? / `IX__OpenMarket_JID_STATUS` (JID, Status) O/Y ?/? / `IX__OpenMarket_TID_STATUS_REGDATE` (TidGroupID, Status, EndDate) O/Y ?/?

Yerel statik çağıran / başvuran (11) — `dbo._CalcServerGoldStatistics`, `dbo._OpenMarket_Cancel`, `dbo._OpenMarket_Insert`, `dbo._OpenMarket_Purchase`, `dbo._OpenMarket_Receipt`, `dbo._OpenMarket_Update`, `dbo._QueryStatics_GoldAmount`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._STRG_DEL_ITEM_OPENMARKET`, `dbo._STRG_DEL_ITEM_OPENMARKET_NoTX`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__OpenMarket__ItemID` `ItemID` → `dbo._Items` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o293680194"></a>
### `dbo._OrphanItems` · P3
0 satır · 0 KiB · 20 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 293680194 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o309680251"></a>
### `dbo._PathPositionRememberPathPatrol` · P3
0 satır · 16 KiB · 12 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 309680251 · son DDL 2023-04-06

İndeksler — `PK___RefPath_FlockMemeber_Data_Memory__ID` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._CheckIntergrityConsignmentTrade`, `dbo._Delete_PathPositionRememberPathPatrol`, `dbo._Insert_PathPositionRememberPathPatrol`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o341680365"></a>
### `dbo._PreoccupancyName` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 341680365 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (4) — `dbo._Guild_IsExistingGuildName`, `dbo._IsExistingCharName`, `dbo._RequestNameChange`, `dbo._RequestNameOfPreccupancy`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o357680422"></a>
### `dbo._RankingForChar` · P3
0 satır · 0 KiB · 13 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 357680422 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._RankRefresh`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o373680479"></a>
### `dbo._RankingForGold` · P3
0 satır · 0 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 373680479 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._GetRankForType`, `dbo._RankRefresh`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o389680536"></a>
### `dbo._RankingForGuild` · P3
0 satır · 0 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 389680536 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._GetRankForType`, `dbo._RankRefresh`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o405680593"></a>
### `dbo._RankingForLevel` · P3
0 satır · 0 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 405680593 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._GetRankForType`, `dbo._RankRefresh`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o421680650"></a>
### `dbo._RefAbilityByItemOptLevel` · P3
554 satır · 88 KiB · 4 sütun · PK — · 2 indeks · 1 FK · 0 CHECK · ID 421680650 · son DDL 2023-09-18

İndeksler — `IX__RefAbilityByItemOptLevel` (ID) UQ O/Y ?/? / `IX__RefAbilityByItemOptLevel_1` (RefItemID, ItemOptLevel) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o437680707"></a>
### `dbo._RefAccessPermissionOfShop` · P3
1 satır · 32 KiB · 13 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 437680707 · son DDL 2023-04-06

İndeksler — `IX__RefAccessPermissionOfShop` (Country, RefShopCodeName, FourCC) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o453680764"></a>
### `dbo._RefAchievement` · İzle
126 satır · 48 KiB · 9 sütun · PK ID · 3 indeks · 0 FK · 0 CHECK · ID 453680764 · son DDL 2023-04-06

İndeksler — `PK__RefAchievement_ID` (ID) UQ O/Y ?/? / `IX__RefAchievement_CodeName` (CodeName) UQ O/Y ?/? / `IX__RefAchievement_UnlockLevel` (UnlockLevel) O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo._Achievement_AddNewChar`, `dbo._Achievement_CharLevelUP`, `dbo._Achievement_InsertData`, `dbo._Achievement_ManageAchievement`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o485680878"></a>
### `dbo._RefAchievementCondition` · İzle
194 satır · 80 KiB · 6 sütun · PK ID · 3 indeks · 1 FK · 0 CHECK · ID 485680878 · son DDL 2023-04-06

İndeksler — `PK__RefAchievementCondition_ID` (ID) UQ O/Y ?/? / `UQ__RefAchievementCondition_CodeName` (CodeName) UQ O/Y ?/? / `IX__RefAchievementCondition_RefAchievementID` (RefAchievementID) O/Y ?/?

Yerel statik çağıran / başvuran (7) — `dbo._Achievement_AddNewChar`, `dbo._Achievement_CharLevelUP`, `dbo._Achievement_InsertData`, `dbo._Achievement_ManageAchievement`, `dbo._Achievement_PlayingData`, `dbo._Achievement_UnregisterTradeConflictJob`, `dbo._Achievement_UnregisterTradeConflictJob_DEC19`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o517680992"></a>
### `dbo._RefAchievementConditionItem` · P3
35 satır · 32 KiB · 6 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 517680992 · son DDL 2023-04-06

İndeksler — `IX__RefAchievementConditionItem_RefAchievementConditionID` (RefAchievementConditionID) O/Y ?/?

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o533681049"></a>
### `dbo._RefAchievementConditionLevel` · P3
3 satır · 32 KiB · 2 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 533681049 · son DDL 2023-04-06

İndeksler — `IX__RefAchievementConditionLevel_RefAchievementConditionID` (RefAchievementConditionID) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._Achievement_InsertData`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o549681106"></a>
### `dbo._RefAchievementConditionMonster` · P3
100 satır · 32 KiB · 3 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 549681106 · son DDL 2023-04-06

İndeksler — `IX__RefAchievementConditionMonster_RefAchievementConditionID` (RefAchievementConditionID) O/Y ?/?

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o565681163"></a>
### `dbo._RefAchievementRewardTitle` · İzle
14 satır · 32 KiB · 2 sütun · PK RefAchievementID · 1 indeks · 1 FK · 0 CHECK · ID 565681163 · son DDL 2023-04-06

İndeksler — `PK__RefAchievementRewardTitle_RefAchievementID` (RefAchievementID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo._Achievement_InsertData`, `dbo._Achievement_ManageAchievement`, `dbo._Achievement_UnregisterTradeConflictJob`, `dbo._Achievement_UnregisterTradeConflictJob_DEC19`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1266923685"></a>
### `dbo._RefAlchemy_MK_MaterialGroup` · İzle
1503 satır · 128 KiB · 4 sütun · PK GroupCodeName,ItemCodeName · 1 indeks · 0 FK · 0 CHECK · ID 1266923685 · son DDL 2023-04-10

İndeksler — `PK_RefAlchemy_MK_MaterialGroup` (GroupCodeName, ItemCodeName) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._MakeResultItem_By_Recipe`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o663113553"></a>
### `dbo._RefAlchemy_MK_Recipe` · İzle
169 satır · 80 KiB · 33 sütun · PK RC_ID · 1 indeks · 0 FK · 0 CHECK · ID 663113553 · son DDL 2023-05-20

İndeksler — `PK_RefAlchemy_MK_Recipe` (RC_ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo._AddNewCharForEvent`, `dbo._Char_Delete_MK_Recipe`, `dbo._Char_Learn_MK_Recipe`, `dbo._MakeResultItem_By_Recipe`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1282923742"></a>
### `dbo._RefAlchemy_MK_ResultGroup` · P2
1002 satır · 96 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1282923742 · son DDL 2023-04-10

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._MakeResultItem_By_Recipe`

- **P2 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1298923799"></a>
### `dbo._RefAlchemy_MK_Shop` · P3
84 satır · 16 KiB · 14 sütun · PK — · 0 indeks · 1 FK · 0 CHECK · ID 1298923799 · son DDL 2023-05-20

İndeksler — yok

- **P3 FK-IX** — `FK_RefAlchemy_MK_Shop_RC_CodeName` `RC_ID` → `dbo._RefAlchemy_MK_Recipe` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1586924825"></a>
### `dbo._RefAlchemy_MK_ToolTip` · P3
169 satır · 56 KiB · 20 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1586924825 · son DDL 2023-04-10

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1730925338"></a>
### `dbo._RefAlchemy_MK_UI` · P3
10 satır · 16 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1730925338 · son DDL 2023-04-10

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o709681676"></a>
### `dbo._RefAlchemyCorrection` · İzle
24 satır · 16 KiB · 4 sütun · PK RefMagicOptID,AlchemyCorrectionTagetCodeName128,CorrectionValue · 1 indeks · 1 FK · 0 CHECK · ID 709681676 · son DDL 2023-05-17

İndeksler — `PK__RefAlchemyCorrection` (RefMagicOptID, AlchemyCorrectionTagetCodeName128, CorrectionValue) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o741681790"></a>
### `dbo._RefAlchemyMerit` · P3
51 satır · 16 KiB · 14 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 741681790 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o757681847"></a>
### `dbo._RefCartCosInfo` · P3
10 satır · 16 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 757681847 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o773681904"></a>
### `dbo._RefCharDefault_Quest` · P3
90 satır · 16 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 773681904 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._AddNewChar`, `dbo._AddNewCharForEvent`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o789681961"></a>
### `dbo._RefCharDefault_Skill` · P3
13 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 789681961 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (6) — `dbo._AddNewChar`, `dbo._AddNewCharForEvent`, `dbo._CalcInvestedSP_Skill_n_Mastery`, `dbo._InitializeCharSkill_Invest_n_Withdraw`, `dbo._Initialize_All_Skill`, `dbo._ResetAllSkill`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o805682018"></a>
### `dbo._RefCharDefault_SkillMastery` · P3
11 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 805682018 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._AddNewChar`, `dbo._AddNewCharForEvent`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o821682075"></a>
### `dbo._RefCharGen` · P3
104 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 821682075 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o837682132"></a>
### `dbo._RefClassUpgradeEquipItem` · P2
5856 satır · 128 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 837682132 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefClassUpgradeEquipItem`

- **P2 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o853682189"></a>
### `dbo._RefClimate` · P3
13 satır · 16 KiB · 13 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 853682189 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo.SP_InsertRefClimate`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o869682246"></a>
### `dbo._RefClimate_SNOWFLAKE` · P3
13 satır · 16 KiB · 13 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 869682246 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o885682303"></a>
### `dbo._RefCollectionBook_Item` · P3
32 satır · 16 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 885682303 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o901682360"></a>
### `dbo._RefCollectionBook_Theme` · P3
4 satır · 16 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 901682360 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o917682417"></a>
### `dbo._RefConditionToBuyScrapItem` · P3
1 satır · 32 KiB · 18 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 917682417 · son DDL 2023-04-06

İndeksler — `IX__RefConditionToBuyScrapItem` (Country, Cash, TypeID1, TypeID2, TypeID3, TypeID4, RefItemCodeName, AcceptOrReject, FourCC) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o933682474"></a>
### `dbo._RefConditionToSellPackageItem` · P3
1 satır · 32 KiB · 13 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 933682474 · son DDL 2023-04-06

İndeksler — `IX__RefConditionToSellPackageItem` (Country, RefPackageItemCodeName, FourCC) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o949682531"></a>
### `dbo._RefConditionToSellScrapItem` · P3
1 satır · 32 KiB · 18 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 949682531 · son DDL 2023-04-06

İndeksler — `IX__RefConditionToSellScrapItem` (Country, Cash, TypeID1, TypeID2, TypeID3, TypeID4, RefItemCodeName, AcceptOrReject, FourCC) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o965682588"></a>
### `dbo._RefCustomizingReservedItemDropForMonster` · P3
681 satır · 40 KiB · 9 sütun · PK — · 0 indeks · 1 FK · 0 CHECK · ID 965682588 · son DDL 2023-09-18

İndeksler — yok

- **P3 FK-IX** — `FK__RefCustomizingReservedItemDropForMonster__RefObjCommon` `RefMonsterID` → `dbo._RefObjCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o222063977"></a>
### `dbo._RefDropClassSel_Alchemy_ATTRStone` · P3
180 satır · 32 KiB · 21 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 222063977 · son DDL 2023-04-23

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o373016510"></a>
### `dbo._RefDropClassSel_Alchemy_Enhancer` · P3
180 satır · 32 KiB · 21 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 373016510 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o238064034"></a>
### `dbo._RefDropClassSel_Alchemy_MagicStone` · P3
180 satır · 32 KiB · 21 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 238064034 · son DDL 2023-04-23

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o405016624"></a>
### `dbo._RefDropClassSel_Alchemy_Tablet` · P3
180 satır · 24 KiB · 13 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 405016624 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o421016681"></a>
### `dbo._RefDropClassSel_Alchemy_UpgradeStone` · P3
180 satır · 32 KiB · 21 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 421016681 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o437016738"></a>
### `dbo._RefDropClassSel_Ammo` · P3
180 satır · 16 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 437016738 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o453016795"></a>
### `dbo._RefDropClassSel_Coin` · P3
100 satır · 16 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 453016795 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o469016852"></a>
### `dbo._RefDropClassSel_COSEquip` · P3
180 satır · 24 KiB · 11 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 469016852 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o485016909"></a>
### `dbo._RefDropClassSel_COSMagicStone` · P3
180 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 485016909 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o501016966"></a>
### `dbo._RefDropClassSel_COSPotion` · P3
180 satır · 24 KiB · 11 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 501016966 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o517017023"></a>
### `dbo._RefDropClassSel_COSSkill` · P3
180 satır · 32 KiB · 21 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 517017023 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o533017080"></a>
### `dbo._RefDropClassSel_COSSkillRemove` · P3
180 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 533017080 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o549017137"></a>
### `dbo._RefDropClassSel_Cure` · P3
180 satır · 24 KiB · 15 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 549017137 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o565017194"></a>
### `dbo._RefDropClassSel_Equip` · P3
180 satır · 40 KiB · 37 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 565017194 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o581017251"></a>
### `dbo._RefDropClassSel_LimitReinforce` · P3
180 satır · 32 KiB · 21 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 581017251 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o597017308"></a>
### `dbo._RefDropClassSel_NewCure` · P3
180 satır · 16 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 597017308 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o613017365"></a>
### `dbo._RefDropClassSel_RareEquip` · P3
180 satır · 56 KiB · 61 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 613017365 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o629017422"></a>
### `dbo._RefDropClassSel_Recover` · P3
180 satır · 16 KiB · 8 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 629017422 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1502068537"></a>
### `dbo._RefDropClassSel_Reinforce` · P3
180 satır · 16 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1502068537 · son DDL 2023-04-27

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o661017536"></a>
### `dbo._RefDropClassSel_Scroll` · P3
180 satır · 16 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 661017536 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o677017593"></a>
### `dbo._RefDropClassSel_Specialty` · P3
180 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 677017593 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o693017650"></a>
### `dbo._RefDropGold` · P3
150 satır · 16 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 693017650 · son DDL 2023-04-22

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._CalcWithdrawGold_Mastery`, `dbo._CalcWithdrawGold_Skill`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1518068594"></a>
### `dbo._RefDropItemAssign` · P2
9974 satır · 344 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1518068594 · son DDL 2023-04-27

İndeksler — yok

- **P2 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o725017764"></a>
### `dbo._RefDropItemGroup` · P3
4385 satır · 408 KiB · 6 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 725017764 · son DDL 2023-09-18

İndeksler — `UQ___RefDrop__8CCA4D2F0142297E` (RefItemGroupID, RefItemID) UQ O/Y ?/?

- **P3 FK-IX** — `FK___RefDropI__RefIt__7AA7F08B` `RefItemID` → `dbo._RefObjCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o741017821"></a>
### `dbo._RefDropOptLvlSel` · P3
13 satır · 16 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 741017821 · son DDL 2023-04-22

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1381684070"></a>
### `dbo._RefDummySlot` · P3
240 satır · 16 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1381684070 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (15) — `dbo._ADD_ITEM_EXTERN`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST`, `dbo._AddNewClientConfig`, `dbo._AddNewUser_FGT2`, `dbo._AddNewUser_FGT_TEMP`, `dbo._ExpandChestSlot`, `dbo._InsertDummySlotForExtention`, `dbo._RIGID_ADD_ITEM_BY_CHARNAME`, `dbo._SMC_ADD_ITEM`, `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._SiegeFortressCollectForgedItem`, `dbo._TRAINING_CAMP_ADDMEMBER_NoTX`, `dbo._TRAINING_CAMP_ADDMEMBER_NoTX_ISROR`, `dbo._WeeklyStatistics`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1397684127"></a>
### `dbo._RefEntryTicket` · İzle
22 satır · 16 KiB · 25 sütun · PK EventID · 1 indeks · 0 FK · 0 CHECK · ID 1397684127 · son DDL 2023-04-06

İndeksler — `PK__RefEntryTicket` (EventID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._InsertEntryTicketDrawingList`, `dbo._InsertEntryTicketWinnerList`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1429684241"></a>
### `dbo._RefEntryTicketSchedule` · İzle
31 satır · 16 KiB · 5 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1429684241 · son DDL 2023-04-06

İndeksler — `PK__RefEntryTicketSchedule` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1461684355"></a>
### `dbo._RefEquipItemPenalty` · P3
381 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1461684355 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1477684412"></a>
### `dbo._RefEquipItemPenaltyBalance` · P3
948 satır · 48 KiB · 9 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1477684412 · son DDL 2023-05-17

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1130591216"></a>
### `dbo._RefEquipItemPenaltyBalance_copy1` · P2
1218 satır · 48 KiB · 9 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1130591216 · son DDL 2023-05-17

İndeksler — yok

- **P2 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1493684469"></a>
### `dbo._RefEvent` · P3
5 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1493684469 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2142070817"></a>
### `dbo._RefEventFestivalReward` · İzle
312 satır · 56 KiB · 9 sütun · PK ItemCodeName · 1 indeks · 0 FK · 0 CHECK · ID 2142070817 · son DDL 2023-05-04

İndeksler — `PK__RefEventFestivalReward` (ItemCodeName) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1541684640"></a>
### `dbo._RefEventMonsterSpawn` · P3
11 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1541684640 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1557684697"></a>
### `dbo._RefEventReward` · İzle
3 satır · 16 KiB · 24 sütun · PK EventID · 1 indeks · 0 FK · 0 CHECK · ID 1557684697 · son DDL 2023-04-06

İndeksler — `PK__RefEventReward` (EventID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1589684811"></a>
### `dbo._RefEventRewardItems` · P3
42 satır · 16 KiB · 15 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1589684811 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1605684868"></a>
### `dbo._RefEventZone` · İzle
561 satır · 96 KiB · 14 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1605684868 · son DDL 2023-04-06

İndeksler — `PK__RefEventZone` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._InitializeSiegeFortressStruct`, `dbo._InsertSiegeFortressStruct`, `dbo._ResetSiegeFortressStruct`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1637684982"></a>
### `dbo._RefExtraAbilityByEquipItemOptLevel` · İzle
25088 satır · 2648 KiB · 25 sütun · PK RefItemID,OptLevel · 1 indeks · 0 FK · 0 CHECK · ID 1637684982 · son DDL 2023-04-06

İndeksler — `PK__RefExtraAbilityByEquipItemOptLevel` (RefItemID, OptLevel) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1669685096"></a>
### `dbo._RefFmnCategoryTree` · P3
80 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1669685096 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1685685153"></a>
### `dbo._RefFmnTidGroup` · P3
64 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1685685153 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o954590589"></a>
### `dbo._RefFmnTidGroupMap` · P3
209 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 954590589 · son DDL 2023-05-17

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1717685267"></a>
### `dbo._RefFreeAvatar` · İzle
14 satır · 16 KiB · 5 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1717685267 · son DDL 2023-04-06

İndeksler — `PK__RefFreeAvatar` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1749685381"></a>
### `dbo._RefFreeFellow` · İzle
3 satır · 16 KiB · 3 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1749685381 · son DDL 2023-04-06

İndeksler — `PK__RefFreeFellow` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1781685495"></a>
### `dbo._RefGachaCode` · P3
4 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1781685495 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1797685552"></a>
### `dbo._RefGachaItemSet` · P2
7816 satır · 888 KiB · 20 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1797685552 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._Query_Statistics_Gacha_AllShard`, `dbo._Query_Statistics_Gacha_AllShard_Channeling`

- **P2 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1813685609"></a>
### `dbo._RefGachaNpcMap` · P3
1 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1813685609 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1829685666"></a>
### `dbo._RefGachaTreeForClientUI` · İzle
71 satır · 16 KiB · 10 sütun · PK Tid1,Tid2,Tid3,Tid4 · 1 indeks · 0 FK · 0 CHECK · ID 1829685666 · son DDL 2023-04-06

İndeksler — `PK__RefGachaTreeForClientUI` (Tid1, Tid2, Tid3, Tid4) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1861685780"></a>
### `dbo._RefGame_World` · İzle
143 satır · 32 KiB · 11 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1861685780 · son DDL 2023-04-19

İndeksler — `PK__RefGame_World` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._InitializeSiegeFortressStruct`, `dbo._InsertSiegeFortressStruct`, `dbo._ResetSiegeFortressStruct`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1893685894"></a>
### `dbo._RefGame_World_Config` · P2
1587 satır · 208 KiB · 6 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1893685894 · son DDL 2023-04-06

İndeksler — `IX__RefGame_World_Config` (GroupCodeName128) O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._InitializeSiegeFortressStruct`, `dbo._InsertSiegeFortressStruct`, `dbo._ResetSiegeFortressStruct`

- **P2 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1909685951"></a>
### `dbo._RefGameWorldBindGameWorldGroup` · P3
22 satır · 16 KiB · 4 sütun · PK ID · 1 indeks · 2 FK · 0 CHECK · ID 1909685951 · son DDL 2023-04-06

İndeksler — `PK__RefGameWorldBindGroupGameWorld` (ID) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefGameWorldBindGroupGameWorld__RefGame_World` `GameWorldID` → `dbo._RefGame_World` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefGameWorldBindGroupGameWorld__RefGroupGameWorld` `GameWorldGroupID` → `dbo._RefGameWorldGroup` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1627972976"></a>
### `dbo._RefGameWorldBindTriggerCategory` · P3
166 satır · 16 KiB · 4 sütun · PK ID · 1 indeks · 2 FK · 0 CHECK · ID 1627972976 · son DDL 2023-04-19

İndeksler — `PK__RefGameWorldBindTriggerCategory` (ID) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefGameWorldBindTriggerCategory__RefGame_World` `GameWorldID` → `dbo._RefGame_World` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefGameWorldBindTriggerCategory__RefTriggerCategory` `TriggerCategoryID` → `dbo._RefTriggerCategory` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1973686179"></a>
### `dbo._RefGameWorldGroup` · İzle
1 satır · 16 KiB · 4 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1973686179 · son DDL 2023-04-06

İndeksler — `PK__RefGroupGameWorld` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2005686293"></a>
### `dbo._RefGameWorldGroup_Config` · İzle
5 satır · 32 KiB · 6 sütun · PK ID · 2 indeks · 0 FK · 0 CHECK · ID 2005686293 · son DDL 2023-04-06

İndeksler — `PK__RefGroupGameWorld_Config` (ID) UQ O/Y ?/? / `IX__RefGroupGameWorld_Config` (GroupCodeName128) O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2037686407"></a>
### `dbo._RefGameWorldNPC` · P3
642 satır · 88 KiB · 17 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2037686407 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2053686464"></a>
### `dbo._RefGift_ExchangeCoupon` · P3
37 satır · 16 KiB · 4 sütun · PK CouponIndex · 1 indeks · 1 FK · 0 CHECK · ID 2053686464 · son DDL 2023-09-18

İndeksler — `PK__RefGift_ExchangeCoupon` (CouponIndex) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._EXCHANGE_ITEM_BY_COUPON`

- **P3 FK-IX** — `FK__RefGift_ExchangeCoupon` `RefItemID` → `dbo._RefObjCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o2085686578"></a>
### `dbo._RefGift_ExchangeItem` · P3
336 satır · 32 KiB · 8 sütun · PK CouponIndex,RefItemID · 1 indeks · 2 FK · 0 CHECK · ID 2085686578 · son DDL 2023-09-18

İndeksler — `PK__RefGift_ExchangeItem` (CouponIndex, RefItemID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._EXCHANGE_ITEM_BY_COUPON`

- **P3 FK-IX** — `FK__RefGift_ExchangeItem_2` `RefItemID` → `dbo._RefObjCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o2117686692"></a>
### `dbo._RefHWANLevel` · İzle
7 satır · 16 KiB · 14 sütun · PK HwanLevel · 1 indeks · 0 FK · 0 CHECK · ID 2117686692 · son DDL 2023-04-06

İndeksler — `PK__RefHWANLevel` (HwanLevel) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o168491779"></a>
### `dbo._RefInstance_World_Region` · P2
5998 satır · 104 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 168491779 · son DDL 2023-04-20

İndeksler — yok

- **P2 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o18203215"></a>
### `dbo._RefInstance_World_Start_Pos` · P3
81 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 18203215 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o34203272"></a>
### `dbo._RefItemUpgradeNReinforceRatio` · İzle
21 satır · 16 KiB · 5 sütun · PK RatioType,RatioSubType · 1 indeks · 0 FK · 0 CHECK · ID 34203272 · son DDL 2023-04-06

İndeksler — `PK__RefItemUpgradeNReinforceRatio` (RatioType, RatioSubType) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._EditItemUpgradeNReinforceRatio`, `dbo._InsertRefItemUpgradeNReinforceRatio`, `dbo._LoadItemUpgradeNReinforceRatio`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1794925566"></a>
### `dbo._RefLearnRecipeByReqType` · P3
107 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1794925566 · son DDL 2023-04-10

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._AddNewCharForEvent`, `dbo._MakeResultItem_By_Recipe`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o82203443"></a>
### `dbo._RefLevel` · İzle
150 satır · 32 KiB · 11 sütun · PK Lvl · 1 indeks · 0 FK · 0 CHECK · ID 82203443 · son DDL 2023-04-06

İndeksler — `PK__RefLevel` (Lvl) UQ O/Y ?/?

Yerel statik çağıran / başvuran (5) — `dbo._CalcCharExp`, `dbo._CalcInvestedSP_Mastery`, `dbo._Initialize_All_Skill`, `dbo._ResetAllSkill`, `dbo._SetExpOffsetRatio`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1050590931"></a>
### `dbo._RefMagicOpt` · İzle
656 satır · 304 KiB · 49 sütun · PK ID · 4 indeks · 0 FK · 0 CHECK · ID 1050590931 · son DDL 2023-05-17

İndeksler — `PK__RefMagicOpt` (ID) UQ O/Y ?/? / `IX__RefMagicOpt` (MOptName128, MLevel) UQ O/Y ?/? / `IX__RefMagicOpt_MLevel` (MLevel) O/Y ?/? / `IX__RefMagicOpt_MOptName128` (MOptName128) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._WeeklyStatistics_ItemsGradeOptLvRareMagOpt`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o146203671"></a>
### `dbo._RefMagicOptAssign` · P3
74 satır · 24 KiB · 29 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 146203671 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o162203728"></a>
### `dbo._RefMagicOptAssignForTradeEquip` · P3
20 satır · 16 KiB · 29 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 162203728 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o178203785"></a>
### `dbo._RefMagicOptByItemOptLevel` · P3
1488 satır · 112 KiB · 5 sütun · PK — · 1 indeks · 2 FK · 0 CHECK · ID 178203785 · son DDL 2023-05-17

İndeksler — `IX__RefMagicOptByItemOptLevel` (RefMagicOptID, Link) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefMagicOptByItemOptLevel__RefAbilityByItemOptLevel` `Link` → `dbo._RefAbilityByItemOptLevel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o194203842"></a>
### `dbo._RefMagicOptByTitle` · P3
115 satır · 32 KiB · 3 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 194203842 · son DDL 2023-04-06

İndeksler — `IX__RefMagicOptByTitle` (TitleID, MagicOptID) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o210203899"></a>
### `dbo._RefMagicOptGroup` · P3
257 satır · 48 KiB · 11 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 210203899 · son DDL 2023-04-06

İndeksler — `IX__RefMagicOptGroup` (LinkID, MagicType, MOptID) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o226203956"></a>
### `dbo._RefMappingAlchemy_MK_Shop_With_NPC` · İzle
3 satır · 16 KiB · 3 sütun · PK NPC_CodeName,Shop_CodeName · 1 indeks · 0 FK · 0 CHECK · ID 226203956 · son DDL 2023-04-06

İndeksler — `PK_RefMappingAlchemy_MK_Shop_With_NPC` (NPC_CodeName, Shop_CodeName) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2133022780"></a>
### `dbo._RefMappingShopGroup` · İzle
146 satır · 32 KiB · 4 sütun · PK Country,RefShopGroupCodeName,RefShopCodeName · 1 indeks · 1 FK · 0 CHECK · ID 2133022780 · son DDL 2023-04-23

İndeksler — `PK__RefMappingShopGroup` (Country, RefShopGroupCodeName, RefShopCodeName) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._GetRefShopsLinkage`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o193539873"></a>
### `dbo._RefMappingShopWithTab` · İzle
165 satır · 32 KiB · 4 sütun · PK Country,RefShopCodeName,RefTabGroupCodeName · 1 indeks · 1 FK · 0 CHECK · ID 193539873 · son DDL 2023-04-23

İndeksler — `PK__RefMappingShopWithTab` (Country, RefShopCodeName, RefTabGroupCodeName) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._GetRefShopsLinkage`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o322204298"></a>
### `dbo._RefMonster_AssignedItemDrop` · P3
104 satır · 24 KiB · 26 sütun · PK — · 0 indeks · 2 FK · 0 CHECK · ID 322204298 · son DDL 2023-09-18

İndeksler — yok

- **P3 FK-IX** — `FK__RefMonster_AssignedItemDrop__RefObjCommon1` `RefItemID` → `dbo._RefObjCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefMonster_AssignedItemDrop__RefObjCommon` `RefMonsterID` → `dbo._RefObjCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o338204355"></a>
### `dbo._RefMonster_AssignedItemRndDrop` · P3
407 satır · 72 KiB · 10 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 338204355 · son DDL 2023-09-18

İndeksler — `IX__RefMonster_AssignedItemRndDrop` (RefItemGroupID, RefMonsterID) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefMonster_AssignedItemRndDrop__RefObjCommon` `RefMonsterID` → `dbo._RefObjCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o354204412"></a>
### `dbo._RefMuhanMonsterTransMask` · P3
16 satır · 16 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 354204412 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o370204469"></a>
### `dbo._RefMuhanMonsterWave` · P3
160 satır · 24 KiB · 15 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 370204469 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o386204526"></a>
### `dbo._RefNewTrade_RewardItem` · P3
6 satır · 16 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 386204526 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o402204583"></a>
### `dbo._RefNewTrade_RewardRatio` · P3
9 satır · 16 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 402204583 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o418204640"></a>
### `dbo._RefNonSplitItem` · P3
91 satır · 16 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 418204640 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1936166093"></a>
### `dbo._RefObjChar` · İzle
15385 satır · 5264 KiB · 81 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1936166093 · son DDL 2023-09-18

İndeksler — `PK__Char` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (13) — `dbo._ADD_BADGE_ITEM_CHEST_CT_FORTRESS_OCCUPY_GUILDMEMBER`, `dbo._ASSIGN_GM_EQUIPS`, `dbo._AddNewChar`, `dbo._ExchangeTestClientData`, `dbo._InitSiegeFortressStruct`, `dbo._InitializeSiegeFortressStruct`, `dbo._InsertSiegeFortressStruct`, `dbo._RankRefresh`, `dbo._ResetSiegeFortressStruct`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._SiegeFortressResetStruct_NoTx`, `dbo._SiegeFortressResetTempStruct_NoTx`, `dbo._SilkItemRepair_Exp_N_Pet_For_Global`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o466204811"></a>
### `dbo._RefObjCharExtraSkill` · İzle
13 satır · 16 KiB · 22 sütun · PK CharID · 1 indeks · 0 FK · 0 CHECK · ID 466204811 · son DDL 2023-04-06

İndeksler — `PK__RefObjCharExtraSkill` (CharID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o498204925"></a>
### `dbo._RefObjCharGrow` · İzle
31 satır · 16 KiB · 11 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 498204925 · son DDL 2023-04-06

İndeksler — `PK__RefObjCharGrow` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._NewPet_Evolution`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1776165523"></a>
### `dbo._RefObjCommon` · İzle
46444 satır · 19168 KiB · 58 sütun · PK ID · 2 indeks · 0 FK · 0 CHECK · ID 1776165523 · son DDL 2023-09-18

İndeksler — `PK__RefObjCommon` (ID) UQ O/Y ?/? / `IX_RefObjCommon_CodeName` (CodeName128) O/Y ?/?

Yerel statik çağıran / başvuran (96) — `dbo.QUERY_EXTRACT_EU_CHARACTER_MASTERY`, `dbo.STATISTICS_COUNT_OPT_GRADE_RARE_ITEM`, `dbo.STATISTICS_ITEM_COUNT`, `dbo.TimeService`, `dbo._ADD_BADGE_ITEM_CHEST_CT_FORTRESS_OCCUPY_GUILDMEMBER`, `dbo._ADD_ITEM_EXTERN`, `dbo._ADD_ITEM_EXTERN_CHEST`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT2`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT_TEMP`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FULL_DATA`, `dbo._ADD_ITEM_EXTERN_CHEST_FGT2`, `dbo._ADD_ITEM_EXTERN_CHEST_FGT_TEMP`, `dbo._ADD_ITEM_EXTERN_FOR_EVENT`, `dbo._ADD_SOMETHING_FOR_JCPLANET`, `dbo._ASSIGN_GM_EQUIPS`, `dbo._AddLogUnique`, `dbo._AddNewChar`, `dbo._AddPremiumItemToChest`, `dbo._CASHITEM_STATISTIC_BY_CHANNELING`, `dbo._CASHITEM_STATISTIC_BY_CHANNELING_OLD`, `dbo._CASHITEM_STATISTIC_OLD`, `dbo._CheckTradeConflict_UnregisterUserJob`, `dbo._ConvertPremiumExpTime`, `dbo._DeleteCharCOS`, `dbo._DeleteCharPermanently_NoTX`, `dbo._DeleteCharTemporal`, `dbo._DeleteItemChest`, `dbo._EXCHANGE_ITEM_BY_COUPON`, `dbo._ExchangeTestClientData`, `dbo._FN_ADD_INITIAL_INVENTORY_ITEM`, `dbo._FindRefObjCommonID`, `dbo._GetCharItemPoints`, `dbo._GetCharItemPoints_test`, `dbo._GetNPCPosByCodeName`, `dbo._GetNeededSlotCountByBuyPackageItem`, `dbo._GetObjCountry`, `dbo._GetRefShopsLinkage`, `dbo._GetSroMacroData_Skill`, `dbo._InitSiegeFortressStruct`, `dbo._InitializeFreeAccessBanLvl`, `dbo._InitializeSiegeFortressStruct`, `dbo._Initialize_All_Skill`, `dbo._InsertEntryTicketWinnerList`, `dbo._InsertRefClassUpgradeEquipItem`, `dbo._InsertSiegeFortressStruct`, `dbo._MakeResultItem_By_Recipe`, `dbo._OPEN_MARKET_STATISTIC`, `dbo._QueryStatics_CharLastLogoutRealTime`, `dbo._QueryStatics_GetLevelRank`, `dbo._QueryStatics_LevelDistribution`, `dbo._Query_Statistics_Gacha_AllShard`, `dbo._Query_Statistics_Gacha_AllShard_Channeling`, `dbo._RIGID_ADD_ITEM_BY_CHARNAME`, `dbo._RIGID_ADD_ITEM_BY_CHARNAME_CASH`, `dbo._RankRefresh`, `dbo._RentItemRepair`, `dbo._ResetAllSkillByCountry`, `dbo._ResetCharPos`, `dbo._ResetSiegeFortressStruct`, `dbo._ResolveFellowPetState_Chest_GuildChest`, `dbo._Reward_3Job_Related_Item`, `dbo._SEEK_N_DESTROY_ITEM_FAST`, `dbo._SEEK_N_DESTROY_ITEM_N_PAY_GOLD`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._SMC_ADD_ITEM`, `dbo._SMC_CASHITEM_PERLEVEL_OLD`, `dbo._SMC_EDIT_ITEM`, `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA`, `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA_test`, `dbo._STRG_ADD_LINKED_STORAGE`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_CHECKITEM_CANBE_EQUIPED`, `dbo._STRG_DEL_ITEM_BOUND_DATA_NoTX`, `dbo._STRG_EQUIP_ITEM_UPGRADE`, `dbo._STRG_ITEM_CLASS_UPGRADE`, `dbo._SearchBuyCashItemList_By_WebItemMall`, `dbo._SelectRandomEquip`, `dbo._SiegeFortressCollectForgedItem`, `dbo._SiegeFortressFinished`, `dbo._SiegeFortressResetStruct_NoTx`, `dbo._SiegeFortressResetTempStruct_NoTx`, `dbo._SiegeFortressTempFinished`, `dbo._SilkItemRepair_Exp_N_Pet_For_Global`, `dbo._SilkRentItemRepair`, `dbo._StatisticsForGacha_Temp`, `dbo._UpdateBuyCashItemList_By_WebItemMall_Old`, `dbo._UpdateTradeConflictJobWeekly`, `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`, `dbo._WeeklyStatistics`, `dbo._WeeklyStatistics_Gacha`, `dbo._WeeklyStatistics_GachaWithChanneling`, `dbo._WeeklyStatistics_ItemsGradeOptLvRareMagOpt`, `dbo._WeeklyStatistics_SystemItemExchange`, `dbo.__TraceRareItem`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1552164725"></a>
### `dbo._RefObjItem` · İzle
30912 satır · 16136 KiB · 105 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1552164725 · son DDL 2023-09-18

İndeksler — `PK__RefObjItem` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (24) — `dbo._ADD_ITEM_EXTERN`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT2`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT_TEMP`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FULL_DATA`, `dbo._ADD_ITEM_EXTERN_FOR_EVENT`, `dbo._AddNewChar`, `dbo._ConvertPremiumExpTime`, `dbo._FN_ADD_INITIAL_INVENTORY_ITEM`, `dbo._GetCharItemPoints`, `dbo._GetCharItemPoints_test`, `dbo._InitializeFreeAccessBanLvl`, `dbo._Initialize_All_Skill`, `dbo._MakeResultItem_By_Recipe`, `dbo._RIGID_ADD_ITEM_BY_CHARNAME`, `dbo._RIGID_ADD_ITEM_BY_CHARNAME_CASH`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._SMC_ADD_ITEM`, `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA`, `dbo._STRG_ADD_ITEMS_FROM_WEB_ITEM_DATA_test`, `dbo._STRG_EQUIP_ITEM_UPGRADE`, `dbo._SelectRandomEquip`, `dbo._WeeklyStatistics`, `dbo._WeeklyStatistics_ItemsGradeOptLvRareMagOpt`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o179635833"></a>
### `dbo._RefObjStruct` · İzle
141 satır · 16 KiB · 2 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 179635833 · son DDL 2023-07-02

İndeksler — `PK__RefObjStruct` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1179971380"></a>
### `dbo._RefOptionalTeleport` · İzle
59 satır · 16 KiB · 20 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1179971380 · son DDL 2023-04-18

İndeksler — `IX_RefOptionalTeleport` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1073543008"></a>
### `dbo._RefPackageItem` · P3
4816 satır · 1200 KiB · 17 sütun · PK ID,Country · 1 indeks · 1 FK · 0 CHECK · ID 1073543008 · son DDL 2023-04-23

İndeksler — `PK__RefPackageItem` (ID, Country) UQ O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo._CASHITEM_STATISTIC`, `dbo._SMC_CASHITEM_PERLEVEL`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._STRG_ADD_PACKAGEITEM_WITH_STOCKQUANTITY`

- **P3 FK-IX** — `FK__RefPackageItem__RefShopObject` `Country` → `dbo._RefShopObject` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o722205723"></a>
### `dbo._RefPath` · P3
63 satır · 48 KiB · 9 sütun · PK ID · 3 indeks · 3 FK · 0 CHECK · ID 722205723 · son DDL 2023-04-06

İndeksler — `PK__RefPath__ID` (ID) UQ O/Y ?/? / `UK__RefPath__Codename` (Codename) UQ O/Y ?/? / `UK__RefPath__Name` (Name) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefPath_BehaviorTypeOnMasterDead__RefPath_Const__Codename` `BehaviorTypeOnMasterDead` → `dbo._RefPath_Const` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefPath_ObjectType__RefPath_Const__Codename` `ObjectType` → `dbo._RefPath_Const` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefPath_RespawnType__RefPath_Const__Codename` `RespawnType` → `dbo._RefPath_Const` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o754205837"></a>
### `dbo._RefPath_Config_Type` · İzle
9 satır · 16 KiB · 2 sütun · PK ConfigCodename · 1 indeks · 0 FK · 0 CHECK · ID 754205837 · son DDL 2023-04-06

İndeksler — `PK__RefPath_Config_Type__Codename` (ConfigCodename) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o786205951"></a>
### `dbo._RefPath_Const` · İzle
7 satır · 16 KiB · 3 sütun · PK Codename · 1 indeks · 0 FK · 0 CHECK · ID 786205951 · son DDL 2023-04-06

İndeksler — `PK__RefPath_Const__Codename` (Codename) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o818206065"></a>
### `dbo._RefPath_Flock` · P3
63 satır · 16 KiB · 3 sütun · PK ID · 1 indeks · 1 FK · 0 CHECK · ID 818206065 · son DDL 2023-04-06

İndeksler — `PK__RefPath_Flock__ID` (ID) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefPath_Flock__RefPath__ID` `PathID` → `dbo._RefPath` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o850206179"></a>
### `dbo._RefPath_FlockMember` · P3
294 satır · 32 KiB · 9 sütun · PK ID · 1 indeks · 1 FK · 0 CHECK · ID 850206179 · son DDL 2023-04-06

İndeksler — `PK__RefPath_FlockMember__ID` (ID) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefPath_Flock__RefFLock__ID` `FlockID` → `dbo._RefPath_Flock` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o882206293"></a>
### `dbo._RefPath_Position` · P3
1534 satır · 144 KiB · 9 sütun · PK ID · 1 indeks · 2 FK · 0 CHECK · ID 882206293 · son DDL 2023-04-06

İndeksler — `PK__RefPath_Position__ID` (ID) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefPath_Position__RefPath_Position_Config_Group__ID` `ConfigGroupID` → `dbo._RefPath_Position_Config_Group` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefPath_Position__RefPath__ID` `PathID` → `dbo._RefPath` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o914206407"></a>
### `dbo._RefPath_Position_Config` · P3
31 satır · 16 KiB · 6 sütun · PK ID · 1 indeks · 2 FK · 0 CHECK · ID 914206407 · son DDL 2023-04-06

İndeksler — `PK__RefPath_Position_Config__ID` (ID) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefPath_Position_Config__RefPath_Config_Type__ConfigCodename` `ConfigCodename` → `dbo._RefPath_Config_Type` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefPath_Position_Config__RefPath_Position_Config_Group__ID` `ConfigGroupID` → `dbo._RefPath_Position_Config_Group` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o946206521"></a>
### `dbo._RefPath_Position_Config_Group` · İzle
31 satır · 32 KiB · 2 sütun · PK ID · 2 indeks · 0 FK · 0 CHECK · ID 946206521 · son DDL 2023-04-06

İndeksler — `PK__RefPath_Position_Config_Group__ID` (ID) UQ O/Y ?/? / `UK__RefPath_Position_Config_Group__GroupCodename` (GroupCodename) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o254064091"></a>
### `dbo._RefPricePolicyOfItem` · P3
7288 satır · 952 KiB · 15 sütun · PK RefPackageItemCodeName,PaymentDevice,Country · 1 indeks · 1 FK · 0 CHECK · ID 254064091 · son DDL 2023-04-23

İndeksler — `PK__RefPricePolicyOfItem` (RefPackageItemCodeName, PaymentDevice, Country) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._IsValidPaymentDeviceOfPackageItemCost`, `dbo._STRG_ADD_PACKAGEITEM_CORE`

- **P3 FK-IX** — `FK__RefPricePolicyOfItem__RefShopObject` `Country` → `dbo._RefShopObject` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1010206749"></a>
### `dbo._RefQuest` · İzle
1779 satır · 344 KiB · 11 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1010206749 · son DDL 2023-04-21

İndeksler — `PK__RefQuest` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo._AddNewChar`, `dbo._AddNewCharForEvent`, `dbo._InsertEndQuestinCharByName`, `dbo._InsertQuestinCharByName`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1026206806"></a>
### `dbo._RefQuestReward` · İzle
1258 satır · 152 KiB · 26 sütun · PK QuestID · 1 indeks · 0 FK · 0 CHECK · ID 1026206806 · son DDL 2023-04-21

İndeksler — `PK__RefQuestReward_1` (QuestID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._CheckTradeConflict_UnregisterUserJob`, `dbo._UnregisterTradeConflict_UserJob`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1058206920"></a>
### `dbo._RefQuestRewardGrade` · İzle
30 satır · 16 KiB · 8 sütun · PK QuestID · 1 indeks · 0 FK · 0 CHECK · ID 1058206920 · son DDL 2023-04-06

İndeksler — `PK__RefQuestRewardGrade` (QuestID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1090207034"></a>
### `dbo._RefQuestRewardItems` · P3
888 satır · 104 KiB · 16 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1090207034 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o136491665"></a>
### `dbo._RefRegion` · İzle
3333 satır · 408 KiB · 21 sütun · PK wRegionID · 1 indeks · 0 FK · 0 CHECK · ID 136491665 · son DDL 2023-04-20

İndeksler — `PK__RefRegion` (wRegionID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo.SP_UpdateRefNest`, `dbo._LinkRefRegions`, `dbo._MoveRegionCoordSpace`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1138207205"></a>
### `dbo._RefRegionBindAssocServer` · P3
66 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1138207205 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._LinkRefRegions`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1154207262"></a>
### `dbo._RefRegionBindOptionalFunction` · P3
663 satır · 56 KiB · 3 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1154207262 · son DDL 2023-04-06

İndeksler — `IX__RefRegionBindOptionalFunction` (RegionID, WorldID) O/Y ?/?

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1170207319"></a>
### `dbo._RefRegionEnterCheckLevel` · İzle
12 satır · 16 KiB · 4 sütun · PK ContinentName,AreaName · 1 indeks · 0 FK · 0 CHECK · ID 1170207319 · son DDL 2023-04-06

İndeksler — `KEY_RefRegionEnterCheckLevel` (ContinentName, AreaName) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1202207433"></a>
### `dbo._RefReinforceLimitDegree` · P3
44 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1202207433 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1218207490"></a>
### `dbo._RefRentItem` · P2
801 satır · 160 KiB · 14 sütun · PK RentCodeName,RefItemID · 2 indeks · 0 FK · 1 CHECK · ID 1218207490 · son DDL 2023-04-06

İndeksler — `PK__RefRentItem` (RentCodeName, RefItemID) UQ O/Y ?/? / `UQ___RefRent__225D89DC8BC1FF0D` (RentCodeName) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._EXCHANGE_ITEM_BY_COUPON`, `dbo._ExistsServiceOffRentItem`

- **P2 KISIT** — `CK___RefRentI__RentT__694925B6` güvenilir işaretli değil. İhlalleri say, temiz kopyada yeniden doğrula.

<a id="o1250207604"></a>
### `dbo._RefRewardPackageItems` · P3
576 satır · 24 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1250207604 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1266207661"></a>
### `dbo._RefRewardPolicyToBuyScrapItem` · P3
1 satır · 32 KiB · 18 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 1266207661 · son DDL 2023-04-06

İndeksler — `IX__RefRewardPolicyToBuyScrapItem` (Country, Cash, TypeID1, TypeID2, TypeID3, TypeID4, RefItemCodeName, AcceptOrReject, FourCC) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1282207718"></a>
### `dbo._RefRewardPolicyToSellPackageItem` · P3
1 satır · 32 KiB · 13 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 1282207718 · son DDL 2023-04-06

İndeksler — `IX__RefRewardPolicyToSellPackageItem` (Country, RefPackageItemCodeName, FourCC) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1298207775"></a>
### `dbo._RefRewardPolicyToSellScrapItem` · P3
1 satır · 32 KiB · 18 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 1298207775 · son DDL 2023-04-06

İndeksler — `IX__RefRewardPolicyToSellScrapItem` (Country, Cash, TypeID1, TypeID2, TypeID3, TypeID4, RefItemCodeName, AcceptOrReject, FourCC) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1314207832"></a>
### `dbo._RefRnd_MagicOpt` · P3
58 satır · 24 KiB · 24 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1314207832 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1330207889"></a>
### `dbo._RefRnd_MagicOpt_NumRatio` · P3
4 satır · 16 KiB · 13 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1330207889 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1346207946"></a>
### `dbo._RefRollBook` · İzle
48 satır · 16 KiB · 20 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1346207946 · son DDL 2023-04-06

İndeksler — `PK__RefRollBook` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1378208060"></a>
### `dbo._RefRollBook_PayItemList` · İzle
291 satır · 48 KiB · 14 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1378208060 · son DDL 2023-04-06

İndeksler — `PK__RefRollBook_PayItemList` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1410208174"></a>
### `dbo._RefScheduleDefine` · İzle
50 satır · 16 KiB · 3 sütun · PK ScheduleDefineIdx · 1 indeks · 0 FK · 0 CHECK · ID 1410208174 · son DDL 2023-04-06

İndeksler — `PK___RefSche__459BFB6F752A6AEF` (ScheduleDefineIdx) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._InsertDefaultScheduleSetting`, `dbo._InsertSchedule_AllShard`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o862066257"></a>
### `dbo._RefScrapOfPackageItem` · P2
4607 satır · 1224 KiB · 29 sütun · PK — · 0 indeks · 1 FK · 0 CHECK · ID 862066257 · son DDL 2023-04-23

İndeksler — yok

Yerel statik çağıran / başvuran (5) — `dbo._GetNeededSlotCountByBuyPackageItem`, `dbo._GetRefShopsLinkage`, `dbo._GetScrapItemCount`, `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._WeeklyStatistics`

- **P2 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.
- **P3 FK-IX** — `FK__RefScrapOfPackageItem__RefShopObject` `Country` → `dbo._RefShopObject` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1458208345"></a>
### `dbo._RefServerEvent` · İzle
7 satır · 32 KiB · 14 sütun · PK ID · 2 indeks · 0 FK · 0 CHECK · ID 1458208345 · son DDL 2023-04-06

İndeksler — `PK___RefServ__3214EC27E4779DF8` (ID) UQ O/Y ?/? / `IX_RefServerEvent_Name` (Name) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._InitializeServerEvent`, `dbo._InsertServerEvent`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1490208459"></a>
### `dbo._RefServerEventReward` · P2
105 satır · 16 KiB · 7 sütun · PK RewardID · 1 indeks · 1 FK · 0 CHECK · ID 1490208459 · son DDL 2023-04-06

İndeksler — `PK___RefServ__825015994A6F83F0` (RewardID) UQ O/Y ?/?

- **P2 KISIT** — `FK__RefServerEventReward__RefServerEvent` güvenilir işaretli değil. İhlalleri say, temiz kopyada yeniden doğrula.
- **P3 FK-IX** — `FK__RefServerEventReward__RefServerEvent` `OwnerServerEventID` → `dbo._RefServerEvent` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1522208573"></a>
### `dbo._RefServerEventReward_ExpUPForPlayers` · P3
4 satır · 16 KiB · 7 sütun · PK — · 0 indeks · 1 FK · 0 CHECK · ID 1522208573 · son DDL 2023-04-06

İndeksler — yok

- **P3 FK-IX** — `FK__RefServerEventReward_ExpUPForPlayers__RefServerEventReward` `OwnerRewardID` → `dbo._RefServerEventReward` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1538208630"></a>
### `dbo._RefServerEventReward_SpawnMonster` · P3
100 satır · 16 KiB · 5 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 1538208630 · son DDL 2023-04-06

İndeksler — `IX_RefServerEventReward_SpawnMonster` (OwnerRewardID) O/Y ?/?

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1554208687"></a>
### `dbo._RefSetItemGroup` · P3
42 satır · 32 KiB · 18 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1554208687 · son DDL 2023-04-06

İndeksler — `IX__RefSetItemGroup` (ID) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1570208744"></a>
### `dbo._RefShardContentConfig` · İzle
107 satır · 48 KiB · 6 sütun · PK ID · 2 indeks · 0 FK · 0 CHECK · ID 1570208744 · son DDL 2023-04-06

İndeksler — `IX__RefShardContentService` (CodeName128) UQ O/Y ?/? / `PK__RefShardContentConfig` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._DeletedCharNameForReuse`, `dbo._DeletedCharNameForReuse_1`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o33539303"></a>
### `dbo._RefShop` · P3
117 satır · 32 KiB · 12 sütun · PK ID,Country · 1 indeks · 1 FK · 0 CHECK · ID 33539303 · son DDL 2023-04-23

İndeksler — `PK__RefShop_renewal` (ID, Country) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._GetRefShopsLinkage`, `dbo._InsertQuotation`

- **P3 FK-IX** — `FK__RefShop__RefShopObject` `Country` → `dbo._RefShopObject` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o721541754"></a>
### `dbo._RefShopGoods` · İzle
5139 satır · 800 KiB · 14 sütun · PK Country,RefTabCodeName,RefPackageItemCodeName · 1 indeks · 1 FK · 0 CHECK · ID 721541754 · son DDL 2023-04-23

İndeksler — `PK__RefShopGoods_renewal` (Country, RefTabCodeName, RefPackageItemCodeName) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._GetRefShopsLinkage`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o289540215"></a>
### `dbo._RefShopGroup` · İzle
148 satır · 32 KiB · 13 sütun · PK Country,ID,RefNPCCodeName · 1 indeks · 1 FK · 0 CHECK · ID 289540215 · son DDL 2023-04-23

İndeksler — `PK__RefShopGroup_renewal` (Country, ID, RefNPCCodeName) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._GetRefShopsLinkage`, `dbo._STRG_ADD_PACKAGEITEM_WITH_STOCKQUANTITY`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o241540044"></a>
### `dbo._RefShopItemGroup` · İzle
91 satır · 16 KiB · 4 sütun · PK GroupID · 1 indeks · 0 FK · 0 CHECK · ID 241540044 · son DDL 2023-04-23

İndeksler — `PK__RefShopItemGroup` (GroupID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1730209314"></a>
### `dbo._RefShopItemStockPeriod` · P3
0 satır · 0 KiB · 8 sütun · PK Country,RefShopGroupCodeName,RefPackageItemCodeName · 1 indeks · 0 FK · 0 CHECK · ID 1730209314 · son DDL 2023-04-06

İndeksler — `PK__RefShopItemStockQuantity` (Country, RefShopGroupCodeName, RefPackageItemCodeName) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1762209428"></a>
### `dbo._RefShopObject` · İzle
1 satır · 16 KiB · 2 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1762209428 · son DDL 2023-06-29

İndeksler — `PK__RefShopObject` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o257540101"></a>
### `dbo._RefShopTab` · P3
375 satır · 56 KiB · 6 sütun · PK ID,Country · 1 indeks · 1 FK · 0 CHECK · ID 257540101 · son DDL 2023-04-23

İndeksler — `PK__RefShopTab_renewal` (ID, Country) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._FindRefShopTab`, `dbo._GetRefShopsLinkage`

- **P3 FK-IX** — `FK__RefShopTab__RefShopObject` `Country` → `dbo._RefShopObject` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o449540785"></a>
### `dbo._RefShopTabGroup` · P3
153 satır · 32 KiB · 5 sütun · PK ID,Country · 1 indeks · 1 FK · 0 CHECK · ID 449540785 · son DDL 2023-04-23

İndeksler — `PK__RefShopTabGroup` (ID, Country) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefShopTabGroup__RefShopObject1` `Country` → `dbo._RefShopObject` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1858209770"></a>
### `dbo._RefSiegeBlessBuff` · İzle
11 satır · 48 KiB · 6 sütun · PK BlessID · 3 indeks · 2 FK · 0 CHECK · ID 1858209770 · son DDL 2023-09-18

İndeksler — `PK___RefSieg__363DD5C5375CAF7C_copy1` (BlessID) UQ O/Y ?/? / `IX_RefSiegeBlessBuff_FortressID_copy1` (FortressID) O/Y ?/? / `IX_RefSiegeBlessBuff_RefBlessBuffID_copy1` (RefBlessBuffID) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._SiegeFortressEngageBlessBuff`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1890209884"></a>
### `dbo._RefSiegeDungeon` · İzle
4 satır · 16 KiB · 6 sütun · PK FortressID · 1 indeks · 0 FK · 0 CHECK · ID 1890209884 · son DDL 2023-04-06

İndeksler — `PK___RefSieg__0657D1777E593C4A_copy1` (FortressID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._SiegeFortressEntryDungeon`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1922209998"></a>
### `dbo._RefSiegeFortress` · İzle
7 satır · 16 KiB · 14 sütun · PK FortressID · 1 indeks · 0 FK · 0 CHECK · ID 1922209998 · son DDL 2023-04-06

İndeksler — `PK__RefSiegeFortress` (FortressID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (8) — `dbo._ADD_BADGE_ITEM_CHEST_CT_FORTRESS_OCCUPY_GUILDMEMBER`, `dbo._CalcServerGoldStatistics`, `dbo._InitializeSiegeFortressStruct`, `dbo._InsertSiegeFortress`, `dbo._InsertSiegeFortressStruct`, `dbo._ResetSiegeFortressStruct`, `dbo._SiegeFortressStatusUpdateForWeb`, `dbo._UpdateSiegeFortressTaxRatio`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1954210112"></a>
### `dbo._RefSiegeFortressBattleRank` · İzle
6 satır · 16 KiB · 6 sütun · PK RankLvl · 1 indeks · 0 FK · 0 CHECK · ID 1954210112 · son DDL 2023-04-06

İndeksler — `PK__RefSiegeFortressBattleRank` (RankLvl) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1986210226"></a>
### `dbo._RefSiegeFortressGuard` · İzle
11200 satır · 216 KiB · 3 sütun · PK FortressID,GuardRefObjID · 1 indeks · 0 FK · 0 CHECK · ID 1986210226 · son DDL 2023-04-06

İndeksler — `PK__RefSiegeFortressGuard_copy1` (FortressID, GuardRefObjID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2018210340"></a>
### `dbo._RefSiegeFortressItemForge` · İzle
188 satır · 16 KiB · 6 sütun · PK FortressID,RefItemID · 1 indeks · 0 FK · 0 CHECK · ID 2018210340 · son DDL 2023-04-06

İndeksler — `PK__RefSiegeFortressItemForge_copy1` (FortressID, RefItemID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2050210454"></a>
### `dbo._RefSiegeFortressRewards` · P3
8 satır · 32 KiB · 5 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 2050210454 · son DDL 2023-04-06

İndeksler — `IX__RefSiegeFortressRewards_FortressID_copy1` (FortressID) O/Y ?/?

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2066210511"></a>
### `dbo._RefSiegeLvlSummonMonster` · İzle
560 satır · 32 KiB · 3 sütun · PK RefObjID · 1 indeks · 0 FK · 0 CHECK · ID 2066210511 · son DDL 2023-04-06

İndeksler — `PK__RefSiegeLvlSummonMonster` (RefObjID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2098210625"></a>
### `dbo._RefSiegeQuest` · İzle
12 satır · 32 KiB · 6 sütun · PK QuestID · 2 indeks · 0 FK · 0 CHECK · ID 2098210625 · son DDL 2023-04-06

İndeksler — `PK___RefSieg__B6619ACB141AAC02` (QuestID) UQ O/Y ?/? / `IX_RefSiegeQuest_QuestName` (QuestName) O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2130210739"></a>
### `dbo._RefSiegeQuestReward` · P3
19 satır · 32 KiB · 5 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 2130210739 · son DDL 2023-04-06

İndeksler — `IX_RefSiegeQuestReward_QuestID` (QuestID) O/Y ?/?

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2146210796"></a>
### `dbo._RefSiegeStructUpgrade` · P3
132 satır · 24 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2146210796 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._SiegeFortressResetTempStruct_NoTx`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o300684269"></a>
### `dbo._RefSkill` · İzle
38006 satır · 21616 KiB · 118 sütun · PK ID · 2 indeks · 0 FK · 0 CHECK · ID 300684269 · son DDL 2023-09-18

İndeksler — `PK___RefSkill__01C9240F` (ID) UQ O/Y ?/? / `IX_RefSkill_BasicCode` (Basic_Code) O/Y ?/?

Yerel statik çağıran / başvuran (8) — `dbo.SP_InsertRefAISkill`, `dbo._CalcInvestedSP_Skill`, `dbo._CalcWithdrawGold_Skill`, `dbo._GetRefSkillID`, `dbo._Initialize_All_Skill`, `dbo._ResetAllSkill`, `dbo._SilkItemRepair_Exp_N_Pet_For_Global`, `dbo._UnregisterTradeConflict_UserJob`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o46727319"></a>
### `dbo._RefSkillByItemOptLevel` · P3
918 satır · 64 KiB · 2 sütun · PK — · 1 indeks · 2 FK · 0 CHECK · ID 46727319 · son DDL 2023-09-18

İndeksler — `IX__RefSkillByItemOptLevel` (RefSkillID, Link) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefSkillByItemOptLevel__RefAbilityByItemOptLevel` `Link` → `dbo._RefAbilityByItemOptLevel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o62727376"></a>
### `dbo._RefSkillGroup` · İzle
1177 satır · 72 KiB · 2 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 62727376 · son DDL 2023-04-06

İndeksler — `PK___RefSkil__3214EC27E167EFD0` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._GetRefSkillGroupID`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o94727490"></a>
### `dbo._RefSkillMastery` · İzle
19 satır · 16 KiB · 3 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 94727490 · son DDL 2023-04-06

İndeksler — `PK__Tab_RefSkillMast__23DE44F1` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o126727604"></a>
### `dbo._RefSroMacro` · P3
1 satır · 16 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 126727604 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._InsertRefSroMacro`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o142727661"></a>
### `dbo._RefSupportItemByLevel` · P3
26 satır · 16 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 142727661 · son DDL 2023-07-12

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o158727718"></a>
### `dbo._RefSurvivalPVPBalance` · P3
22 satır · 16 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 158727718 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o174727775"></a>
### `dbo._RefSurvivalPvPOption` · P3
17 satır · 16 KiB · 6 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 174727775 · son DDL 2023-04-06

İndeksler — `IX__RefSurvivalPVPOption` (CodeName) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o206727889"></a>
### `dbo._RefSurvivalPVPRewards` · P3
15 satır · 16 KiB · 8 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 206727889 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o222727946"></a>
### `dbo._RefTeleLink` · P3
400 satır · 72 KiB · 23 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 222727946 · son DDL 2023-04-06

İndeksler — `IX__RefTeleLinks` (OwnerTeleport) O/Y ?/?

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o238728003"></a>
### `dbo._RefTeleport` · İzle
397 satır · 56 KiB · 16 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 238728003 · son DDL 2023-04-06

İndeksler — `PK__RefTeleport` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._ResetCharPos`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o270728117"></a>
### `dbo._RefTitle` · İzle
196 satır · 32 KiB · 8 sütun · PK TitleID · 1 indeks · 0 FK · 0 CHECK · ID 270728117 · son DDL 2023-04-06

İndeksler — `PK__RefTitle` (TitleID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._Achievement_InsertData`, `dbo._Achievement_ManageAchievement`, `dbo._InsertCharTitle`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o302728231"></a>
### `dbo._RefTradeConflict_Class` · P3
7 satır · 16 KiB · 9 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 302728231 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o318728288"></a>
### `dbo._RefTradeConflict_JobLevel` · P3
140 satır · 16 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 318728288 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._UpdateCharJobLevelOverCharacter`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o334728345"></a>
### `dbo._RefTradeConflict_PromotionReq` · P3
7 satır · 16 KiB · 8 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 334728345 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o350728402"></a>
### `dbo._RefTradeConflict_ReputationPoint` · P3
11 satır · 16 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 350728402 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o366728459"></a>
### `dbo._RefTreatItemOfShop` · P3
1 satır · 32 KiB · 19 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 366728459 · son DDL 2023-04-06

İndeksler — `IX__RefTreatItemOfShop` (Country, RefShopCodeName, Cash, TypeID1, TypeID2, TypeID3, TypeID4, RefItemCodeName, AcceptOrReject, FourCC) UQ O/Y ?/?

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1659973090"></a>
### `dbo._RefTrigger` · İzle
696 satır · 80 KiB · 7 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1659973090 · son DDL 2023-04-19

İndeksler — `PK__RefTrigger` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1691973204"></a>
### `dbo._RefTriggerAction` · P3
3005 satır · 224 KiB · 5 sütun · PK ID · 1 indeks · 1 FK · 0 CHECK · ID 1691973204 · son DDL 2023-04-19

İndeksler — `PK__RefTriggerAction` (ID) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefTriggerAction__RefTriggerCommon` `RefTriggerCommonID` → `dbo._RefTriggerCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1723973318"></a>
### `dbo._RefTriggerActionParam` · İzle
4531 satır · 488 KiB · 6 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1723973318 · son DDL 2023-04-19

İndeksler — `PK__RefTriggerActionParam` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1755973432"></a>
### `dbo._RefTriggerBindAction` · P3
3005 satır · 96 KiB · 4 sütun · PK ID · 1 indeks · 2 FK · 0 CHECK · ID 1755973432 · son DDL 2023-04-19

İndeksler — `PK__RefTriggerBindAction` (ID) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefTriggerBindAction__RefTriggerAction` `TriggerActionID` → `dbo._RefTriggerAction` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefTriggerBindAction__RefTrigger` `TriggerID` → `dbo._RefTrigger` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1787973546"></a>
### `dbo._RefTriggerBindCondition` · P3
696 satır · 40 KiB · 4 sütun · PK ID · 1 indeks · 2 FK · 0 CHECK · ID 1787973546 · son DDL 2023-04-19

İndeksler — `PK__RefTriggerBindCondition` (ID) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefTriggerBindCondition__RefTriggerCondition` `TriggerConditionID` → `dbo._RefTriggerCondition` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefTriggerBindCondition__RefTrigger` `TriggerID` → `dbo._RefTrigger` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1819973660"></a>
### `dbo._RefTriggerBindEvent` · P3
696 satır · 40 KiB · 4 sütun · PK ID · 1 indeks · 2 FK · 0 CHECK · ID 1819973660 · son DDL 2023-04-19

İndeksler — `PK__RefTriggerBindEvent` (ID) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefTriggerBindEvent__RefTriggerEvent` `TriggerEventID` → `dbo._RefTriggerEvent` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK__RefTriggerBindEvent__RefTrigger` `TriggerID` → `dbo._RefTrigger` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1851973774"></a>
### `dbo._RefTriggerCategory` · İzle
166 satır · 32 KiB · 5 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1851973774 · son DDL 2023-04-19

İndeksler — `PK__RefTriggerCategory` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1883973888"></a>
### `dbo._RefTriggerCategoryBindTrigger` · P3
696 satır · 40 KiB · 4 sütun · PK ID · 1 indeks · 1 FK · 0 CHECK · ID 1883973888 · son DDL 2023-04-19

İndeksler — `PK__RefTriggerCategoryBindTrigger` (ID) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefTriggerCategoryBindTrigger__RefTrigger` `TriggerID` → `dbo._RefTrigger` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1915974002"></a>
### `dbo._RefTriggerCommon` · İzle
38 satır · 16 KiB · 8 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1915974002 · son DDL 2023-04-19

İndeksler — `PK__RefTriggerCommon` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1947974116"></a>
### `dbo._RefTriggerCondition` · P3
696 satır · 88 KiB · 7 sütun · PK ID · 1 indeks · 1 FK · 0 CHECK · ID 1947974116 · son DDL 2023-04-19

İndeksler — `PK__RefTriggerCondition` (ID) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefTriggerCondition__RefTriggerCommon` `RefTriggerCommonID` → `dbo._RefTriggerCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1979974230"></a>
### `dbo._RefTriggerConditionParam` · İzle
725 satır · 96 KiB · 6 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1979974230 · son DDL 2023-04-19

İndeksler — `PK__RefTriggerConditionParam` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2011974344"></a>
### `dbo._RefTriggerEvent` · P3
703 satır · 32 KiB · 3 sütun · PK ID · 1 indeks · 1 FK · 0 CHECK · ID 2011974344 · son DDL 2023-04-19

İndeksler — `PK__RefTriggerEvent` (ID) UQ O/Y ?/?

- **P3 FK-IX** — `FK__RefTriggerEvent__RefTriggerCommon` `RefTriggerCommonID` → `dbo._RefTriggerCommon` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o2043974458"></a>
### `dbo._RefTriggerVariable` · P3
0 satır · 0 KiB · 7 sütun · PK ID · 1 indeks · 1 FK · 0 CHECK · ID 2043974458 · son DDL 2023-04-19

İndeksler — `PK__TriggerVariable` (ID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__RefTriggerVariable__RefTrigger` `BindTriggerID` → `dbo._RefTrigger` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o798729998"></a>
### `dbo._RefUIString_Mt` · İzle
170 satır · 40 KiB · 5 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 798729998 · son DDL 2023-04-06

İndeksler — `PK__RefDesignString_Mt` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o830730112"></a>
### `dbo._RefUpgradeEquipItem` · P2
7078 satır · 160 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 830730112 · son DDL 2023-04-06

İndeksler — yok

- **P2 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o846730169"></a>
### `dbo._RenameLog_Char` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 846730169 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._RenameCharNameByID`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o862730226"></a>
### `dbo._RenameLog_Guild` · P3
0 satır · 0 KiB · 3 sütun · PK OldName · 1 indeks · 0 FK · 0 CHECK · ID 862730226 · son DDL 2023-04-06

İndeksler — `PK__RenameLog_Guild` (OldName) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._RenameGuildName`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o894730340"></a>
### `dbo._RentItemInfo` · P3
0 satır · 0 KiB · 9 sütun · PK nItemDBID · 1 indeks · 0 FK · 0 CHECK · ID 894730340 · son DDL 2023-04-06

İndeksler — `PK__RentItemInfo` (nItemDBID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (14) — `dbo._ClearCOSEquipInvItems`, `dbo._ClearCOSInvItems`, `dbo._DelExpiredRentItemInStorage`, `dbo._EXCHANGE_ITEM_BY_COUPON`, `dbo._RentItemRepair`, `dbo._Rent_Info_Manager`, `dbo._SEEK_N_DESTROY_ITEM`, `dbo._SMC_DEL_ITEM`, `dbo._STRG_ALLOC_ITEM_NoTX`, `dbo._STRG_DEL_ITEM_NoTX`, `dbo._STRG_FREE_ITEM_LIST_NoTX`, `dbo._STRG_MERGE_ITEM`, `dbo._SilkRentItemRepair`, `dbo._WeeklyStatistics`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o926730454"></a>
### `dbo._RentItemRepairedLog` · P3
0 satır · 0 KiB · 9 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 926730454 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._RentItemRepair`, `dbo._SilkRentItemRepair`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o942730511"></a>
### `dbo._ResultOfPackageItemToMappingWithServerSide` · P3
0 satır · 0 KiB · 8 sütun · PK CharID,Slot,RefItemSerial64,RefItemDBID · 1 indeks · 0 FK · 0 CHECK · ID 942730511 · son DDL 2023-04-06

İndeksler — `PK__ResultOfPackageItemToMappingWithServerSide` (CharID, Slot, RefItemSerial64, RefItemDBID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._STRG_ADD_PACKAGEITEM_CORE`, `dbo._UPDATE_COST`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o974730625"></a>
### `dbo._RollBook_UserEventData` · P3
0 satır · 0 KiB · 4 sütun · PK UserJID,EventID · 1 indeks · 0 FK · 0 CHECK · ID 974730625 · son DDL 2023-04-06

İndeksler — `PK__RollBook_UserEventData` (UserJID, EventID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1006730739"></a>
### `dbo._RollBook_UserRollData` · P3
0 satır · 0 KiB · 3 sütun · PK UserJID,Year · 2 indeks · 0 FK · 0 CHECK · ID 1006730739 · son DDL 2023-04-06

İndeksler — `PK__RollBook_UserRollData` (UserJID, Year) UQ O/Y ?/? / `IX__RollBook_UserRollData` (UserJID, Year) O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1038730853"></a>
### `dbo._Schedule` · İzle
988 satır · 112 KiB · 18 sütun · PK ScheduleIdx · 1 indeks · 0 FK · 0 CHECK · ID 1038730853 · son DDL 2023-04-06

İndeksler — `PK___Schedule__5BB68720` (ScheduleIdx) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._InsertDefaultScheduleSetting`, `dbo._InsertSchedule`, `dbo._InsertSchedule_AllShard`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1070730967"></a>
### `dbo._ServerEvent` · P3
7 satır · 16 KiB · 4 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1070730967 · son DDL 2023-04-06

İndeksler — `IX_ServerEvent` (ID) O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._InitializeServerEvent`, `dbo._InsertServerEvent`, `dbo._UpdateServerEvent`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1086731024"></a>
### `dbo._ServerEventReward` · P3
0 satır · 0 KiB · 3 sütun · PK — · 2 indeks · 0 FK · 0 CHECK · ID 1086731024 · son DDL 2023-04-06

İndeksler — `IX_ServerEventReward_ServerEventID` (ServerEventID) O/Y ?/? / `IX_ServerEventReward_RewardID` (RewardID) O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo._DeleteServerEventReward`, `dbo._InitializeServerEvent`, `dbo._InsertServerEventReward`, `dbo._UpdateServerEventReward`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1102731081"></a>
### `dbo._ServerGoldStatistics` · İzle
1 satır · 32 KiB · 23 sütun · PK SG_IDX · 2 indeks · 0 FK · 0 CHECK · ID 1102731081 · son DDL 2023-04-06

İndeksler — `PK__ServerGoldStatistics_SG_IDX` (SG_IDX) UQ O/Y ?/? / `IE__ServerGoldStatistics_SG_EventTime` (SG_EventTime) O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._CalcServerGoldStatistics`, `dbo._QueryServerGoldStatistics`, `dbo._QueryServerGoldStatistics2`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1134731195"></a>
### `dbo._ShardDBInfo` · P3
2 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1134731195 · son DDL 2023-04-06

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1150731252"></a>
### `dbo._ShopItemStockQuantity` · P3
0 satır · 0 KiB · 6 sütun · PK Country,RefShopGroupCodeName,RefPackageItemCodeName · 1 indeks · 0 FK · 0 CHECK · ID 1150731252 · son DDL 2023-04-06

İndeksler — `PK__ShopItemStockQuantity` (Country, RefShopGroupCodeName, RefPackageItemCodeName) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._STRG_ADD_PACKAGEITEM_WITH_STOCKQUANTITY`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1182731366"></a>
### `dbo._Shuffle_Exploiters` · P3
0 satır · 0 KiB · 3 sütun · PK JID · 1 indeks · 0 FK · 0 CHECK · ID 1182731366 · son DDL 2023-04-06

İndeksler — `PK_Shuffle_Exploiters` (JID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo.S_SetShuffleCharList_Shuffle_Exploiters_backup`, `dbo._IncreaseExploitCount`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1214731480"></a>
### `dbo._Shuffle_Exploiters_BACKUP` · P3
0 satır · 0 KiB · 3 sütun · PK JID · 1 indeks · 0 FK · 0 CHECK · ID 1214731480 · son DDL 2023-04-06

İndeksler — `PK_Shuffle_Exploiters_BACKUP` (JID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo.S_SetShuffleCharList_Shuffle_Exploiters_backup`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1246731594"></a>
### `dbo._Shuffle_Exploiters_BAK_090804` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1246731594 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1262731651"></a>
### `dbo._Shuffle_ExploitersByIP` · P3
0 satır · 0 KiB · 3 sütun · PK IP · 1 indeks · 0 FK · 0 CHECK · ID 1262731651 · son DDL 2023-04-06

İndeksler — `PK_Shuffle_ExploitersByIP` (IP) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._IncreaseExploitCount`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1294731765"></a>
### `dbo._Shuffle_ExploitersByIP_BAK_090804` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1294731765 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1310731822"></a>
### `dbo._SiegeFortress` · İzle
4 satır · 32 KiB · 12 sütun · PK FortressID · 2 indeks · 1 FK · 0 CHECK · ID 1310731822 · son DDL 2023-04-06

İndeksler — `PK__SiegeFortress` (FortressID) UQ O/Y ?/? / `IX__SiegeFortress` (GuildID) O/Y ?/?

Yerel statik çağıran / başvuran (16) — `dbo._ADD_BADGE_ITEM_CHEST_CT_FORTRESS_OCCUPY_GUILDMEMBER`, `dbo._CalcServerGoldStatistics`, `dbo._FortressOccupyCountUpdate`, `dbo._FortressOccupyRewardFlagUpdate`, `dbo._GetFortressOccupyReward`, `dbo._InitializeSiegeFortressStruct`, `dbo._InsertSiegeFortress`, `dbo._QueryStatics_GoldAmount`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._SiegeFortressFinished`, `dbo._SiegeFortressHireNPC`, `dbo._SiegeFortressStatusUpdateForWeb`, `dbo._SiegeFortressTaxCollect`, `dbo._SiegeFortressTempFinished`, `dbo._UpdateSiegeFortressIntroduction`, `dbo._UpdateSiegeFortressTaxRatio`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1342731936"></a>
### `dbo._SiegeFortressBattleRecord` · P3
0 satır · 0 KiB · 6 sütun · PK FortressID,CharID · 1 indeks · 1 FK · 0 CHECK · ID 1342731936 · son DDL 2023-04-06

İndeksler — `PK__SiegeFortressBattleRecord` (FortressID, CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._SiegeFortressFinished`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1374732050"></a>
### `dbo._SiegeFortressItemForge` · P3
0 satır · 0 KiB · 6 sütun · PK FortressID,ItemRefID · 1 indeks · 1 FK · 0 CHECK · ID 1374732050 · son DDL 2023-04-06

İndeksler — `PK__SiegeFortressItemForge` (FortressID, ItemRefID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._SiegeFortressCollectForgedItem`, `dbo._SiegeFortressFinished`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1406732164"></a>
### `dbo._SiegeFortressObject` · P3
0 satır · 0 KiB · 11 sütun · PK ID · 2 indeks · 1 FK · 0 CHECK · ID 1406732164 · son DDL 2023-04-06

İndeksler — `PK__SiegeFortressObject` (ID) UQ O/Y ?/? / `IX__SiegeFortressObject` (FortressID) O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._AddSiegeFortressObject`, `dbo._SiegeFortressFinished`, `dbo._SiegeFortressTempFinished`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1438732278"></a>
### `dbo._SiegeFortressOccupyReward` · P3
2 satır · 16 KiB · 3 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1438732278 · son DDL 2023-04-06

İndeksler — `IX__SiegeFortressOccupyReward` (FortressID) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._FortressOccupyRewardForSMC`, `dbo._GetFortressOccupyReward`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1454732335"></a>
### `dbo._SiegeFortressRequest` · P3
0 satır · 0 KiB · 3 sütun · PK FortressID,GuildID · 1 indeks · 2 FK · 0 CHECK · ID 1454732335 · son DDL 2023-04-06

İndeksler — `PK__SiegeFortressRequest` (FortressID, GuildID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._Guild_DeleteGuild`, `dbo._SiegeFortressFinished`, `dbo._SiegeFortressRequestSiege`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK__SiegeFortressRequest__Guild` `GuildID` → `dbo._Guild` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1486732449"></a>
### `dbo._SiegeFortressStoneState` · P3
0 satır · 0 KiB · 3 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 1486732449 · son DDL 2023-04-06

İndeksler — `IX__SiegeFortressStoneState` (FortressID) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._SiegeFortressFinished`, `dbo._SiegeFortressTempFinished`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1502732506"></a>
### `dbo._SiegeFortressStruct` · P3
0 satır · 0 KiB · 7 sütun · PK — · 1 indeks · 1 FK · 0 CHECK · ID 1502732506 · son DDL 2023-04-06

İndeksler — `IX__SiegeFortressStruct` (FortressID) O/Y ?/?

Yerel statik çağıran / başvuran (9) — `dbo._InitSiegeFortressStruct`, `dbo._InitializeSiegeFortressStruct`, `dbo._InsertSiegeFortressStruct`, `dbo._ResetSiegeFortressStruct`, `dbo._SiegeFortressFinished`, `dbo._SiegeFortressResetStruct_NoTx`, `dbo._SiegeFortressResetTempStruct_NoTx`, `dbo._SiegeFortressStructInsert`, `dbo._SiegeFortressTempFinished`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1518732563"></a>
### `dbo._SilkItemRepairedLog` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1518732563 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._SilkItemRepair_Exp_N_Pet_For_Global`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1534732620"></a>
### `dbo._SroMacroConfigHunting` · P3
0 satır · 0 KiB · 11 sütun · PK CharID · 1 indeks · 0 FK · 0 CHECK · ID 1534732620 · son DDL 2023-04-06

İndeksler — `PK___SroMacr__AA7BC2553746D186` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._GetSroMacroData_Hunting`, `dbo._InsertCreateNewSroMacro_Hunting`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1550732677"></a>
### `dbo._SroMacroConfigPotion` · P3
0 satır · 0 KiB · 6 sütun · PK CharID · 1 indeks · 0 FK · 0 CHECK · ID 1550732677 · son DDL 2023-04-06

İndeksler — `PK___SroMacr__AA7BC255091840D5` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._GetSroMacroData_Potion`, `dbo._InsertCreateNewSroMacro_Potion`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1566732734"></a>
### `dbo._SroMacroConfigSkill` · P3
0 satır · 0 KiB · 11 sütun · PK CharID · 1 indeks · 0 FK · 0 CHECK · ID 1566732734 · son DDL 2023-04-06

İndeksler — `PK___SroMacr__AA7BC255258D9429` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._GetSroMacroData_Skill`, `dbo._InsertCreateNewSroMacro_Skill`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1582732791"></a>
### `dbo._StaticAvatar` · P3
0 satır · 0 KiB · 17 sütun · PK CharID · 1 indeks · 1 FK · 0 CHECK · ID 1582732791 · son DDL 2023-04-06

İndeksler — `PK__StaticAvatar` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo._AddNewChar`, `dbo._AddNewCharForEvent`, `dbo._DeleteCharData_NoTX`, `dbo._DeleteCharPermanently_NoTX`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1614732905"></a>
### `dbo._SupportGoldConfig` · P3
1 satır · 16 KiB · 16 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1614732905 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._Update_Gold_Control`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1630732962"></a>
### `dbo._SurvivalPVPHallOfFame_LastSurviving` · P3
0 satır · 0 KiB · 7 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1630732962 · son DDL 2023-04-06

İndeksler — `IX_HallOfFame_LastSurviving` (CharID, SeasonIndex, MatchingType) UQ O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo._GetSurvivalPVPHallOfFame_LastSurviving`, `dbo._GetSurvivalPVPHallOfFame_LastSurviving_ALL`, `dbo._GetSurvivalPVPHallOfFame_LastSurviving_Char_SMC`, `dbo._SurvivalPVPSeasonEndAndStart`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1646733019"></a>
### `dbo._SurvivalPVPHallOfFame_PartyMatching` · P3
0 satır · 0 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1646733019 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (4) — `dbo._GetSurvivalPVPHallOfFame_PartyMatching`, `dbo._GetSurvivalPVPHallOfFame_PartyMatching_ALL`, `dbo._GetSurvivalPVPHallOfFame_PartyMatching_Char_SMC`, `dbo._SurvivalPVPSeasonEndAndStart`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1662733076"></a>
### `dbo._SurvivalPVPRecord_LastSurviving` · P3
0 satır · 0 KiB · 7 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1662733076 · son DDL 2023-04-06

İndeksler — `IX_Record_LastSurviving` (CharID, SeasonIndex, MatchingType) UQ O/Y ?/?

Yerel statik çağıran / başvuran (5) — `dbo._AddSurvivalPVPRecord_LastSurviving`, `dbo._GetSurvivalPVPRecord_LastSurviving`, `dbo._GetSurvivalPVPRecord_LastSurviving_All`, `dbo._GetSurvivalPVPRecord_LastSurviving_Char_SMC`, `dbo._SurvivalPVPSeasonEndAndStart`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1678733133"></a>
### `dbo._SurvivalPVPRecord_LastSurvivingForReward` · P3
0 satır · 0 KiB · 6 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1678733133 · son DDL 2023-04-06

İndeksler — `IX_Record_LastSurvivingForReward` (CharID, SeasonIndex) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._AddSurvivalPVPRecord_LastSurviving`, `dbo._SurvivalPVPSeasonEndAndStart`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1694733190"></a>
### `dbo._SurvivalPVPRecord_PartyMatching` · P3
0 satır · 0 KiB · 7 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1694733190 · son DDL 2023-04-06

İndeksler — `IX_Record_PartyMatching` (CharID, SeasonIndex, MatchingType) UQ O/Y ?/?

Yerel statik çağıran / başvuran (7) — `dbo._AddSurvivalPVPRecord_PartyMatching`, `dbo._GetSurvivalPVPRecord_LastSurviving_Char`, `dbo._GetSurvivalPVPRecord_PartyMatching`, `dbo._GetSurvivalPVPRecord_PartyMatching_All`, `dbo._GetSurvivalPVPRecord_PartyMatching_Char`, `dbo._GetSurvivalPVPRecord_PartyMatching_Char_SMC`, `dbo._SurvivalPVPSeasonEndAndStart`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1710733247"></a>
### `dbo._SurvivalPVPRecord_PartyMatchingForReward` · P3
0 satır · 0 KiB · 6 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1710733247 · son DDL 2023-04-06

İndeksler — `IX_Record_PartyMatchingForReward` (CharID, SeasonIndex) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._AddSurvivalPVPRecord_PartyMatching`, `dbo._SurvivalPVPSeasonEndAndStart`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1726733304"></a>
### `dbo._SurvivalPVPSeasons` · P3
30 satır · 16 KiB · 5 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1726733304 · son DDL 2023-04-06

İndeksler — `IX_SurvivalPVP_Season` (SeasonIndex, SurvivalType) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._SurvivalPVPSeasonEndAndStart`

- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o1742733361"></a>
### `dbo._Target_Inventory_Item` · P3
0 satır · 0 KiB · 5 sütun · PK Type,OwnerID,Slot · 2 indeks · 0 FK · 0 CHECK · ID 1742733361 · son DDL 2023-04-06

İndeksler — `PK__Target_Inventory_Item` (Type, OwnerID, Slot) UQ O/Y ?/? / `IX__Target_Inventory_Item_1` (ID64) O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1774733475"></a>
### `dbo._TEMP_ADDITEMEXTERN_CHEST_LOG` · P3
1 satır · 16 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1774733475 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (4) — `dbo._ADD_ITEM_EXTERN_CHEST_FAST`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT2`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT_TEMP`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FULL_DATA`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1790733532"></a>
### `dbo._TEMP_ADDITEMEXTERN_CHEST_LOG_TMP` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1790733532 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1806733589"></a>
### `dbo._TEMP_ADDITEMEXTERN_LOG` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1806733589 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._ADD_ITEM_EXTERN_FOR_EVENT`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1822733646"></a>
### `dbo._temp_DeathChar_sf` · P3
0 satır · 0 KiB · 10 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1822733646 · son DDL 2023-04-06

İndeksler — `IX__temp_DeathChar_sf` (charid) O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1838733703"></a>
### `dbo._temp_dropitem` · P3
0 satır · 0 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1838733703 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1854733760"></a>
### `dbo._temp_gachaitem` · P3
0 satır · 0 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1854733760 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1870733817"></a>
### `dbo._TEMP_JOB_LEVEL_OVER_CHARACTER` · P3
0 satır · 0 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1870733817 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._UpdateCharJobLevelOverCharacter`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1886733874"></a>
### `dbo._Temp_UserMaxLevel` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1886733874 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1902733931"></a>
### `dbo._TempAlliedClans` · P3
0 satır · 0 KiB · 12 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1902733931 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1918733988"></a>
### `dbo._TempChar` · P3
0 satır · 0 KiB · 48 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1918733988 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1934734045"></a>
### `dbo._TempChest` · P3
0 satır · 0 KiB · 4 sütun · PK UserJID,ShardID,Slot · 1 indeks · 0 FK · 0 CHECK · ID 1934734045 · son DDL 2023-04-06

İndeksler — `PK__TEMPCHEST` (UserJID, ShardID, Slot) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._DelExpiredRentItemInStorage`, `dbo._STRG_WITHDRAW_OLDCHEST_ITEM`, `dbo._WeeklyStatistics`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1966734159"></a>
### `dbo._TempGuild` · P3
0 satır · 0 KiB · 13 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1966734159 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1982734216"></a>
### `dbo._TempItemPay` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1982734216 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1998734273"></a>
### `dbo._TempItems` · P3
0 satır · 0 KiB · 20 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1998734273 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2014734330"></a>
### `dbo._TempRemovedStaleChar` · P3
0 satır · 0 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2014734330 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._ClearAllStaleCharacters`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2030734387"></a>
### `dbo._TempWithdraw` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2030734387 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._CalcCharWithdrawSkill_n_Mastery`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2046734444"></a>
### `dbo._TimedJob` · P3
0 satır · 0 KiB · 14 sütun · PK ID · 2 indeks · 1 FK · 0 CHECK · ID 2046734444 · son DDL 2023-04-06

İndeksler — `IX_TimedJob` (CharID) O/Y ?/? / `PK__TimedJob` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (9) — `dbo._AddTimedJob`, `dbo._AddTimedJob_copy`, `dbo._ClearAllStaleCharacters`, `dbo._ConvertPremiumExpTime`, `dbo._DeleteCharData_NoTX`, `dbo._DeleteCharPermanently_NoTX`, `dbo._GetRechargeSystemTimedJob`, `dbo._InitializeFreeAccessBanLvl`, `dbo._SilkItemRepair_Exp_N_Pet_For_Global`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2062734501"></a>
### `dbo._TimedJobForPet` · P3
0 satır · 0 KiB · 14 sütun · PK ID · 2 indeks · 0 FK · 0 CHECK · ID 2062734501 · son DDL 2023-04-06

İndeksler — `IX_TimedJobForPet` (CharID) O/Y ?/? / `PK__TimedJobForPet` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._AddTimedJobForPet`, `dbo._AddTimedJobForPet_copy`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2078734558"></a>
### `dbo._TradeBagInventory` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2078734558 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (12) — `dbo._DeleteCharPermanently_NoTX`, `dbo._GetTradeInventoryItem`, `dbo._GetTradeInventoryItemBySerial`, `dbo._SMC_DEL_ITEM`, `dbo._STRG_ADD_ITEM_TRADEBAG_INVENTORY_NoTX`, `dbo._STRG_ADD_SPECIALTY_NoTX`, `dbo._STRG_DEL_ITEM_NoTX`, `dbo._STRG_MERGE_ITEM`, `dbo._STRG_MOVEITEM_NEW`, `dbo._STRG_MOVE_ITEM`, `dbo._STRG_SWAP_ITEM`, `dbo._UnregisterTradeConflict_UserJob`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2094734615"></a>
### `dbo._TradeEquipInventory` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2094734615 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (11) — `dbo._CheckTradeConflict_UnregisterUserJob`, `dbo._DelExpiredRentItemInStorage`, `dbo._DeleteCharPermanently_NoTX`, `dbo._GetCharItemPoints`, `dbo._GetCharItemPoints_test`, `dbo._GetTradeInventoryItem`, `dbo._GetTradeInventoryItemBySerial`, `dbo._SMC_DEL_ITEM`, `dbo._STRG_DEL_ITEM_NoTX`, `dbo._STRG_MOVE_ITEM`, `dbo._STRG_SWAP_ITEM`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2110734672"></a>
### `dbo._TrainingCamp` · P3
0 satır · 32 KiB · 8 sütun · PK ID · 2 indeks · 0 FK · 0 CHECK · ID 2110734672 · son DDL 2023-04-06

İndeksler — `PK__TrainingCamp` (ID) UQ O/Y ?/? / `IX_TrainingCamp_EvaluationPoint` (EvaluationPoint) + LatestEvaluationDate O/Y ?/?

Yerel statik çağıran / başvuran (19) — `dbo._SMC_EDIT_TRAINING_CAMP`, `dbo._TRAINING_CAMP_ADDMEMBER`, `dbo._TRAINING_CAMP_ADDMEMBER_ISROR`, `dbo._TRAINING_CAMP_CLEANUP_MEMBER`, `dbo._TRAINING_CAMP_CLEANUP_MEMBER_ISROR`, `dbo._TRAINING_CAMP_CREATE`, `dbo._TRAINING_CAMP_CREATE_ISROR`, `dbo._TRAINING_CAMP_DELCAMP`, `dbo._TRAINING_CAMP_DELCAMP_ISROR`, `dbo._TRAINING_CAMP_DELMEMBER`, `dbo._TRAINING_CAMP_DELMEMBER_ISROR`, `dbo._TRAINING_CAMP_DELMEMBER_NoTX`, `dbo._TRAINING_CAMP_DELMEMBER_NoTX_ISROR`, `dbo._TRAINING_CAMP_MEMBER_GRADUATE`, `dbo._TRAINING_CAMP_MEMBER_GRADUATE_ISROR`, `dbo._TRAINING_CAMP_UPDATEHONORRANK`, `dbo._TRAINING_CAMP_UPDATEHONORRANK_ISRO`, `dbo._TRAINING_CAMP_UPDATEHONORRANK_ISROR`, `dbo._UPDATE_MASTER_COMMENT`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2142734786"></a>
### `dbo._TrainingCampBuffStatus` · P3
0 satır · 0 KiB · 7 sütun · PK CampID,RecipientCharID,BuffSlotIdx · 1 indeks · 0 FK · 0 CHECK · ID 2142734786 · son DDL 2023-04-06

İndeksler — `PK__TrainingCampBuffStatus` (CampID, RecipientCharID, BuffSlotIdx) UQ O/Y ?/?

Yerel statik çağıran / başvuran (13) — `dbo._DeleteCharPermanently_NoTX`, `dbo._TRAINING_CAMP_ADDMEMBER_NoTX`, `dbo._TRAINING_CAMP_ADDMEMBER_NoTX_ISROR`, `dbo._TRAINING_CAMP_CAN_ADD_MEMBER`, `dbo._TRAINING_CAMP_CAN_ADD_MEMBER_ISROR`, `dbo._TRAINING_CAMP_DELCAMP`, `dbo._TRAINING_CAMP_DELCAMP_ISROR`, `dbo._TRAINING_CAMP_DELMEMBER`, `dbo._TRAINING_CAMP_DELMEMBER_ISROR`, `dbo._TRAINING_CAMP_DELMEMBER_NoTX`, `dbo._TRAINING_CAMP_DELMEMBER_NoTX_ISROR`, `dbo._TRAINING_CAMP_MEMBER_GRADUATE`, `dbo._TRAINING_CAMP_MEMBER_GRADUATE_ISROR`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o27251252"></a>
### `dbo._TrainingCampHonorRank` · İzle
50 satır · 16 KiB · 3 sütun · PK Ranking · 1 indeks · 0 FK · 0 CHECK · ID 27251252 · son DDL 2023-04-06

İndeksler — `PK__TrainingCampHonorRank` (Ranking) UQ O/Y ?/?

Yerel statik çağıran / başvuran (7) — `dbo._TRAINING_CAMP_CLEANUP_MEMBER`, `dbo._TRAINING_CAMP_CLEANUP_MEMBER_ISROR`, `dbo._TRAINING_CAMP_UPDATEHONORRANK`, `dbo._TRAINING_CAMP_UPDATEHONORRANK_ISRO`, `dbo._TRAINING_CAMP_UPDATEHONORRANK_ISROR`, `dbo._TrainingCampRanking`, `dbo._TrainingCampRanking_ISROR`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o59251366"></a>
### `dbo._TrainingCampHonorRankUpdateDate` · P3
8 satır · 16 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 59251366 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (6) — `dbo._TRAINING_CAMP_STARTUP_HONOR_UPDATE_NEEDED`, `dbo._TRAINING_CAMP_STARTUP_HONOR_UPDATE_NEEDED_ISROR`, `dbo._TRAINING_CAMP_STARTUP_HONOR_UPDATE_NEEDED_copy`, `dbo._TRAINING_CAMP_UPDATEHONORRANK`, `dbo._TRAINING_CAMP_UPDATEHONORRANK_ISRO`, `dbo._TRAINING_CAMP_UPDATEHONORRANK_ISROR`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o75251423"></a>
### `dbo._TrainingCampMember` · P3
0 satır · 0 KiB · 10 sütun · PK CampID,CharID · 2 indeks · 2 FK · 0 CHECK · ID 75251423 · son DDL 2023-04-06

İndeksler — `PK__TrainingCampMember` (CampID, CharID) UQ O/Y ?/? / `IX__TrainingCampMember_CharID` (CharID) O/Y ?/?

Yerel statik çağıran / başvuran (29) — `dbo._DeleteCharPermanently_NoTX`, `dbo._GetCharTrainingCamp`, `dbo._GetCharTrainingCamp_ISROR`, `dbo._RenameCharNameByID`, `dbo._SMC_DEL_TRAINING_CAMP`, `dbo._SMC_EDIT_TRAINING_CAMP_MEMBER`, `dbo._TRAINING_CAMP_ADDMEMBER`, `dbo._TRAINING_CAMP_ADDMEMBER_ISROR`, `dbo._TRAINING_CAMP_ADDMEMBER_NoTX`, `dbo._TRAINING_CAMP_ADDMEMBER_NoTX_ISROR`, `dbo._TRAINING_CAMP_CAN_ADD_MEMBER`, `dbo._TRAINING_CAMP_CAN_ADD_MEMBER_ISROR`, `dbo._TRAINING_CAMP_CLEANUP_MEMBER`, `dbo._TRAINING_CAMP_CLEANUP_MEMBER_ISROR`, `dbo._TRAINING_CAMP_CREATE`, `dbo._TRAINING_CAMP_CREATE_ISROR`, `dbo._TRAINING_CAMP_DELCAMP`, `dbo._TRAINING_CAMP_DELCAMP_ISROR`, `dbo._TRAINING_CAMP_DELMEMBER`, `dbo._TRAINING_CAMP_DELMEMBER_ISROR`, `dbo._TRAINING_CAMP_DELMEMBER_NoTX`, `dbo._TRAINING_CAMP_DELMEMBER_NoTX_ISROR`, `dbo._TRAINING_CAMP_MEMBER_GRADUATE`, `dbo._TRAINING_CAMP_MEMBER_GRADUATE_ISROR`, `dbo._TRAINING_CAMP_REFRESHMEMBERSTATUS`, `dbo._TRAINING_CAMP_REFRESHMEMBERSTATUS_ISROR`, `dbo._TrainingCampRanking`, `dbo._TrainingCampRanking_ISROR`, `dbo._UPDATE_COST`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o107251537"></a>
### `dbo._TrainingCampSubMentorHonorPoint` · P3
0 satır · 0 KiB · 2 sütun · PK CharID · 1 indeks · 1 FK · 0 CHECK · ID 107251537 · son DDL 2023-04-06

İndeksler — `PK__TrainingCampSubMentorHonorPoint` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (13) — `dbo._DeleteCharPermanently_NoTX`, `dbo._TRAINING_CAMP_ADDMEMBER`, `dbo._TRAINING_CAMP_ADDMEMBER_ISROR`, `dbo._TRAINING_CAMP_CREATE`, `dbo._TRAINING_CAMP_CREATE_ISROR`, `dbo._TRAINING_CAMP_DELCAMP`, `dbo._TRAINING_CAMP_DELCAMP_ISROR`, `dbo._TRAINING_CAMP_DELMEMBER`, `dbo._TRAINING_CAMP_DELMEMBER_ISROR`, `dbo._TRAINING_CAMP_DELMEMBER_NoTX`, `dbo._TRAINING_CAMP_DELMEMBER_NoTX_ISROR`, `dbo._TRAINING_CAMP_MEMBER_GRADUATE`, `dbo._TRAINING_CAMP_MEMBER_GRADUATE_ISROR`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o139251651"></a>
### `dbo._TrijobRanking4WEB` · P3
0 satır · 0 KiB · 9 sütun · PK TrijobType,RankType,Rank · 2 indeks · 0 FK · 0 CHECK · ID 139251651 · son DDL 2023-04-06

İndeksler — `PK__TrijobRanking4WEB` (TrijobType, RankType, Rank) UQ O/Y ?/? / `IX__TrijobRanking4WEB` (NickName) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._UpdateTrijobRanking4Web`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o171251765"></a>
### `dbo._TrijobRewards` · İzle
2 satır · 16 KiB · 2 sütun · PK JobType · 1 indeks · 0 FK · 0 CHECK · ID 171251765 · son DDL 2023-04-06

İndeksler — `PK__TrijobRewards` (JobType) UQ O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo._AddTrijobReward`, `dbo._CalcServerGoldStatistics`, `dbo._QueryStatics_TrijobRewards`, `dbo._UpdateTriangleJobWeekly`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o203251879"></a>
### `dbo._User` · P3
0 satır · 0 KiB · 2 sütun · PK — · 2 indeks · 1 FK · 0 CHECK · ID 203251879 · son DDL 2023-04-06

İndeksler — `IX__User` (UserJID) O/Y ?/? / `IX__CharID` (CharID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (52) — `dbo._ADD_BADGE_ITEM_CHEST_CT_FORTRESS_OCCUPY_GUILDMEMBER`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST`, `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FULL_DATA`, `dbo._Achievement_UnregisterTradeConflictJob`, `dbo._Achievement_UnregisterTradeConflictJob_DEC19`, `dbo._AddLogUnique`, `dbo._AddNewChar`, `dbo._AddNewCharForEvent`, `dbo._AddPremiumItemToChest`, `dbo._AddTimedJob`, `dbo._Char_TR_U`, `dbo._CheckMaxLevelCharacter`, `dbo._CheckTradeConflict_UnregisterUserJob`, `dbo._ClearAllStaleCharacters`, `dbo._DeleteCharData_NoTX`, `dbo._DeleteCharPermanently`, `dbo._DeleteCharPermanently_Directly`, `dbo._DeleteCharPermanently_NoTX`, `dbo._DeleteItemChest`, `dbo._EditGMChar`, `dbo._ForceDeleteCharacter`, `dbo._GETJID_BY_CHARNAME`, `dbo._GetChestItem`, `dbo._GetStyria_Statistics`, `dbo._InitializeFreeAccessBanLvl`, `dbo._InsertCharTitle`, `dbo._InsertToChestInfo`, `dbo._MakeupGMChar`, `dbo._QueryCharName`, `dbo._QueryStatics_UserGoldRanking`, `dbo._QueryUserCharByCharName`, `dbo._QueryUserCharByJID`, `dbo._QueryUserCharByNickName`, `dbo._QueryUserCharByUserID`, `dbo._QueryUserTradeConflictJob`, `dbo._RIGID_ADD_GOLD_BY_CHARNAME`, `dbo._RIGID_ADD_ITEM_BY_CHARNAME_CASH`, `dbo._RIGID_ADD_SILK_BY_CHARNAME`, `dbo._RankRefresh`, `dbo._RecordLoginWithCharID`, `dbo._ResolveFellowPetState_Chest_GuildChest`, `dbo._RestoreCharNameTable`, `dbo._SEEK_N_DESTROY_ITEM_N_REWARD`, `dbo._SMC_ADD_ITEM`, `dbo._SMC_DEL_ITEM`, `dbo._SMC_EDIT_ITEM`, `dbo._SMC_EDIT_USERGOLD`, `dbo._SilkItemRepair_Exp_N_Pet_For_Global`, `dbo._UPDATE_COST`, `dbo._UnregisterTradeConflict_UserJob`, `dbo._UpdateCharJobLevelOverCharacter`, `dbo._UpdateTradeConflictJobWeekly`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o219251936"></a>
### `dbo._UserFestivalScore` · P3
0 satır · 0 KiB · 3 sütun · PK UserJID · 1 indeks · 0 FK · 0 CHECK · ID 219251936 · son DDL 2023-04-06

İndeksler — `PK__UserFestivalScore` (UserJID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._GetUserFestivalMaxScore`, `dbo._UpdateUserFestivalScore`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o251252050"></a>
### `dbo._UserOld` · P3
0 satır · 0 KiB · 5 sütun · PK UserJID · 1 indeks · 0 FK · 0 CHECK · ID 251252050 · son DDL 2023-04-06

İndeksler — `PK__UserCharList` (UserJID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o283252164"></a>
### `dbo._UserTradeConflictJob` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 283252164 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (13) — `dbo._AddNewUser`, `dbo._AddNewUser_Channel`, `dbo._AddNewUser_FGT2`, `dbo._AddNewUser_FGT_TEMP`, `dbo._CheckTradeConflict_UnregisterUserJob`, `dbo._GetStyria_Statistics`, `dbo._GetTradeConflictJobCount`, `dbo._GetTradeConflictUserJob`, `dbo._QueryStatics_TradeConflictJobStatus`, `dbo._QueryUserTradeConflictJob`, `dbo._UnregisterTradeConflict_UserJob`, `dbo._UpdateTradeConflictJobWeekly`, `dbo._UpdateUserTradeConflictJob`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o331252335"></a>
### `dbo.ALL_ITEMS` · P3
0 satır · 0 KiB · 4 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 331252335 · son DDL 2023-04-06

İndeksler — `ITEMS_1` (ItemID) O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o347252392"></a>
### `dbo.DROP_ITEMS` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 347252392 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o363252449"></a>
### `dbo.dtproperties` · P3
0 satır · 0 KiB · 7 sütun · PK id,property · 1 indeks · 0 FK · 0 CHECK · ID 363252449 · son DDL 2023-04-06

İndeksler — `pk_dtproperties` (id, property) UQ O/Y ?/?

Yerel statik çağıran / başvuran (19) — `dbo.dt_adduserobject`, `dbo.dt_adduserobject_vcs`, `dbo.dt_checkinobject`, `dbo.dt_checkoutobject`, `dbo.dt_droppropertiesbyid`, `dbo.dt_dropuserobjectbyid`, `dbo.dt_generateansiname`, `dbo.dt_getobjwithprop`, `dbo.dt_getobjwithprop_u`, `dbo.dt_getpropertiesbyid`, `dbo.dt_getpropertiesbyid_u`, `dbo.dt_getpropertiesbyid_vcs`, `dbo.dt_isundersourcecontrol`, `dbo.dt_removefromsourcecontrol`, `dbo.dt_setpropertybyid`, `dbo.dt_setpropertybyid_u`, `dbo.dt_validateloginparams`, `dbo.dt_whocheckedout`, `dbo.sp_upgraddiagrams`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 LOB** — `lvalue` için MAX türlerine geçişi sürücü ve uzunluk testiyle değerlendir.

<a id="o395252563"></a>
### `dbo.E_SuppliedJIDList_080321` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 395252563 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2134402773"></a>
### `dbo.S_Copy2` · P3
0 satır · 0 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 2134402773 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._ADD_ITEM_EXTERN_CHEST_FAST_FGT2`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o411252620"></a>
### `dbo.S_KPI_SalesRawData` · P3
0 satır · 0 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 411252620 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o427252677"></a>
### `dbo.S_UnUsedItems_0812` · P3
0 satır · 0 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 427252677 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o443252734"></a>
### `dbo.SK_Silk` · P3
0 satır · 0 KiB · 6 sütun · PK JID · 1 indeks · 0 FK · 0 CHECK · ID 443252734 · son DDL 2023-04-06

İndeksler — `PK__SK_Silk__C4DD21B595847A19` (JID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o475252848"></a>
### `dbo.sysdiagrams` · P3
0 satır · 0 KiB · 5 sütun · PK diagram_id · 2 indeks · 0 FK · 0 CHECK · ID 475252848 · son DDL 2023-04-06

İndeksler — `PK__sysdiagr__C2B05B61683A56F6` (diagram_id) UQ O/Y ?/? / `UK_principal_name` (principal_id, name) UQ O/Y ?/?

Yerel statik çağıran / başvuran (7) — `dbo.sp_alterdiagram`, `dbo.sp_creatediagram`, `dbo.sp_dropdiagram`, `dbo.sp_helpdiagramdefinition`, `dbo.sp_helpdiagrams`, `dbo.sp_renamediagram`, `dbo.sp_upgraddiagrams`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o507252962"></a>
### `dbo.sysssislog` · P3
0 satır · 0 KiB · 12 sütun · PK id · 1 indeks · 0 FK · 0 CHECK · ID 507252962 · son DDL 2023-04-06

İndeksler — `PK__sysssisl__3213E83F30FB0A57` (id) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo.sp_ssis_addlogentry`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 LOB** — `databytes` için MAX türlerine geçişi sürücü ve uzunluk testiyle değerlendir.

<a id="o539253076"></a>
### `dbo.Tab_DBSafe_CheckState` · P3
1 satır · 16 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 539253076 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo.SP_RefSpawnToolLogOff`, `dbo.SP_RefSpawnToolLogin`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o555253133"></a>
### `dbo.Tab_RefAISkill` · P3
526 satır · 48 KiB · 7 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 555253133 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo.SP_InsertRefAISkill`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1873545858"></a>
### `dbo.Tab_RefHive` · İzle
1230 satır · 112 KiB · 10 sütun · PK dwHiveID · 1 indeks · 0 FK · 0 CHECK · ID 1873545858 · son DDL 2023-04-23

İndeksler — `PK_Tab_RefHive` (dwHiveID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (5) — `dbo.SP_DeleteRefHive`, `dbo.SP_InsertRefHive`, `dbo.SP_UpdateRefHive`, `dbo.SP_UpdateRefNest`, `dbo._GetNPCPosByCodeName`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o762589905"></a>
### `dbo.Tab_RefNest` · İzle
20007 satır · 1464 KiB · 17 sütun · PK dwNestID · 1 indeks · 0 FK · 0 CHECK · ID 762589905 · son DDL 2023-05-15

İndeksler — `PK_Tab_RefNest` (dwNestID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (5) — `dbo.SP_DeleteRefHive`, `dbo.SP_DeleteRefNest`, `dbo.SP_UpdateRefNest`, `dbo._FillTestClientData`, `dbo._GetNPCPosByCodeName`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o635253418"></a>
### `dbo.Tab_RefRanking_HunterActivity` · P3
0 satır · 0 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 635253418 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (3) — `dbo._UpdateTradeConflictJobWeekly`, `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o651253475"></a>
### `dbo.Tab_RefRanking_HunterContribution` · P3
0 satır · 0 KiB · 4 sütun · PK Rank · 1 indeks · 0 FK · 0 CHECK · ID 651253475 · son DDL 2023-04-06

İndeksler — `PK_Tab_RefRanking_HunterContribution` (Rank) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o683253589"></a>
### `dbo.Tab_RefRanking_RobberActivity` · P3
0 satır · 0 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 683253589 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (3) — `dbo._UpdateTradeConflictJobWeekly`, `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o699253646"></a>
### `dbo.Tab_RefRanking_RobberContribution` · P3
0 satır · 0 KiB · 4 sütun · PK Rank · 1 indeks · 0 FK · 0 CHECK · ID 699253646 · son DDL 2023-04-06

İndeksler — `PK_Tab_RefRanking_RobberContribution` (Rank) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o731253760"></a>
### `dbo.Tab_RefRanking_TraderActivity` · P3
0 satır · 0 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 731253760 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o747253817"></a>
### `dbo.Tab_RefRanking_TraderContribution` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 747253817 · son DDL 2023-04-06

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo._UpdateTriangleJobWeekly`, `dbo._UpdateTrijobRanking4Web`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o763253874"></a>
### `dbo.Tab_RefSpawnToolVersion` · P3
0 satır · 0 KiB · 2 sütun · PK dwRefDataVersion · 1 indeks · 0 FK · 0 CHECK · ID 763253874 · son DDL 2023-04-06

İndeksler — `PK__Tab_RefS__06FC4032AFC8B951` (dwRefDataVersion) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1937546086"></a>
### `dbo.Tab_RefTactics` · İzle
2662 satır · 480 KiB · 44 sütun · PK dwTacticsID · 1 indeks · 0 FK · 0 CHECK · ID 1937546086 · son DDL 2023-04-23

İndeksler — `PK__Tab_RefTactics2` (dwTacticsID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo.SP_DeleteRefTactics`, `dbo.SP_InsertRefAISkill`, `dbo._GetNPCPosByCodeName`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o827254102"></a>
### `dbo.Temp_100lvChar0309` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 827254102 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o843254159"></a>
### `dbo.TEMP_13th_equip_optlevel_8_over` · P3
0 satır · 0 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 843254159 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o859254216"></a>
### `dbo.TEMP_13th_equip_optlevel_8_over_log` · P3
0 satır · 0 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 859254216 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o875254273"></a>
### `dbo.TEMP_13th_equip_optlevel_8_over_temp` · P3
0 satır · 0 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 875254273 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o891254330"></a>
### `dbo.TEMP_13th_equip_upgrade_list` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 891254330 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o907254387"></a>
### `dbo.Temp_CannotRewardList` · P3
0 satır · 0 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 907254387 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o923254444"></a>
### `dbo.Temp_CanRewardList` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 923254444 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o939254501"></a>
### `dbo.TEMP_GUILD_CHEST` · P3
0 satır · 0 KiB · 19 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 939254501 · son DDL 2023-04-06

İndeksler — `IX_GuildID` (GuildID) O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o955254558"></a>
### `dbo.temp_InvalidEquipSlotItem` · P3
0 satır · 0 KiB · 8 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 955254558 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o971254615"></a>
### `dbo.temp_item` · P3
0 satır · 0 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 971254615 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o987254672"></a>
### `dbo.TEMP_ITEMLIST_TIMEDJOB_RELATED` · P3
0 satır · 0 KiB · 2 sütun · PK RefItemID · 1 indeks · 0 FK · 0 CHECK · ID 987254672 · son DDL 2023-04-06

İndeksler — `PK__TEMP_ITE__55631AE92BB658DF` (RefItemID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1019254786"></a>
### `dbo.temp_opt15overItem_100320` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1019254786 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1035254843"></a>
### `dbo.TEMP_Reward_Item` · P3
0 satır · 0 KiB · 2 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1035254843 · son DDL 2023-04-06

İndeksler — `PK__TEMP_Rew__3214EC27F6717CCC` (ID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1067254957"></a>
### `dbo.TEMP_User_List` · P3
0 satır · 0 KiB · 4 sütun · PK SEQ · 1 indeks · 0 FK · 0 CHECK · ID 1067254957 · son DDL 2023-04-06

İndeksler — `PK__TEMP_Use__CA1938C05C80E813` (SEQ) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1099255071"></a>
### `dbo.TEMP_User_Reward_LOG` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1099255071 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1115255128"></a>
### `dbo.TestTable` · P3
0 satır · 0 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1115255128 · son DDL 2023-04-06

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

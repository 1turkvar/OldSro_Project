# SRO_VT_ACCOUNT · Tablo incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o1998630163"></a>
### `dbo.__SiegeFortressStatus__` · İzle
2 satır · 24 KiB · 15 sütun · PK ShardID,FortressName · 1 indeks · 0 FK · 0 CHECK · ID 1998630163 · son DDL 2008-11-10

İndeksler — `PK___SiegeFortressStatus__` (ShardID, FortressName) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._UpdateSiegeFortressStatus`, `dbo._UpdateSiegeFortressTaxRatio`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1342627826"></a>
### `dbo.__TrijobRanking__` · P3
0 satır · 0 KiB · 10 sütun · PK ShardID,TrijobType,RankType,Rank · 2 indeks · 0 FK · 0 CHECK · ID 1342627826 · son DDL 2007-06-25

İndeksler — `PK___TrijobRanking__` (ShardID, TrijobType, RankType, Rank) UQ O/Y ?/? / `IX___TrijobRanking__` (NickName) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._UpdateTrijobRankingStatus`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1310627712"></a>
### `dbo.__TrijobRankingStatus__` · P3
0 satır · 0 KiB · 3 sütun · PK ShardID · 1 indeks · 0 FK · 0 CHECK · ID 1310627712 · son DDL 2007-06-25

İndeksler — `PK___TrijobRankingStatus__` (ShardID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._UpdateTrijobRankingStatus`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1977058079"></a>
### `dbo._BlockedUser` · P3
0 satır · 0 KiB · 6 sütun · PK UserJID,Type · 1 indeks · 0 FK · 0 CHECK · ID 1977058079 · son DDL 2006-04-07

İndeksler — `PK__BlockedUser__1` (UserJID, Type) UQ O/Y 44/0

Yerel statik çağıran / başvuran (7) — `dbo._CertifyTB_User`, `dbo._QueryActivePunishmet`, `dbo._QueryBlockGuide`, `dbo._RegisterAutomatedPunishment`, `dbo._RegisterPunishment`, `dbo._UpdatePunishment`, `dbo._ViewContentUser`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1742629251"></a>
### `dbo._BlockedUser_bak` · P3
0 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1742629251 · son DDL 2007-10-30

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1993058136"></a>
### `dbo._CasData` · P3
0 satır · 0 KiB · 16 sütun · PK nSerial · 1 indeks · 0 FK · 0 CHECK · ID 1993058136 · son DDL 2006-04-07

İndeksler — `PK___CasData__0EA330E9` (nSerial) UQ O/Y ?/?

Yerel statik çağıran / başvuran (8) — `dbo._CAS_AddItem`, `dbo._CAS_ChangeCategory`, `dbo._CAS_ChangeStatus`, `dbo._CAS_CompleteItem`, `dbo._CAS_GetAnswerList`, `dbo._CAS_GetItemList`, `dbo._CAS_MarkItemDeleted`, `dbo._CAS_Statistics`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2009058193"></a>
### `dbo._CasGMChatLog` · P3
0 satır · 0 KiB · 7 sütun · PK nSerial · 1 indeks · 0 FK · 0 CHECK · ID 2009058193 · son DDL 2006-04-07

İndeksler — `PK___CasGMChatLog__0F975522` (nSerial) UQ O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo._CAS_GMCallLog`, `dbo._CAS_Search_GMCall`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2025058250"></a>
### `dbo._LoginLogoutStatistics` · P3
0 satır · 0 KiB · 6 sütun · PK — · 2 indeks · 0 FK · 0 CHECK · ID 2025058250 · son DDL 2006-04-07

İndeksler — `CIX___Login_Logout_Statistics_dLogin` (dLogin) O/Y ?/? / `IX___Login_Logout_Statistics_nIdx` (nIdx) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._IPStatistics`, `dbo._IPStatisticsOnUserLogin`, `dbo._IPStatisticsOnUserLogout`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

<a id="o2041058307"></a>
### `dbo._ModuleVersion` · İzle
166 satır · 40 KiB · 8 sütun · PK nID · 2 indeks · 0 FK · 0 CHECK · ID 2041058307 · son DDL 2006-04-07

İndeksler — `IX__ModuleVersion` (nModuleID) O/Y 78/0 / `PK___ModuleVersion__656C112C` (nID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2057058364"></a>
### `dbo._ModuleVersionFile` · İzle
59319 satır · 7560 KiB · 13 sütun · PK nID · 2 indeks · 0 FK · 0 CHECK · ID 2057058364 · son DDL 2006-04-07

İndeksler — `IX__ModuleVersionFile` (nModuleID) O/Y 60/0 / `PK__ModuleVersionFile` (nID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1950629992"></a>
### `dbo._Notice` · P3
0 satır · 0 KiB · 5 sütun · PK ID · 2 indeks · 0 FK · 0 CHECK · ID 1950629992 · son DDL 2008-10-13

İndeksler — `IX__Notice` (ContentID) O/Y 20/0 / `PK__Notice` (ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (4) — `dbo._AddArticleData`, `dbo._DeleteArticleData`, `dbo._GetArticleData`, `dbo._UpdateArticleData`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2089058478"></a>
### `dbo._OldBlockedUser` · P3
0 satır · 0 KiB · 5 sütun · PK UserJID · 2 indeks · 0 FK · 0 CHECK · ID 2089058478 · son DDL 2006-04-07

İndeksler — `PK__BlockedUser` (UserJID) UQ O/Y ?/? / `IX__BlockedUser` (UserJID) O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o7671075"></a>
### `dbo._PrivilegedIP` · P3
1 satır · 16 KiB · 8 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 7671075 · son DDL 2022-04-24

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2121058592"></a>
### `dbo._Punishment` · P3
0 satır · 0 KiB · 15 sütun · PK SerialNo · 2 indeks · 0 FK · 0 CHECK · ID 2121058592 · son DDL 2006-04-07

İndeksler — `IX__Punishment` (UserJID) O/Y ?/? / `PK__Punishment` (SerialNo) UQ O/Y ?/?

Yerel statik çağıran / başvuran (5) — `dbo._QueryBlockGuide`, `dbo._RegisterAutomatedPunishment`, `dbo._RegisterPunishment`, `dbo._UpdatePunishment`, `dbo._ViewContentUser`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2137058649"></a>
### `dbo._RefCountryNameAndCode` · P3
0 satır · 0 KiB · 2 sütun · PK code · 1 indeks · 0 FK · 0 CHECK · ID 2137058649 · son DDL 2006-04-07

İndeksler — `PK__RefCountryNameAndCode` (code) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o5575058"></a>
### `dbo._SecurityDescription` · P3
35 satır · 16 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 5575058 · son DDL 2006-04-07

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o21575115"></a>
### `dbo._SecurityDescriptionGroup` · P3
8 satır · 16 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 21575115 · son DDL 2006-04-07

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o37575172"></a>
### `dbo._SecurityDescriptionGroupAssign` · P3
94 satır · 24 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 37575172 · son DDL 2006-04-07

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o53575229"></a>
### `dbo._ServiceManagerLog` · P3
0 satır · 0 KiB · 3 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 53575229 · son DDL 2006-04-07

İndeksler — `IX__ServiceManagerLog` (nUserID) O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o69575286"></a>
### `dbo._Shard` · P3
0 satır · 0 KiB · 10 sütun · PK nID · 1 indeks · 0 FK · 0 CHECK · ID 69575286 · son DDL 2006-04-07

İndeksler — `PK___Shard__7C4F7684` (nID) UQ O/Y 769/768

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o85575343"></a>
### `dbo._ShardCurrentUser` · İzle
464100 satır · 28096 KiB · 4 sütun · PK nID · 2 indeks · 0 FK · 0 CHECK · ID 85575343 · son DDL 2006-04-07

İndeksler — `IX__ShardCurrentUser` (nShardID) O/Y 2/17 / `PK___ShardCurrentUse__20C1E124` (nID) UQ O/Y 1/17

Yerel statik çağıran / başvuran (2) — `dbo._AddCurrentUserCount`, `dbo._GetConcurrentUserLog`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o101575400"></a>
### `dbo._ShardService` · P3
1 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 101575400 · son DDL 2006-04-07

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o117575457"></a>
### `dbo._SMCLog` · P3
451 satır · 48 KiB · 4 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 117575457 · son DDL 2006-04-07

İndeksler — `IX_SMCLog` (dLogDate) O/Y 0/139

Yerel statik çağıran / başvuran (1) — `dbo._GetSMLog`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1038626743"></a>
### `dbo._WriteOutResetPlayTime` · P3
1 satır · 16 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1038626743 · son DDL 2006-12-20

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1115151018"></a>
### `dbo.BOOKS` · P3
0 satır · 0 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1115151018 · son DDL 2009-08-11

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo.FAQ_InsertBook`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1627152842"></a>
### `dbo.QuaySoEpoint` · P3
0 satır · 0 KiB · 10 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1627152842 · son DDL 2010-04-22

İndeksler — `PK_QuaySoEpoint` (ID) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o11147085"></a>
### `dbo.SK_CharRenameLog` · P3
0 satır · 0 KiB · 7 sütun · PK id · 1 indeks · 0 FK · 0 CHECK · ID 11147085 · son DDL 2009-03-02

İndeksler — `PK__ChangeNameOfChar` (id) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o75147313"></a>
### `dbo.SK_DownLevelLog` · İzle
13 satır · 24 KiB · 8 sütun · PK id · 1 indeks · 0 FK · 0 CHECK · ID 75147313 · son DDL 2009-03-02

İndeksler — `PK__DownLevelOfChar` (id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o23671132"></a>
### `dbo.SK_gamebang_ip` · P3
0 satır · 0 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 23671132 · son DDL 2022-04-24

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o411148510"></a>
### `dbo.SK_ITEM_GuardLog` · P3
0 satır · 0 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 411148510 · son DDL 2009-03-30

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o398624463"></a>
### `dbo.SK_ItemSaleLog` · P3
0 satır · 0 KiB · 10 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 398624463 · son DDL 2006-12-04

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._ConsumeSilkByGameServer2`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1406628054"></a>
### `dbo.SK_PackageItemSaleLog` · P3
17 satır · 16 KiB · 10 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1406628054 · son DDL 2007-10-08

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo.VIEW1`, `dbo._ConsumeSilkByGameServer`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1771153355"></a>
### `dbo.SK_PK_UpdateLog` · P3
0 satır · 0 KiB · 32 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1771153355 · son DDL 2011-03-18

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o171147655"></a>
### `dbo.SK_ResetSkillLog` · P3
0 satır · 0 KiB · 9 sütun · PK id · 1 indeks · 0 FK · 0 CHECK · ID 171147655 · son DDL 2009-03-03

İndeksler — `PK_SK_ResetSkillLog` (id) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o133575514"></a>
### `dbo.SK_SHL` · P3
0 satır · 0 KiB · 7 sütun · PK idx · 2 indeks · 0 FK · 0 CHECK · ID 133575514 · son DDL 2006-04-07

İndeksler — `IX_SK_SHL` (JID) O/Y ?/? / `PK_SK_SHL` (idx) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1198627313"></a>
### `dbo.SK_Silk` · P3
2 satır · 16 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1198627313 · son DDL 2007-04-25

İndeksler — yok

Yerel statik çağıran / başvuran (12) — `CGI.CGI_SubtractSilk_VAS`, `CGI.CGI_VTCWebPurchaseSilk`, `CGI.CGI_WebGetTotalSilk`, `CGI.CGI_WebPurchaseSilk`, `CGI.CGI_WebRefundSilk`, `CGI.getSilkGift`, `CGI.getSilkOwn`, `CGI.getSilkPoint`, `dbo._ConsumeSilkByGameServer`, `dbo._ConsumeSilkByGameServer2`, `dbo._GetSilkDataForGameServer`, `dbo._GetSilkDataForGameServer_bak`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1902629821"></a>
### `dbo.SK_SilkBuyList` · P3
0 satır · 0 KiB · 20 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1902629821 · son DDL 2008-09-20

İndeksler — yok

Yerel statik çağıran / başvuran (4) — `CGI.CGI_SubtractSilk_VAS`, `CGI.CGI_VTCWebPurchaseSilk`, `CGI.CGI_WebPurchaseSilk`, `CGI.CGI_WebRefundSilk`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1214627370"></a>
### `dbo.SK_SilkChange_BY_Web` · P3
2 satır · 48 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1214627370 · son DDL 2007-04-25

İndeksler — yok

Yerel statik çağıran / başvuran (4) — `CGI.CGI_SubtractSilk_VAS`, `CGI.CGI_VTCWebPurchaseSilk`, `CGI.CGI_WebPurchaseSilk`, `CGI.CGI_WebRefundSilk`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1278627598"></a>
### `dbo.SK_SilkGoods` · P3
0 satır · 0 KiB · 10 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1278627598 · son DDL 2007-04-25

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1323151759"></a>
### `dbo.SK_SubtractSilk_VAS` · P3
0 satır · 0 KiB · 20 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1323151759 · son DDL 2009-11-17

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `CGI.CGI_SubtractSilk_VAS`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o197575742"></a>
### `dbo.SR_CharNames` · P3
0 satır · 0 KiB · 5 sütun · PK UserJID,ShardID · 1 indeks · 0 FK · 0 CHECK · ID 197575742 · son DDL 2006-04-07

İndeksler — `PK_SR_CharNames` (UserJID, ShardID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (3) — `dbo._ManageShardCharacter`, `dbo._QueryCharOwnedUser`, `dbo._QueryUserByUserID`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1086626914"></a>
### `dbo.SR_ShardCharNames` · P3
2 satır · 16 KiB · 3 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1086626914 · son DDL 2006-12-28

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._ManageShardCharName`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1547152557"></a>
### `dbo.TB_Net2e` · P3
0 satır · 0 KiB · 38 sütun · PK JID · 1 indeks · 0 FK · 0 CHECK · ID 1547152557 · son DDL 2010-01-25

İndeksler — `PK_TB_Net2e` (JID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (12) — `CGI.checkAuthUserPass`, `dbo.pg_AdminChangePassL1`, `dbo.pg_AdminChangePassL2`, `dbo.pg_ChangePassL1`, `dbo.pg_ChangePassL2`, `dbo.pg_ResetPassL1`, `dbo.sp_ChangePassword1`, `dbo.sp_ChangePassword2`, `dbo.sp_ResetPassword`, `dbo.usp_AddUser`, `dbo.usp_ChangeEmail`, `dbo.usp_EditInfo`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1678629023"></a>
### `dbo.TB_Net2e_Bak` · P3
0 satır · 0 KiB · 38 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1678629023 · son DDL 2007-10-30

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o299148111"></a>
### `dbo.tb_partnerInfo` · İzle
1 satır · 24 KiB · 5 sütun · PK partnerID · 1 indeks · 0 FK · 0 CHECK · ID 299148111 · son DDL 2009-03-11

İndeksler — `PK_tb_partnerInfo` (partnerID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo.trgPaygate_Trans_Log`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o427148567"></a>
### `dbo.tb_paygate_trans` · P3
0 satır · 0 KiB · 10 sütun · PK trans_ID · 1 indeks · 0 FK · 0 CHECK · ID 427148567 · son DDL 2021-02-23

İndeksler — `PK_tb_paygate_trans` (trans_ID) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo.trgPaygate_Trans_Log`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1806629479"></a>
### `dbo.TB_Ref_ItemName` · P3
67 satır · 24 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1806629479 · son DDL 2008-05-29

İndeksler — yok

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1566628624"></a>
### `dbo.TB_User` · İzle
2 satır · 16 KiB · 21 sütun · PK JID · 1 indeks · 0 FK · 0 CHECK · ID 1566628624 · son DDL 2007-10-29

İndeksler — `PK_TB_User` (JID) UQ O/Y 105/5

Yerel statik çağıran / başvuran (27) — `CGI.checkAuthUserPass1`, `CGI.getUserJID`, `dbo._AddUser`, `dbo._CertifyTB_User`, `dbo._CertifyUser`, `dbo._DeleteUser`, `dbo._EditUser`, `dbo._GetUserInfo`, `dbo._GetUserJID`, `dbo._QueryCharOwnedUser`, `dbo._QueryUser`, `dbo._QueryUserByUserID`, `dbo._RegisterAutomatedPunishment`, `dbo._RegisterPunishment`, `dbo._UpdatePunishment`, `dbo._ViewContentUser`, `dbo.pg_AdminChangePassL1`, `dbo.pg_AdminChangePassL2`, `dbo.pg_ChangePassL1`, `dbo.pg_ChangePassL2`, `dbo.pg_ResetPassL1`, `dbo.sp_ChangePassword1`, `dbo.sp_ChangePassword2`, `dbo.sp_ResetPassword`, `dbo.usp_AddUser`, `dbo.usp_ChangeEmail`, `dbo.usp_EditInfo`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1662628966"></a>
### `dbo.TB_User_Bak` · P3
0 satır · 0 KiB · 34 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1662628966 · son DDL 2007-10-30

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1826105546"></a>
### `dbo.Test_HN` · P3
0 satır · 0 KiB · 8 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1826105546 · son DDL 2006-06-16

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1758629308"></a>
### `dbo.tmp` · P3
0 satır · 16 KiB · 6 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1758629308 · son DDL 2007-10-30

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

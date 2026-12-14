# SRO_VT_ACCOUNT · Prosedür incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o1307151702"></a>
### `CGI.CGI_SubtractSilk_VAS` · P3
53 satır · SELECT×6 INSERT×2 UPDATE×1 · 7 bağımlılık kaydı · ID 1307151702 · son DDL 2021-02-23

Başvurular — `CGI.checkAuthUserPass`, `CGI.getSilkOwn`, `CGI.getUserJID`, `SK_Silk`, `SK_SilkBuyList`, `SK_SilkChange_BY_Web`, `SK_SubtractSilk_VAS`

- **P3 İŞLEM** — L22 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1211151360"></a>
### `CGI.CGI_VTCWebPurchaseSilk` · P3
60 satır · SELECT×6 INSERT×5 UPDATE×1 · 5 bağımlılık kaydı · ID 1211151360 · son DDL 2021-02-23

Başvurular — `CGI.getSilkOwn`, `CGI.getUserJID`, `SK_Silk`, `SK_SilkBuyList`, `SK_SilkChange_BY_Web`

- **P3 YILDIZ** — L22 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L20 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1227151417"></a>
### `CGI.CGI_WebGetTotalSilk` · İzle
22 satır · SELECT×3 · 1 bağımlılık kaydı · ID 1227151417 · son DDL 2021-02-23

Başvurular — `SK_Silk`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1243151474"></a>
### `CGI.CGI_WebPurchaseSilk` · P3
56 satır · SELECT×6 INSERT×5 UPDATE×1 · 5 bağımlılık kaydı · ID 1243151474 · son DDL 2021-02-23

Başvurular — `CGI.getSilkOwn`, `CGI.getUserJID`, `SK_Silk`, `SK_SilkBuyList`, `SK_SilkChange_BY_Web`

- **P3 YILDIZ** — L18 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İŞLEM** — L17 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o1259151531"></a>
### `CGI.CGI_WebRefundSilk` · P3
54 satır · SELECT×6 INSERT×2 UPDATE×1 · 6 bağımlılık kaydı · ID 1259151531 · son DDL 2021-02-23

Başvurular — `CGI.checkAuthUserPass`, `CGI.getSilkOwn`, `CGI.getUserJID`, `SK_Silk`, `SK_SilkBuyList`, `SK_SilkChange_BY_Web`

- **P3 İŞLEM** — L23 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o837578022"></a>
### `dbo._AddArticleData` · İzle
6 satır · INSERT×1 · 1 bağımlılık kaydı · ID 837578022 · son DDL 2021-02-23

Başvurular — `_Notice`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o853578079"></a>
### `dbo._AddCurrentUserCount` · İzle
9 satır · INSERT×1 · 1 bağımlılık kaydı · ID 853578079 · son DDL 2021-02-23

Başvurular — `_ShardCurrentUser`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o869578136"></a>
### `dbo._AddUser` · İzle
14 satır · INSERT×1 · 1 bağımlılık kaydı · ID 869578136 · son DDL 2021-02-23

Başvurular — `TB_User`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o885578193"></a>
### `dbo._CAS_AddItem` · P3
36 satır · SELECT×6 INSERT×1 · 1 bağımlılık kaydı · ID 885578193 · son DDL 2021-02-23

Başvurular — `_CasData`

- **P3 KİMLİK** — L28 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L34 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o901578250"></a>
### `dbo._CAS_ChangeCategory` · İzle
13 satır · SELECT×2 UPDATE×1 · 1 bağımlılık kaydı · ID 901578250 · son DDL 2021-02-23

Başvurular — `_CasData`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o917578307"></a>
### `dbo._CAS_ChangeStatus` · İzle
54 satır · SELECT×5 UPDATE×3 · 1 bağımlılık kaydı · ID 917578307 · son DDL 2021-02-23

Başvurular — `_CasData`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o933578364"></a>
### `dbo._CAS_CompleteItem` · P3
25 satır · SELECT×3 UPDATE×1 · 1 bağımlılık kaydı · ID 933578364 · son DDL 2021-02-23

Başvurular — `_CasData`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o949578421"></a>
### `dbo._CAS_GetAnswerList` · P3
9 satır · SELECT×1 · 1 bağımlılık kaydı · ID 949578421 · son DDL 2021-02-23

Başvurular — `_CasData`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o965578478"></a>
### `dbo._CAS_GetItemList` · P3
6 satır · SELECT×1 · 1 bağımlılık kaydı · ID 965578478 · son DDL 2021-02-23

Başvurular — `_CasData`

- **P3 YILDIZ** — L3 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o981578535"></a>
### `dbo._CAS_GMCallLog` · İzle
18 satır · SELECT×2 INSERT×1 · 1 bağımlılık kaydı · ID 981578535 · son DDL 2021-02-23

Başvurular — `_CasGMChatLog`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o997578592"></a>
### `dbo._CAS_MarkItemDeleted` · İzle
13 satır · SELECT×3 UPDATE×1 · 1 bağımlılık kaydı · ID 997578592 · son DDL 2021-02-23

Başvurular — `_CasData`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1013578649"></a>
### `dbo._CAS_Search` · P3
47 satır · EXEC×2 · 1 bağımlılık kaydı · ID 1013578649 · son DDL 2021-02-23

Başvurular — `_GetUserJID`

- **P3 DİNAMİK** — L46 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.

<a id="o1029578706"></a>
### `dbo._CAS_Search_GMCall` · P3
31 satır · SELECT×3 · 1 bağımlılık kaydı · ID 1029578706 · son DDL 2021-02-23

Başvurular — `_CasGMChatLog`

- **P3 OKUMA** — L14 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L14 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1045578763"></a>
### `dbo._CAS_Statistics` · P3
264 satır · SELECT×26 INSERT×5 · 1 bağımlılık kaydı · ID 1045578763 · son DDL 2021-02-23

Başvurular — `_CasData`

- **P3 DÖNGÜ** — L48 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L116 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L70 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L42 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1070626857"></a>
### `dbo._CertifyTB_User` · İzle
46 satır · SELECT×5 · 2 bağımlılık kaydı · ID 1070626857 · son DDL 2021-02-23

Başvurular — `TB_User`, `_BlockedUser`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1077578877"></a>
### `dbo._CertifyUser` · P3
31 satır · SELECT×8 · 1 bağımlılık kaydı · ID 1077578877 · son DDL 2021-02-23

Başvurular — `TB_User`

- **P3 OKUMA** — L29 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o414624520"></a>
### `dbo._ConsumeSilkByGameServer` · P1
185 satır · SELECT×6 INSERT×1 UPDATE×3 · 2 bağımlılık kaydı · ID 414624520 · son DDL 2021-02-23

Başvurular — `SK_PackageItemSaleLog`, `sk_silk`

- **P1 ÖDEME** — L77–153 · Farklı bakiye türleri ayrı yazılıyor. Çağıran işlem açmazsa kısmi tahsilat riski var. İki eski çağrı imzayı karşılamıyor.

<a id="o430624577"></a>
### `dbo._ConsumeSilkByGameServer2` · İzle
182 satır · SELECT×6 INSERT×1 UPDATE×3 · 2 bağımlılık kaydı · ID 430624577 · son DDL 2021-02-23

Başvurular — `SK_ItemSaleLog`, `sk_silk`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1093578934"></a>
### `dbo._DeleteArticleData` · İzle
5 satır · DELETE×1 · 1 bağımlılık kaydı · ID 1093578934 · son DDL 2021-02-23

Başvurular — `_Notice`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1109578991"></a>
### `dbo._DeleteUser` · İzle
5 satır · DELETE×1 · 1 bağımlılık kaydı · ID 1109578991 · son DDL 2021-02-23

Başvurular — `TB_User`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1125579048"></a>
### `dbo._EditUser` · İzle
16 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1125579048 · son DDL 2021-02-23

Başvurular — `TB_User`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1141579105"></a>
### `dbo._GetArticleData` · İzle
6 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1141579105 · son DDL 2021-02-23

Başvurular — `_Notice`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1157579162"></a>
### `dbo._GetConcurrentUserLog` · P3
137 satır · SELECT×8 INSERT×6 · 1 bağımlılık kaydı · ID 1157579162 · son DDL 2021-02-23

Başvurular — `_ShardCurrentUser`

- **P3 DÖNGÜ** — L23 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L82 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L93 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L74 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o446624634"></a>
### `dbo._GetSilkDataForGameServer` · P3
32 satır · SELECT×1 · 1 bağımlılık kaydı · ID 446624634 · son DDL 2021-02-23

Başvurular — `sk_silk`

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GetSilkDataForGameServer_bak` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L28 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1422628111"></a>
### `dbo._GetSilkDataForGameServer_bak` · P3
29 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1422628111 · son DDL 2021-02-23

Başvurular — `sk_silk`

- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.
- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GetSilkDataForGameServer` için şema, çağıran ve yetkileri kıyasla.
- **P3 OKUMA** — L25 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1294627655"></a>
### `dbo._GetSilkHistory` · P3
59 satır · EXEC×1 · 0 bağımlılık kaydı · ID 1294627655 · son DDL 2007-06-25

- **P3 DİNAMİK** — L55 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.

<a id="o1173579219"></a>
### `dbo._GetSMLog` · P3
34 satır · SELECT×4 · 1 bağımlılık kaydı · ID 1173579219 · son DDL 2021-02-23

Başvurular — `_SMCLog`

- **P3 OKUMA** — L11 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1189579276"></a>
### `dbo._GetUserInfo` · İzle
6 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1189579276 · son DDL 2021-02-23

Başvurular — `TB_User`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1205579333"></a>
### `dbo._GetUserJID` · İzle
11 satır · SELECT×3 · 1 bağımlılık kaydı · ID 1205579333 · son DDL 2021-02-23

Başvurular — `TB_USer`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1221579390"></a>
### `dbo._InitCharStat` · İzle
21 satır · SELECT×1 UPDATE×2 · 2 bağımlılık kaydı · ID 1221579390 · son DDL 2022-05-01

Başvurular — `SRO_VT_SHARD.dbo._Char`, `SRO_VT_SHARD.dbo._CharSkillMastery`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1237579447"></a>
### `dbo._IPStatistics` · İzle
10 satır · SELECT×2 · 1 bağımlılık kaydı · ID 1237579447 · son DDL 2021-02-23

Başvurular — `_LoginLogoutStatistics`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1253579504"></a>
### `dbo._IPStatisticsOnUserLogin` · P3
9 satır · SELECT×1 INSERT×1 · 1 bağımlılık kaydı · ID 1253579504 · son DDL 2021-02-23

Başvurular — `_LoginLogoutStatistics`

- **P3 KİMLİK** — L7 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o1269579561"></a>
### `dbo._IPStatisticsOnUserLogout` · İzle
5 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1269579561 · son DDL 2021-02-23

Başvurular — `_LoginLogoutStatistics`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1378103950"></a>
### `dbo._ManageShardCharacter` · P3
69 satır · SELECT×4 INSERT×3 UPDATE×6 · 1 bağımlılık kaydı · ID 1378103950 · son DDL 2021-02-23

Başvurular — `SR_CharNames`

- **P3 YILDIZ** — L12 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o974626515"></a>
### `dbo._ManageShardCharName` · P3
27 satır · SELECT×1 INSERT×1 UPDATE×1 DELETE×1 · 1 bağımlılık kaydı · ID 974626515 · son DDL 2022-05-01

Başvurular — `SR_ShardCharNames`

- **P3 YILDIZ** — L11 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1301579675"></a>
### `dbo._QueryActivePunishmet` · P3
9 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1301579675 · son DDL 2021-02-23

Başvurular — `_BlockedUser`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1317579732"></a>
### `dbo._QueryBlockGuide` · P3
13 satır · SELECT×2 · 2 bağımlılık kaydı · ID 1317579732 · son DDL 2021-02-23

Başvurular — `_BlockedUser`, `_Punishment`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1333579789"></a>
### `dbo._QueryCharOwnedUser` · P3
32 satır · SELECT×4 INSERT×1 · 2 bağımlılık kaydı · ID 1333579789 · son DDL 2021-02-23

Başvurular — `SR_CharNames`, `TB_User`

- **P3 DÖNGÜ** — L13 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 YILDIZ** — L16 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L9 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o1349579846"></a>
### `dbo._QueryUser` · P3
9 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1349579846 · son DDL 2021-02-23

Başvurular — `TB_User`

- **P3 OKUMA** — L8 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1365579903"></a>
### `dbo._QueryUserByUserID` · İzle
8 satır · SELECT×1 · 2 bağımlılık kaydı · ID 1365579903 · son DDL 2021-02-23

Başvurular — `SR_CharNames`, `TB_User`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1982630106"></a>
### `dbo._RegisterAutomatedPunishment` · P3
60 satır · SELECT×7 INSERT×2 · 3 bağımlılık kaydı · ID 1982630106 · son DDL 2021-02-23

Başvurular — `TB_User`, `_BlockedUser`, `_Punishment`

- **P3 KİMLİK** — L44 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L26 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1381579960"></a>
### `dbo._RegisterPunishment` · P3
46 satır · SELECT×6 INSERT×2 · 3 bağımlılık kaydı · ID 1381579960 · son DDL 2022-05-01

Başvurular — `TB_User`, `_BlockedUser`, `_Punishment`

- **P3 KİMLİK** — L30 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L20 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1397580017"></a>
### `dbo._UpdateArticleData` · İzle
7 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1397580017 · son DDL 2021-02-23

Başvurular — `_Notice`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1413580074"></a>
### `dbo._UpdatePunishment` · P3
48 satır · SELECT×6 INSERT×2 UPDATE×1 DELETE×1 · 3 bağımlılık kaydı · ID 1413580074 · son DDL 2022-05-01

Başvurular — `TB_User`, `_BlockedUser`, `_Punishment`

- **P3 KİMLİK** — L39 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.
- **P3 OKUMA** — L18 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2030630277"></a>
### `dbo._UpdateSiegeFortressStatus` · P3
43 satır · SELECT×1 INSERT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 2030630277 · son DDL 2021-02-23

Başvurular — `dbo.__SiegeFortressStatus__`

- **P3 OKUMA** — L18 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o2046630334"></a>
### `dbo._UpdateSiegeFortressTaxRatio` · P3
24 satır · SELECT×1 UPDATE×1 · 1 bağımlılık kaydı · ID 2046630334 · son DDL 2021-02-23

Başvurular — `dbo.__SiegeFortressStatus__`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1390627997"></a>
### `dbo._UpdateTrijobRankingStatus` · İzle
38 satır · SELECT×1 INSERT×1 UPDATE×2 DELETE×2 · 2 bağımlılık kaydı · ID 1390627997 · son DDL 2021-02-23

Başvurular — `__TrijobRankingStatus__`, `__TrijobRanking__`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1429580131"></a>
### `dbo._ViewContentUser` · P3
58 satır · SELECT×5 INSERT×1 · 3 bağımlılık kaydı · ID 1429580131 · son DDL 2021-02-23

Başvurular — `TB_User`, `_BlockedUser`, `_Punishment`

- **P3 DÖNGÜ** — L26 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 YILDIZ** — L44 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L16 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o987150562"></a>
### `dbo.FAQ_InsertBook` · P3
29 satır · SELECT×2 INSERT×1 · 1 bağımlılık kaydı · ID 987150562 · son DDL 2021-02-23

Başvurular — `BOOKS`

- **P3 KİMLİK** — L25 · Tetikleyici başka kimlik üretebilir. OUTPUT INSERTED veya SCOPE_IDENTITY ile doğrula.

<a id="o587149137"></a>
### `dbo.pg_AdminChangePassL1` · P2
25 satır · SELECT×1 UPDATE×2 · 2 bağımlılık kaydı · ID 587149137 · son DDL 2021-02-23

Başvurular — `TB_Net2E`, `TB_User`

- **P2 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 YILDIZ** — L9 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o603149194"></a>
### `dbo.pg_AdminChangePassL2` · P2
24 satır · SELECT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 603149194 · son DDL 2021-02-23

Başvurular — `TB_Net2E`, `TB_User`

- **P2 İŞLEM** — L12 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 YILDIZ** — L13 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o539148966"></a>
### `dbo.pg_ChangePassL1` · P2
28 satır · SELECT×1 UPDATE×2 · 2 bağımlılık kaydı · ID 539148966 · son DDL 2021-02-23

Başvurular — `TB_Net2E`, `TB_User`

- **P2 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 YILDIZ** — L13 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o555149023"></a>
### `dbo.pg_ChangePassL2` · P2
24 satır · SELECT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 555149023 · son DDL 2021-02-23

Başvurular — `TB_Net2E`, `TB_User`

- **P2 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 YILDIZ** — L12 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o619149251"></a>
### `dbo.pg_ResetPassL1` · P2
25 satır · SELECT×1 UPDATE×2 · 2 bağımlılık kaydı · ID 619149251 · son DDL 2021-02-23

Başvurular — `TB_Net2E`, `TB_User`

- **P2 İŞLEM** — L8 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 YILDIZ** — L9 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o2062630391"></a>
### `dbo.sp_ChangePassword1` · P2
26 satır · SELECT×1 UPDATE×2 · 2 bağımlılık kaydı · ID 2062630391 · son DDL 2021-02-23

Başvurular — `TB_Net2E`, `TB_User`

- **P2 İŞLEM** — L10 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 YILDIZ** — L11 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o2078630448"></a>
### `dbo.sp_ChangePassword2` · P2
22 satır · SELECT×1 UPDATE×1 · 2 bağımlılık kaydı · ID 2078630448 · son DDL 2021-02-23

Başvurular — `TB_Net2E`, `TB_User`

- **P2 İŞLEM** — L10 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 YILDIZ** — L11 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o2094630505"></a>
### `dbo.sp_ResetPassword` · P2
39 satır · SELECT×2 UPDATE×3 · 2 bağımlılık kaydı · ID 2094630505 · son DDL 2021-02-23

Başvurular — `TB_Net2E`, `TB_User`

- **P2 İŞLEM** — L10 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.
- **P3 YILDIZ** — L12 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o2110630562"></a>
### `dbo.usp_AddUser` · P2
38 satır · SELECT×1 INSERT×2 · 2 bağımlılık kaydı · ID 2110630562 · son DDL 2021-02-23

Başvurular — `tb_Net2E`, `tb_user`

- **P2 İŞLEM** — L25 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o571149080"></a>
### `dbo.usp_ChangeEmail` · P3
36 satır · SELECT×6 UPDATE×2 · 2 bağımlılık kaydı · ID 571149080 · son DDL 2021-02-23

Başvurular — `TB_Net2e`, `tb_user`

- **P3 İŞLEM** — L11 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o2126630619"></a>
### `dbo.usp_EditInfo` · P2
30 satır · UPDATE×2 · 2 bağımlılık kaydı · ID 2126630619 · son DDL 2021-02-23

Başvurular — `tb_Net2E`, `tb_User`

- **P2 İŞLEM** — L19 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

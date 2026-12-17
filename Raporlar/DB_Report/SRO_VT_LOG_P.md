# SRO_VT_LOG · Prosedür incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o2057058364"></a>
### `dbo._AddLogChar` · İzle
33 satır · INSERT×4 · 1 bağımlılık kaydı · ID 2057058364 · son DDL 2021-02-23

Başvurular — `_LogEventChar`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o741577680"></a>
### `dbo._AddLogItem` · İzle
51 satır · INSERT×5 · 2 bağımlılık kaydı · ID 741577680 · son DDL 2021-02-23

Başvurular — `_LogCashItem`, `_LogEventItem`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o933578364"></a>
### `dbo._AddLogSchedule` · İzle
11 satır · INSERT×1 · 1 bağımlılık kaydı · ID 933578364 · son DDL 2021-02-23

Başvurular — `_LogSchedule`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o821577965"></a>
### `dbo._AddLogServerEvent` · İzle
19 satır · INSERT×2 · 1 bağımlılık kaydı · ID 821577965 · son DDL 2021-02-23

Başvurular — `_LogServerEvent`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o725577623"></a>
### `dbo._AddLogSiegeFortress` · İzle
23 satır · INSERT×2 · 1 bağımlılık kaydı · ID 725577623 · son DDL 2021-02-23

Başvurular — `_LogEventSiegeFortress`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2089058478"></a>
### `dbo._CalcWithdrawGold_Mastery` · P3
26 satır · SELECT×1 · 2 bağımlılık kaydı · ID 2089058478 · son DDL 2022-05-01

Başvurular — `SRO_VT_SHARD.dbo.CalcWithdrwaGold_Skill_n_Mastery`, `SRO_VT_SHARD.dbo._RefDropGold`

- **P3 DÖNGÜ** — L19 · Çıkış koşulunu boş ve büyük girdide sına.

<a id="o901578250"></a>
### `dbo._LogEventItem_Copy_dwData_To_Gold` · P3
122 satır · EXEC×14 · 1 bağımlılık kaydı · ID 901578250 · son DDL 2021-02-23

Başvurular — `_Update_LogEventItem`

- **P3 AD** — Adı test veya kopya izlenimi veriyor. Üretim çağrısı, iş ve izin geçmişini doğrula.
- **P3 İŞLEM** — L6 · TRY/CATCH ve XACT_ABORT ON görünmüyor. Ara hata sonrası @@TRANCOUNT ve geri almayı sına.

<a id="o37575172"></a>
### `dbo._Report_SpendTimePerLevel` · P3
61 satır · SELECT×4 INSERT×1 UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 37575172 · son DDL 2021-02-23

Başvurular — `_LogEventChar`, `_TempLevelDistribution`

- **P3 DÖNGÜ** — L21 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L29 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L6 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L38 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2105058535"></a>
### `dbo._ReportDailyLog_All` · İzle
18 satır · SELECT×3 EXEC×3 · 3 bağımlılık kaydı · ID 2105058535 · son DDL 2021-02-23

Başvurular — `_ReportDailyLog_ConcurrentUser`, `_ReportDailyLog_Connection`, `_ReportDailyLog_Level`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o2121058592"></a>
### `dbo._ReportDailyLog_ConcurrentUser` · P3
107 satır · SELECT×9 INSERT×2 UPDATE×1 DELETE×2 · 4 bağımlılık kaydı · ID 2121058592 · son DDL 2021-02-23

Başvurular — `_LogChar`, `_LogEventChar`, `_TempConcurrentUser`, `_TempConnectedChar`

- **P3 DÖNGÜ** — L55 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L18 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L68 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o2137058649"></a>
### `dbo._ReportDailyLog_Connection` · P3
99 satır · SELECT×7 INSERT×1 UPDATE×3 DELETE×1 · 4 bağımlılık kaydı · ID 2137058649 · son DDL 2021-02-23

Başvurular — `_CharNameList`, `_LogChar`, `_LogEventChar`, `_TempConnectionLog`

- **P3 DÖNGÜ** — L42 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L36 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o5575058"></a>
### `dbo._ReportDailyLog_Level` · P3
73 satır · SELECT×8 INSERT×2 UPDATE×1 DELETE×1 · 2 bağımlılık kaydı · ID 5575058 · son DDL 2021-02-23

Başvurular — `_Char`, `_TempLevelDistribution`

- **P3 DÖNGÜ** — L36 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L49 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o21575115"></a>
### `dbo._ReportDailyLog_TotalUser` · P3
55 satır · SELECT×4 INSERT×1 DELETE×1 · 2 bağımlılık kaydı · ID 21575115 · son DDL 2021-02-23

Başvurular — `_LogEventChar`, `_TempConnectedChar`

- **P3 DÖNGÜ** — L36 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L38 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L17 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L30 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o613577224"></a>
### `dbo._Statistics_Gold_Increment_By_Trade` · P3
103 satır · SELECT×4 INSERT×1 UPDATE×5 DELETE×1 · 2 bağımlılık kaydı · ID 613577224 · son DDL 2021-02-23

Başvurular — `_LogEventItem`, `__StatisticsGoldIncrementData__`

- **P3 DÖNGÜ** — L50 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 OKUMA** — L68 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.
- **P3 YILDIZ** — L16 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.
- **P3 İMLEÇ** — L66 · Büyük girdide küme tabanlı alternatifle planı karşılaştır.

<a id="o885578193"></a>
### `dbo._Update_LogEventItem` · İzle
24 satır · UPDATE×2 · 1 bağımlılık kaydı · ID 885578193 · son DDL 2021-02-23

Başvurular — `dbo._LogEventItem`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

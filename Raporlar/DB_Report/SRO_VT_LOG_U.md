# SRO_VT_LOG · Tablo incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o1977058079"></a>
### `dbo._LogCashItem` · P3
17 satır · 512 KiB · 5 sütun · PK — · 2 indeks · 0 FK · 0 CHECK · ID 1977058079 · son DDL 2006-04-27

İndeksler — `IX__LogCashItem` (RefItemID) O/Y 0/17 / `IX__LogCashItemSerial` (Serial64) O/Y 0/17

Yerel statik çağıran / başvuran (1) — `dbo._AddLogItem`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o1993058136"></a>
### `dbo._LogEventChar` · P3
291 satır · 56 KiB · 7 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 1993058136 · son DDL 2006-04-27

İndeksler — `IX__LogEventChar` (CharID) O/Y 0/294

Yerel statik çağıran / başvuran (5) — `dbo._AddLogChar`, `dbo._ReportDailyLog_ConcurrentUser`, `dbo._ReportDailyLog_Connection`, `dbo._ReportDailyLog_TotalUser`, `dbo._Report_SpendTimePerLevel`

- **P3 IX-MALİYET** — `IX__LogEventChar` için 294 güncelleme, sıfır okuma. Tam iş döngüsünde yeniden ölç.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o2009058193"></a>
### `dbo._LogEventItem` · P3
133 satır · 56 KiB · 12 sütun · PK — · 2 indeks · 0 FK · 0 CHECK · ID 2009058193 · son DDL 2006-04-27

İndeksler — `IX__LogEventItem` (CharID) O/Y 0/133 / `IX__LogEventItemSerial` (Serial64) O/Y 0/133

Yerel statik çağıran / başvuran (3) — `dbo._AddLogItem`, `dbo._Statistics_Gold_Increment_By_Trade`, `dbo._Update_LogEventItem`

- **P3 IX-MALİYET** — `IX__LogEventItemSerial` için 133 güncelleme, sıfır okuma. Tam iş döngüsünde yeniden ölç.
- **P3 IX-MALİYET** — `IX__LogEventItem` için 133 güncelleme, sıfır okuma. Tam iş döngüsünde yeniden ölç.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o709577566"></a>
### `dbo._LogEventSiegeFortress` · P3
0 satır · 0 KiB · 8 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 709577566 · son DDL 2008-11-10

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo._AddLogSiegeFortress`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o917578307"></a>
### `dbo._LogSchedule` · P3
34 satır · 32 KiB · 7 sütun · PK — · 2 indeks · 0 FK · 0 CHECK · ID 917578307 · son DDL 2010-11-30

İndeksler — `CX_LOG_SCHEDULE_OCCURETIME` (OccureTime) O/Y 0/39 / `IX_LOG_SCHEDULE_IDX` (ID) O/Y 0/39

Yerel statik çağıran / başvuran (1) — `dbo._AddLogSchedule`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o789577851"></a>
### `dbo._LogServerEvent` · P3
0 satır · 0 KiB · 5 sütun · PK ID · 3 indeks · 0 FK · 0 CHECK · ID 789577851 · son DDL 2010-01-22

İndeksler — `PK___LogServerEvent__300424B4` (ID) UQ O/Y ?/? / `IX_LogServerEvent_EventTime` (EventTime) O/Y ?/? / `IX_LogServerEvent_ServerEventID` (ServerEventID) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo._AddLogServerEvent`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1317579732"></a>
### `dbo._TempWithdraw` · P3
0 satır · 0 KiB · 4 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1317579732 · son DDL 2022-04-24

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o773577794"></a>
### `sro_servers_vt.__StatisticsGoldIncrementData__` · P3
0 satır · 0 KiB · 5 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 773577794 · son DDL 2009-08-18

İndeksler — yok

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

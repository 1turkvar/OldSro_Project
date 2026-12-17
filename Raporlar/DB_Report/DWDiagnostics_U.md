# DWDiagnostics · Tablo incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o1077578877"></a>
### `dbo.pdw_component_alerts_data` · İzle
10000 satır · 984 KiB · 11 sütun · PK Builtin_RowId · 2 indeks · 0 FK · 0 CHECK · ID 1077578877 · son DDL 2026-12-05

İndeksler — `PK_pdw_component_alerts_data` (Builtin_RowId) UQ O/Y ?/? / `IX_pdw_component_alerts_data` (Builtin_DateTimeEntryCreated) O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo.dm_pdw_component_health_alerts`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1557580587"></a>
### `dbo.pdw_component_health_data` · P3
0 satır · 0 KiB · 13 sütun · PK Builtin_RowId · 3 indeks · 0 FK · 0 CHECK · ID 1557580587 · son DDL 2026-12-05

İndeksler — `PK_pdw_component_health_data` (Builtin_RowId) UQ O/Y ?/? / `IX_pdw_component_health_data` (Builtin_DateTimeEntryCreated) O/Y ?/? / `IX_pdw_component_health_data_SourceNameNodeId` (CustomContext.SourceName, CustomContext.CurrentNode.Id) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo.PublishHealthStatusData`, `dbo.dm_pdw_component_health_status`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1653580929"></a>
### `dbo.pdw_component_health_data_lock` · P3
11 satır · 16 KiB · 2 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 1653580929 · son DDL 2026-12-05

İndeksler — yok

Yerel statik çağıran / başvuran (2) — `dbo.PublishHealthStatusData`, `dbo.UpgradeDWDiagnostics`

- **P3 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.

<a id="o917578307"></a>
### `dbo.pdw_diagnostics_sessions` · P3
0 satır · 0 KiB · 6 sütun · PK session_name · 1 indeks · 0 FK · 0 CHECK · ID 917578307 · son DDL 2026-12-05

İndeksler — `PK__pdw_diag__08F643FB2CC94FF7` (session_name) UQ O/Y 1173/0

Yerel statik çağıran / başvuran (2) — `dbo.UpgradeDWDiagnostics`, `dbo.pdw_diag_sessions`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1589580701"></a>
### `dbo.pdw_errors` · İzle
10000 satır · 2056 KiB · 16 sütun · PK Builtin_RowId · 2 indeks · 0 FK · 0 CHECK · ID 1589580701 · son DDL 2026-12-05

İndeksler — `PK_pdw_errors` (Builtin_RowId) UQ O/Y 9/9 / `IX_pdw_errors` (Builtin_DateTimeEntryCreated) O/Y 9/9

Yerel statik çağıran / başvuran (1) — `dbo.UpgradeDWDiagnostics`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1621580815"></a>
### `dbo.pdw_health_components_data` · P3
0 satır · 0 KiB · 19 sütun · PK Builtin_RowId · 1 indeks · 0 FK · 0 CHECK · ID 1621580815 · son DDL 2026-12-05

İndeksler — `PK_pdw_health_components_data` (Builtin_RowId) UQ O/Y ?/?

Yerel statik çağıran / başvuran (6) — `dbo.UpgradeDWDiagnostics`, `dbo.pdw_health_alerts`, `dbo.pdw_health_component_groups`, `dbo.pdw_health_component_properties`, `dbo.pdw_health_component_status_mappings`, `dbo.pdw_health_components`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1317579732"></a>
### `dbo.pdw_loader_backup_run_details_data` · P3
0 satır · 0 KiB · 10 sütun · PK Builtin_RowId · 2 indeks · 0 FK · 0 CHECK · ID 1317579732 · son DDL 2026-12-05

İndeksler — `PK_pdw_loader_backup_run_details_data` (Builtin_RowId) UQ O/Y ?/? / `IX_pdw_loader_backup_run_details_data` (Builtin_DateTimeEntryCreated) O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1285579618"></a>
### `dbo.pdw_loader_backup_runs_data` · P3
0 satır · 0 KiB · 22 sütun · PK Builtin_RowId · 2 indeks · 0 FK · 0 CHECK · ID 1285579618 · son DDL 2026-12-05

İndeksler — `PK_pdw_loader_backup_runs_data` (Builtin_RowId) UQ O/Y ?/? / `IX_pdw_loader_backup_runs_data` (Builtin_DateTimeEntryCreated) O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1349579846"></a>
### `dbo.pdw_loader_run_stages_data` · P3
0 satır · 0 KiB · 10 sütun · PK Builtin_RowId · 2 indeks · 0 FK · 0 CHECK · ID 1349579846 · son DDL 2026-12-05

İndeksler — `PK_pdw_loader_backup_run_stages_data` (Builtin_RowId) UQ O/Y ?/? / `IX_pdw_loader_run_stages_data` (Builtin_DateTimeEntryCreated) O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1173579219"></a>
### `dbo.pdw_os_event_logs` · İzle
10000 satır · 1152 KiB · 13 sütun · PK Builtin_RowId · 2 indeks · 0 FK · 0 CHECK · ID 1173579219 · son DDL 2026-12-05

İndeksler — `PK_pdw_os_event_logs` (Builtin_RowId) UQ O/Y ?/? / `IX_pdw_os_event_logs` (Builtin_DateTimeEntryCreated) O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1237579447"></a>
### `dbo.pdw_performance_data` · P3
0 satır · 0 KiB · 10 sütun · PK Builtin_RowId · 2 indeks · 0 FK · 0 CHECK · ID 1237579447 · son DDL 2026-12-05

İndeksler — `PK_pdw_performance_data` (Builtin_RowId) UQ O/Y ?/? / `IX_pdw_performance_data` (Builtin_DateTimeEntryCreated) O/Y ?/?

Yerel statik çağıran / başvuran (2) — `dbo.PublishPerformanceCounterData`, `dbo.dm_pdw_os_performance_counters`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o901578250"></a>
### `dbo.pdw_population_template` · P2
12800 satır · 152 KiB · 1 sütun · PK — · 0 indeks · 0 FK · 0 CHECK · ID 901578250 · son DDL 2026-12-05

İndeksler — yok

Yerel statik çağıran / başvuran (1) — `dbo.UpgradeDWDiagnostics`

- **P2 PK-YOK** — Tekil anahtar da görünmüyor. Yazılabilir veride iş anahtarını ve tekrarları ölç. Ara tablo veya günlükse gereksinimi doğrula.
- **P3 HEAP** — Yığın tablo. Tarama maliyetini ve iletilen kayıtları ölç.

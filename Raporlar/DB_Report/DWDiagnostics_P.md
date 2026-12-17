# DWDiagnostics · Prosedür incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o1685581043"></a>
### `dbo.PublishHealthStatusData` · P3
111 satır · SELECT×4 INSERT×1 UPDATE×1 DELETE×2 MERGE×1 · 2 bağımlılık kaydı · ID 1685581043 · son DDL 2026-12-05

Başvurular — `pdw_component_health_data`, `pdw_component_health_data_lock`

- **P3 OKUMA** — L18 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L110 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1429580131"></a>
### `dbo.PublishPerformanceCounterData` · P3
61 satır · SELECT×2 INSERT×1 UPDATE×1 MERGE×1 · 1 bağımlılık kaydı · ID 1429580131 · son DDL 2026-12-05

Başvurular — `pdw_performance_data`

- **P3 YILDIZ** — L58 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

<a id="o1445580188"></a>
### `dbo.UpgradeDWDiagnostics` · P3
1086 satır · SELECT×3 INSERT×4 UPDATE×1 DELETE×2 EXEC×32 · 5 bağımlılık kaydı · ID 1445580188 · son DDL 2026-12-05

Başvurular — `DWDiagnostics.dbo.pdw_diagnostics_sessions`, `dbo.pdw_component_health_data_lock`, `dbo.pdw_errors`, `dbo.pdw_health_components_data`, `dbo.pdw_population_template`

- **P3 DÖNGÜ** — L460 · Çıkış koşulunu boş ve büyük girdide sına.
- **P3 DİNAMİK** — L51 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 YILDIZ** — L301 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

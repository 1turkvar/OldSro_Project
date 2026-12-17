# DWConfiguration · Prosedür incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o1189579276"></a>
### `dbo.sp_pdw_polybase_authorize` · İzle
8 satır · EXEC×1 · 0 bağımlılık kaydı · ID 1189579276 · son DDL 2026-12-05

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1173579219"></a>
### `dbo.sp_pdw_sm_detach` · İzle
8 satır · EXEC×1 · 0 bağımlılık kaydı · ID 1173579219 · son DDL 2026-12-05

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1205579333"></a>
### `dbo.UpgradeDWConfiguration` · P3
1087 satır · SELECT×80 INSERT×74 UPDATE×52 DELETE×14 EXEC×13 · 5 bağımlılık kaydı · ID 1205579333 · son DDL 2026-12-05

Başvurular — `DWConfiguration.dbo.configuration_properties`, `DWConfiguration.dbo.database_file`, `DWConfiguration.dbo.pdw_sp_configure`, `dbo.configuration_properties`, `dbo.filegroup`

- **P3 DİNAMİK** — L187 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 YILDIZ** — L59 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

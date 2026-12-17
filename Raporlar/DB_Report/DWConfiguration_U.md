# DWConfiguration · Tablo incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o933578364"></a>
### `dbo.compute_node` · İzle
1 satır · 16 KiB · 8 sütun · PK id · 1 indeks · 0 FK · 0 CHECK · ID 933578364 · son DDL 2026-12-05

İndeksler — `PK_compute_node` (id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1141579105"></a>
### `dbo.configuration_properties` · İzle
166 satır · 104 KiB · 7 sütun · PK id,key · 1 indeks · 0 FK · 0 CHECK · ID 1141579105 · son DDL 2026-12-05

İndeksler — `PK_configuration_properties` (id, key) UQ O/Y 2/0

Yerel statik çağıran / başvuran (1) — `dbo.UpgradeDWConfiguration`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1077578877"></a>
### `dbo.database_file` · İzle
22 satır · 16 KiB · 5 sütun · PK sequence,filegroup_id · 1 indeks · 0 FK · 0 CHECK · ID 1077578877 · son DDL 2026-12-05

İndeksler — `PK_database_file` (sequence, filegroup_id) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo.UpgradeDWConfiguration`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o997578592"></a>
### `dbo.distribution` · İzle
8 satır · 16 KiB · 4 sütun · PK id · 1 indeks · 0 FK · 0 CHECK · ID 997578592 · son DDL 2026-12-05

İndeksler — `PK_distribution` (id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1045578763"></a>
### `dbo.filegroup` · İzle
15 satır · 16 KiB · 8 sütun · PK id · 1 indeks · 0 FK · 0 CHECK · ID 1045578763 · son DDL 2026-12-05

İndeksler — `PK_filegroup` (id) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo.UpgradeDWConfiguration`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o901578250"></a>
### `dbo.node` · İzle
1 satır · 16 KiB · 5 sütun · PK id · 1 indeks · 0 FK · 0 CHECK · ID 901578250 · son DDL 2026-12-05

İndeksler — `PK_node` (id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1285579618"></a>
### `dbo.pdw_sp_configure` · İzle
4 satır · 16 KiB · 5 sütun · PK name · 1 indeks · 0 FK · 0 CHECK · ID 1285579618 · son DDL 2026-12-05

İndeksler — `PK_name` (name) UQ O/Y ?/?

Yerel statik çağıran / başvuran (1) — `dbo.UpgradeDWConfiguration`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1221579390"></a>
### `dbo.version_history` · İzle
1 satır · 16 KiB · 2 sütun · PK version · 1 indeks · 0 FK · 0 CHECK · ID 1221579390 · son DDL 2026-12-05

İndeksler — `PK_version_history` (version) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

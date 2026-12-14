# SRO_CERTIFICATION · Tablo incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o901578250"></a>
### `dbo.Content` · İzle
49 satır · 16 KiB · 2 sütun · PK nID · 1 indeks · 0 FK · 0 CHECK · ID 901578250 · son DDL 2026-12-11

İndeksler — `PK__Content__3214EC2719B8A7C8` (nID) UQ O/Y 20/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o933578364"></a>
### `dbo.Division` · İzle
1 satır · 16 KiB · 3 sütun · PK nID · 1 indeks · 0 FK · 0 CHECK · ID 933578364 · son DDL 2026-12-11

İndeksler — `PK__Division__3214EC271A898B6D` (nID) UQ O/Y 20/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o965578478"></a>
### `dbo.Farm` · P3
1 satır · 16 KiB · 4 sütun · PK nID · 1 indeks · 1 FK · 0 CHECK · ID 965578478 · son DDL 2026-12-11

İndeksler — `PK__Farm__3214EC278DCA4064` (nID) UQ O/Y 20/0

- **P3 FK-IX** — `FK_Farm_Division` `nDivisionID` → `dbo.Division` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o997578592"></a>
### `dbo.FarmContent` · P3
1 satır · 16 KiB · 3 sütun · PK nID · 1 indeks · 2 FK · 0 CHECK · ID 997578592 · son DDL 2026-12-11

İndeksler — `PK__FarmContent` (nID) UQ O/Y 20/0

- **P3 FK-IX** — `FK_FarmContent_Content` `nContentID` → `dbo.Content` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK_FarmContent_Farm` `nFarmID` → `dbo.Farm` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1029578706"></a>
### `dbo.Module` · İzle
14 satır · 16 KiB · 2 sütun · PK nID · 1 indeks · 0 FK · 0 CHECK · ID 1029578706 · son DDL 2026-12-11

İndeksler — `PK__Module__DF98CDFD044D026C` (nID) UQ O/Y 20/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1061578820"></a>
### `dbo.ServerBody` · İzle
23 satır · 16 KiB · 10 sütun · PK nID · 1 indeks · 0 FK · 0 CHECK · ID 1061578820 · son DDL 2026-12-11

İndeksler — `PK__F3rre` (nID) UQ O/Y 20/0

Yerel statik çağıran / başvuran (1) — `dbo._UpdateAgentCount`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1093578934"></a>
### `dbo.ServerCord` · İzle
102 satır · 16 KiB · 5 sütun · PK nID · 1 indeks · 0 FK · 0 CHECK · ID 1093578934 · son DDL 2026-12-11

İndeksler — `PK__ServerCo__3214EC278202D17A` (nID) UQ O/Y 20/0

Yerel statik çağıran / başvuran (1) — `dbo._UpdateAgentCount`

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1125579048"></a>
### `dbo.ServerMachine` · P3
1 satır · 16 KiB · 5 sütun · PK nID · 1 indeks · 1 FK · 0 CHECK · ID 1125579048 · son DDL 2026-12-11

İndeksler — `PK__ServerMa__3214EC276F13B687` (nID) UQ O/Y 20/0

- **P3 FK-IX** — `FK_ServerMachine_Division` `nDivisionID` → `dbo.Division` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1157579162"></a>
### `dbo.Shard` · P3
1 satır · 16 KiB · 8 sütun · PK nID · 1 indeks · 2 FK · 0 CHECK · ID 1157579162 · son DDL 2026-12-11

İndeksler — `PK__Shard__3214EC270B93CBD2` (nID) UQ O/Y 20/0

Yerel statik çağıran / başvuran (2) — `dbo._UpdateShardMaxUser`, `dbo._UpdateShardName`

- **P3 FK-IX** — `FK_Shard_Content` `nContentID` → `dbo.Content` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 FK-IX** — `FK_Shard_Farm` `nFarmID` → `dbo.Farm` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

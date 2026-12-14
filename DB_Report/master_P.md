# master · Prosedür incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o1239675464"></a>
### `dbo._ExistsServiceOffRentItem` · P3
14 satır · SELECT×2 · 2 bağımlılık kaydı · ID 1239675464 · son DDL 2026-12-10

Başvurular — `SRO_VT_SHARD.dbo._Items`, `SRO_VT_SHARD.dbo._RefRentItem`

- **P3 OKUMA** — L7 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.
- **P3 YILDIZ** — L7 · Sonuç sözleşmesi varsa sütunları adlandır. EXISTS alt sorgularında değişiklik gerekmez.

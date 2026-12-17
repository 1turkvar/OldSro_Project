# SILKROAD_R_SHARD · Tetikleyici incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o1782401519"></a>
### `dbo._AccountJID_TR_U` · P2
25 satır · SELECT×1 INSERT×1 UPDATE×2 EXEC×1 · 3 bağımlılık kaydı · ID 1782401519 · son DDL 2023-04-06

Olay — dbo._AccountJID · UPDATE · AFTER · etkin

Başvurular — `_LogEventGold_new`, `deleted`, `inserted`

- **P2 ÇOKLU** — L16 · deleted ve inserted tek değişken grubuna indirgeniyor. Çoklu değişikliklerde eşik aşan kayıtlar atlanabilir. Anahtar üzerinden JOIN ve INSERT SELECT kullan.

<a id="o1798401576"></a>
### `dbo._Char_TR_U` · P2
50 satır · SELECT×5 INSERT×3 UPDATE×2 EXEC×2 · 5 bağımlılık kaydı · ID 1798401576 · son DDL 2023-04-06

Olay — dbo._Char · UPDATE · AFTER · etkin

Başvurular — `_LogEventGoldInfo`, `_LogEventGold_new`, `_User`, `deleted`, `inserted`

- **P2 ÇOKLU** — L26 · deleted ve inserted tek değişken grubuna indirgeniyor. Çoklu değişikliklerde eşik aşan kayıtlar atlanabilir. Anahtar üzerinden JOIN ve INSERT SELECT kullan.
- **P3 DİNAMİK** — L14 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.
- **P3 OKUMA** — L29 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1814401633"></a>
### `dbo._Guild_TR_U` · P2
42 satır · SELECT×2 INSERT×2 UPDATE×3 EXEC×1 · 3 bağımlılık kaydı · ID 1814401633 · son DDL 2023-04-06

Olay — dbo._Guild · UPDATE · AFTER · etkin

Başvurular — `_LogEventGold_new`, `deleted`, `inserted`

- **P2 ÇOKLU** — L16 · deleted ve inserted tek değişken grubuna indirgeniyor. Çoklu değişikliklerde eşik aşan kayıtlar atlanabilir. Anahtar üzerinden JOIN ve INSERT SELECT kullan.

<a id="o1830401690"></a>
### `dbo._GuildWar_TR_U` · P2
23 satır · SELECT×1 INSERT×1 UPDATE×2 · 3 bağımlılık kaydı · ID 1830401690 · son DDL 2023-04-06

Olay — dbo._GuildWar · UPDATE · AFTER · etkin

Başvurular — `_LogEventGold_new`, `deleted`, `inserted`

- **P2 ÇOKLU** — L14 · deleted ve inserted tek değişken grubuna indirgeniyor. Çoklu değişikliklerde eşik aşan kayıtlar atlanabilir. Anahtar üzerinden JOIN ve INSERT SELECT kullan.

<a id="o1846401747"></a>
### `dbo._OpenMarket_TR_U` · P2
27 satır · SELECT×1 INSERT×1 UPDATE×2 · 3 bağımlılık kaydı · ID 1846401747 · son DDL 2023-04-06

Olay — dbo._OpenMarket · UPDATE · AFTER · etkin

Başvurular — `_LogEventGold_new`, `deleted`, `inserted`

- **P2 ÇOKLU** — L18 · deleted ve inserted tek değişken grubuna indirgeniyor. Çoklu değişikliklerde eşik aşan kayıtlar atlanabilir. Anahtar üzerinden JOIN ve INSERT SELECT kullan.

<a id="o1862401804"></a>
### `dbo._SiegeFortress_TR_U` · P2
25 satır · SELECT×1 INSERT×1 UPDATE×2 EXEC×1 · 3 bağımlılık kaydı · ID 1862401804 · son DDL 2023-04-06

Olay — dbo._SiegeFortress · UPDATE · AFTER · etkin

Başvurular — `_LogEventGold_new`, `deleted`, `inserted`

- **P2 ÇOKLU** — L16 · deleted ve inserted tek değişken grubuna indirgeniyor. Çoklu değişikliklerde eşik aşan kayıtlar atlanabilir. Anahtar üzerinden JOIN ve INSERT SELECT kullan.

<a id="o1878401861"></a>
### `dbo._SK_SILK_TR_U` · P2
21 satır · SELECT×1 INSERT×1 UPDATE×2 · 3 bağımlılık kaydı · ID 1878401861 · son DDL 2023-04-06

Olay — dbo.SK_Silk · UPDATE · AFTER · etkin

Başvurular — `_LogEventSilk`, `deleted`, `inserted`

- **P2 ÇOKLU** — L15 · deleted ve inserted tek değişken grubuna indirgeniyor. Çoklu değişikliklerde eşik aşan kayıtlar atlanabilir. Anahtar üzerinden JOIN ve INSERT SELECT kullan.
- **P3 SQL2020** — SQL 2020 · Bağımlılık listesi eksik olabilir. Geçici nesne ve dış hedefleri bağlamında doğrula.

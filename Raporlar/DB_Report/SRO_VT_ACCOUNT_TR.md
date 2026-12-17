# SRO_VT_ACCOUNT · Tetikleyici incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o523148909"></a>
### `dbo.trgPaygate_Trans_Log` · P1
26 satır · SELECT×2 INSERT×1 UPDATE×4 · 2 bağımlılık kaydı · ID 523148909 · son DDL 2021-02-23

Olay — dbo.tb_paygate_trans · INSERT · AFTER · etkin

Başvurular — `tb_partnerInfo`, `tb_paygate_trans`

- **P1 ÇOKLU** — L6 · inserted tek değişken grubuna indirgeniyor. Çoklu ödeme eksik işlenebilir. Hesap bazında sırala, bakiye ve hareketleri tek işlemde topluca güncelle.

# PYS_WebFormDB · Tablo incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o885578193"></a>
### `dbo.ActionLogs` · İzle
80386 satır · 16592 KiB · 7 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 885578193 · son DDL 2026-03-24

İndeksler — `PK_ActionLogs` (Id) UQ O/Y 1/1

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1637580872"></a>
### `dbo.Annotations` · İzle
88 satır · 96 KiB · 10 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1637580872 · son DDL 2026-12-14

İndeksler — `PK_Annotations` (Id) UQ O/Y 3/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o981578535"></a>
### `dbo.AssignmentLists` · İzle
3115 satır · 1288 KiB · 13 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 981578535 · son DDL 2026-12-14

İndeksler — `PK_AssignmentLists` (Id) UQ O/Y 16/1

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o594101157"></a>
### `dbo.AtamaHazirlik1s` · P3
3 satır · 16 KiB · 13 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 594101157 · son DDL 2026-04-16

İndeksler — `PK_AtamaHazirlik1s` (Id) UQ O/Y 2/0

- **P3 FK-IX** — `FK_AtamaHazirlik1s_Personel` `PersonelId` → `dbo.Personel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o446624634"></a>
### `dbo.AtamaHazirlik2s` · P3
0 satır · 0 KiB · 13 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 446624634 · son DDL 2026-12-07

İndeksler — `PK_AtamaHazirlik2s` (Id) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK_AtamaHazirlik2s_Personel` `PersonelId` → `dbo.Personel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o510624862"></a>
### `dbo.AtamaHazirlik3s` · P3
0 satır · 0 KiB · 13 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 510624862 · son DDL 2026-12-07

İndeksler — `PK_AtamaHazirlik3s` (Id) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 FK-IX** — `FK_AtamaHazirlik3s_Personel` `PersonelId` → `dbo.Personel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1314103722"></a>
### `dbo.AtamayaTabiPersonels` · P3
2384 satır · 18664 KiB · 24 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 1314103722 · son DDL 2026-12-14

İndeksler — `PK_AtamayaTabiPersonels` (Id) UQ O/Y 1/1

- **P3 FK-IX** — `FK_AtamayaTabiPersonels_Personel` `PersonelId` → `dbo.Personel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1765581328"></a>
### `dbo.Ayrilma` · İzle
1118 satır · 288 KiB · 17 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1765581328 · son DDL 2026-03-24

İndeksler — `PK_Ayrilma` (Id) UQ O/Y 1/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1378103950"></a>
### `dbo.BakanlikAtamaOnayis` · P3
1 satır · 16 KiB · 12 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 1378103950 · son DDL 2026-08-26

İndeksler — `PK_BakanlikAtamaOnayis` (Id) UQ O/Y ?/?

- **P3 FK-IX** — `FK_BakanlikAtamaOnayis_Personel` `PersonelId` → `dbo.Personel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o2105058535"></a>
### `dbo.Branches` · İzle
43 satır · 16 KiB · 5 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 2105058535 · son DDL 2026-03-24

İndeksler — `PK_Branches` (Id) UQ O/Y 4/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o386100416"></a>
### `dbo.BranchManagers` · İzle
43 satır · 32 KiB · 11 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 386100416 · son DDL 2026-04-06

İndeksler — `PK_BranchManagers` (Id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1157579162"></a>
### `dbo.Calkad` · İzle
46762 satır · 18264 KiB · 17 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1157579162 · son DDL 2026-03-24

İndeksler — `PK_Calkad` (Id) UQ O/Y 1/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1534628510"></a>
### `dbo.CommissionBelgeNets` · İzle
1 satır · 16 KiB · 14 sütun · PK ID · 1 indeks · 0 FK · 0 CHECK · ID 1534628510 · son DDL 2026-12-10

İndeksler — `PK_CommissionBelgeNets` (ID) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1349579846"></a>
### `dbo.CommissionMembers` · İzle
5 satır · 16 KiB · 8 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1349579846 · son DDL 2026-03-24

İndeksler — `PK_CommissionMembers` (Id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o261575970"></a>
### `dbo.Commissions` · İzle
186 satır · 120 KiB · 17 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 261575970 · son DDL 2026-12-14

İndeksler — `PK_Commissions` (Id) UQ O/Y 1/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o213575799"></a>
### `dbo.CommissionStatuses` · İzle
200 satır · 96 KiB · 14 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 213575799 · son DDL 2026-03-25

İndeksler — `PK_CommissionStatuses` (Id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1285579618"></a>
### `dbo.DilekceRehbers` · P3
0 satır · 0 KiB · 4 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1285579618 · son DDL 2026-03-24

İndeksler — `PK_DilekceRehbers` (Id) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o322100188"></a>
### `dbo.Dilekces` · P3
158 satır · 64 KiB · 9 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 322100188 · son DDL 2026-04-02

İndeksler — `PK_Dilekces` (Id) UQ O/Y ?/?

- **P3 FK-IX** — `FK_Dilekces_Personel` `PersonelId` → `dbo.Personel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o309576141"></a>
### `dbo.Disassociations` · İzle
510 satır · 160 KiB · 12 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 309576141 · son DDL 2026-12-14

İndeksler — `PK_Disassociations` (Id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o818101955"></a>
### `dbo.DisGorevInfo` · P3
43331 satır · 22736 KiB · 14 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 818101955 · son DDL 2026-05-14

İndeksler — `PK_DisGorevInfo` (Id) UQ O/Y 1/0

- **P3 FK-IX** — `FK_DisGorevInfo_Personel` `PersonelId` → `dbo.Personel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1509580416"></a>
### `dbo.DocumentSettings` · İzle
1 satır · 16 KiB · 9 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1509580416 · son DDL 2026-03-24

İndeksler — `PK_DocumentSettings` (Id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o226099846"></a>
### `dbo.EvrakArsiv` · İzle
938 satır · 1248 KiB · 10 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 226099846 · son DDL 2026-04-17

İndeksler — `PK_EvrakArsiv` (Id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o898102240"></a>
### `dbo.GeciciGorevInfo` · P3
2888 satır · 1496 KiB · 23 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 898102240 · son DDL 2026-06-09

İndeksler — `PK_GeciciGorevInfo` (Id) UQ O/Y ?/?

- **P3 FK-IX** — `FK_GeciciGorevInfo_Personel` `PersonelId` → `dbo.Personel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o501576825"></a>
### `dbo.GroupPermissions` · P3
61 satır · 16 KiB · 6 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 501576825 · son DDL 2026-12-14

İndeksler — `PK_GroupPermissions` (Id) UQ O/Y 3/0

- **P3 FK-IX** — `FK_GroupPermissions_UserGroups_UserGroupId` `UserGroupId` → `dbo.UserGroups` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1573580644"></a>
### `dbo.HayatAgaci` · İzle
10971 satır · 2376 KiB · 9 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1573580644 · son DDL 2026-03-24

İndeksler — `PK_HayatAgaci` (Id) UQ O/Y 1/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o78623323"></a>
### `dbo.HayatAgaciCabinetConfig` · İzle
13 satır · 16 KiB · 4 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 78623323 · son DDL 2026-10-15

İndeksler — `PK__HayatAga__3214EC070697FACD` (Id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1986106116"></a>
### `dbo.HayatAgaciCMB` · P3
0 satır · 0 KiB · 9 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1986106116 · son DDL 2026-10-15

İndeksler — `PK__HayatAga__3214EC077849DB76` (Id) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2146106686"></a>
### `dbo.HayatAgaciGK` · İzle
80 satır · 40 KiB · 9 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 2146106686 · son DDL 2026-10-15

İndeksler — `PK__HayatAga__3214EC0701D345B0` (Id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1906105831"></a>
### `dbo.HayatAgaciSM` · P3
0 satır · 0 KiB · 9 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1906105831 · son DDL 2026-10-15

İndeksler — `PK__HayatAga__3214EC0773852659` (Id) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2066106401"></a>
### `dbo.HayatAgaciSW` · P3
0 satır · 0 KiB · 9 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 2066106401 · son DDL 2026-10-15

İndeksler — `PK__HayatAga__3214EC077D0E9093` (Id) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o2117582582"></a>
### `dbo.IhracList` · İzle
18 satır · 16 KiB · 13 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 2117582582 · son DDL 2026-03-26

İndeksler — `PK_IhracList` (Id) UQ O/Y 1/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1877581727"></a>
### `dbo.KursBilgisi` · İzle
102936 satır · 39152 KiB · 17 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1877581727 · son DDL 2026-05-14

İndeksler — `PK_KursBilgisi` (Id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o693577509"></a>
### `dbo.OffDuty` · İzle
19 satır · 40 KiB · 23 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 693577509 · son DDL 2026-12-14

İndeksler — `PK_OffDuty` (Id) UQ O/Y 11/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o398624463"></a>
### `dbo.OffDutyBelgeNetTraces` · P3
0 satır · 0 KiB · 11 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 398624463 · son DDL 2026-12-04

İndeksler — `PK_OffDutyBelgeNetTraces` (Id) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o933578364"></a>
### `dbo.OffDutyLeaveTraces` · İzle
34 satır · 16 KiB · 7 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 933578364 · son DDL 2026-12-14

İndeksler — `PK_OffDutyLeaveTraces` (Id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o741577680"></a>
### `dbo.OffDutyTrace` · P2
107 satır · 40 KiB · 10 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 741577680 · son DDL 2026-12-14

İndeksler — `PK_OffDutyTrace` (Id) UQ O/Y 11/0

- **P2 KISIT** — `FK_OffDutyTrace_OffDuty_OffDutyId` güvenilir işaretli değil. İhlalleri say, temiz kopyada yeniden doğrula.
- **P3 FK-IX** — `FK_OffDutyTrace_OffDuty_OffDutyId` `OffDutyId` → `dbo.OffDuty` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1029578706"></a>
### `dbo.Offices` · İzle
4 satır · 16 KiB · 6 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1029578706 · son DDL 2026-12-14

İndeksler — `PK_Offices` (Id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1317579732"></a>
### `dbo.OtherInfos` · P3
0 satır · 0 KiB · 4 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1317579732 · son DDL 2026-03-24

İndeksler — `PK_OtherInfos` (Id) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1685581043"></a>
### `dbo.OverseasRecords` · İzle
835 satır · 344 KiB · 19 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1685581043 · son DDL 2026-03-24

İndeksler — `PK_OverseasRecords` (Id) UQ O/Y 1/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o1010102639"></a>
### `dbo.ParafSettings` · İzle
21 satır · 16 KiB · 7 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1010102639 · son DDL 2026-07-20

İndeksler — `PK_ParafSettings` (Id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o482100758"></a>
### `dbo.PBSProcesses` · P3
0 satır · 0 KiB · 13 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 482100758 · son DDL 2026-04-15

İndeksler — `PK_PBSProcesses` (Id) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o158623608"></a>
### `dbo.PbsSarkDonusler` · İzle
1178 satır · 728 KiB · 17 sütun · PK Id · 2 indeks · 0 FK · 0 CHECK · ID 158623608 · son DDL 2026-10-30

İndeksler — `PK__PbsSarkD__3214EC070B5CAFEA` (Id) UQ O/Y 1/0 / `IX_PbsSarkDonusler_Sicil_AtamaYili` (Sicil, AtamaYili) O/Y 1/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o21575115"></a>
### `dbo.Personel` · P3
5311 satır · 13232 KiB · 87 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 21575115 · son DDL 2026-12-07

İndeksler — `PK_Personel` (Id) UQ O/Y 11/0

- **P3 FK-IX** — `FK_Personel_Branches_BranchId` `BranchId` → `dbo.Branches` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1442104178"></a>
### `dbo.PersonelCVs` · P3
2729 satır · 24336 KiB · 80 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 1442104178 · son DDL 2026-08-28

İndeksler — `PK_PersonelCVs` (Id) UQ O/Y 1/0

- **P3 FK-IX** — `FK_PersonelCVs_Personel` `PersonelId` → `dbo.Personel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1154103152"></a>
### `dbo.PersonelGorusGunus` · P3
13 satır · 16 KiB · 9 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 1154103152 · son DDL 2026-08-10

İndeksler — `PK__Personel__3214EC0746B27FE2` (Id) UQ O/Y ?/?

- **P3 FK-IX** — `FK__PersonelG__Perso__498EEC8D` `PersonelId` → `dbo.Personel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o162099618"></a>
### `dbo.PersonelOzlukTarama` · P3
9345 satır · 1720 KiB · 8 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 162099618 · son DDL 2026-03-30

İndeksler — `PK_PersonelOzlukTarama` (Id) UQ O/Y 1/0

- **P3 FK-IX** — `FK_PersonelOzlukTarama_Personel_PersonelId` `PersonelId` → `dbo.Personel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o117575457"></a>
### `dbo.PersonelTemplates` · İzle
14 satır · 40 KiB · 12 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 117575457 · son DDL 2026-03-24

İndeksler — `PK_PersonelTemplates` (Id) UQ O/Y 6/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o805577908"></a>
### `dbo.Reminders` · İzle
1 satır · 16 KiB · 6 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 805577908 · son DDL 2026-03-24

İndeksler — `PK_Reminders` (Id) UQ O/Y 9/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o274100017"></a>
### `dbo.RutbeTerfis` · P3
9 satır · 16 KiB · 11 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 274100017 · son DDL 2026-07-08

İndeksler — `PK_RutbeTerfis` (Id) UQ O/Y ?/?

- **P3 FK-IX** — `FK_RutbeTerfis_Personel` `PersonelId` → `dbo.Personel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o722101613"></a>
### `dbo.SaglikDosyasis` · P3
1 satır · 32 KiB · 29 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 722101613 · son DDL 2026-05-04

İndeksler — `PK_SaglikDosyasis` (Id) UQ O/Y ?/?

- **P3 FK-IX** — `FK_SaglikDosyasis_Personel` `PersonelId` → `dbo.Personel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.
- **P3 LOB** — `Durum`, `FiiliBirimSube`, `GoreveBaslamaTarihi`, `GorevBitisTarihi`, `RaporTarihi`, `TakipSuresi`, `DurumBildirirKarari`, `YapilanIslem`, `EBYSNo`, `EBYSIslemTarihi`, `SaglikKomisyonKarari`, `DetayAciklama`, `DosyaTakipAciklama`, `SonIslemTarihi` için MAX türlerine geçişi sürücü ve uzunluk testiyle değerlendir.

<a id="o1221579390"></a>
### `dbo.SaglikInfo` · İzle
24008 satır · 8760 KiB · 20 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1221579390 · son DDL 2026-03-24

İndeksler — `PK_SaglikInfo` (Id) UQ O/Y 1/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o238623893"></a>
### `dbo.SarkOzetInfo` · P3
168 satır · 48 KiB · 10 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 238623893 · son DDL 2026-11-30

İndeksler — `PK_SarkOzetInfo` (Id) UQ O/Y ?/?

- **P3 FK-IX** — `FK_SarkOzetInfo_Personel` `PersonelId` → `dbo.Personel` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1109578991"></a>
### `dbo.SarkSures` · İzle
2314 satır · 304 KiB · 8 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1109578991 · son DDL 2026-03-24

İndeksler — `PK_SarkSures` (Id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o2099048"></a>
### `dbo.SecurityGuardLeaveTraces` · P3
60 satır · 32 KiB · 10 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 2099048 · son DDL 2026-12-14

İndeksler — `PK_SecurityGuardLeaveTraces` (Id) UQ O/Y ?/?

- **P3 FK-IX** — `FK_SecurityGuardLeaveTraces_SecurityGuards_SecurityGuardId` `SecurityGuardId` → `dbo.SecurityGuards` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o581577110"></a>
### `dbo.SecurityGuards` · İzle
134 satır · 64 KiB · 11 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 581577110 · son DDL 2026-04-22

İndeksler — `PK_SecurityGuards` (Id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o165575628"></a>
### `dbo.SecurityGuardTemplates` · İzle
6 satır · 16 KiB · 12 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 165575628 · son DDL 2026-03-24

İndeksler — `PK_SecurityGuardTemplates` (Id) UQ O/Y 6/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o629577281"></a>
### `dbo.SecurityGuardTraces` · P3
277 satır · 88 KiB · 8 sütun · PK Id · 1 indeks · 1 FK · 0 CHECK · ID 629577281 · son DDL 2026-12-14

İndeksler — `PK_SecurityGuardTraces` (Id) UQ O/Y ?/?

- **P3 FK-IX** — `FK_SecurityGuardTraces_SecurityGuards_SecurityGuardId` `SecurityGuardId` → `dbo.SecurityGuards` için önde eşleşen indeks yok. Birleştirme planında maliyeti ölç.

<a id="o1397580017"></a>
### `dbo.SignatureSettings` · İzle
4 satır · 16 KiB · 8 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1397580017 · son DDL 2026-03-25

İndeksler — `PK_SignatureSettings` (Id) UQ O/Y ?/?

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o82099333"></a>
### `dbo.TutukluList` · P3
0 satır · 0 KiB · 15 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 82099333 · son DDL 2026-07-09

İndeksler — `PK__TutukluL__3214EC0706CD04F7` (Id) UQ O/Y 1/0

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o469576711"></a>
### `dbo.UserGroups` · İzle
3 satır · 16 KiB · 3 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 469576711 · son DDL 2026-03-24

İndeksler — `PK_UserGroups` (Id) UQ O/Y 3/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o373576369"></a>
### `dbo.Users` · İzle
14 satır · 32 KiB · 8 sütun · PK Id · 2 indeks · 0 FK · 0 CHECK · ID 373576369 · son DDL 2026-03-24

İndeksler — `PK_Users` (Id) UQ O/Y 6/3 / `UQ__Users__536C85E41920BF5C` (Username) UQ O/Y 9/0

- Taranan kurallarda ek bulgu yok. Boyut ve erişim eğilimini izle.

<a id="o418100530"></a>
### `dbo.VekaletLists` · P3
0 satır · 0 KiB · 8 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 418100530 · son DDL 2026-12-14

İndeksler — `PK_VekaletLists` (Id) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o1941581955"></a>
### `dbo.WorkItems` · P3
0 satır · 0 KiB · 16 sütun · PK Id · 1 indeks · 0 FK · 0 CHECK · ID 1941581955 · son DDL 2026-03-24

İndeksler — `PK_WorkItems` (Id) UQ O/Y ?/?

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

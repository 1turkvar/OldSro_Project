# SRO_CERTIFICATION · Prosedür incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o1317579732"></a>
### `dbo._GetContentList` · P3
58 satır · DML işareti yok · 0 bağımlılık kaydı · ID 1317579732 · son DDL 2026-12-11

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GetDivisionList`, `dbo._GetFarmContentList`, `dbo._GetFarmList`, `dbo._GetModuleList`, `dbo._GetServerBodyList`, `dbo._GetServerCordList`, `dbo._GetServerMachineList`, `dbo._GetShardList` için şema, çağıran ve yetkileri kıyasla.

<a id="o1333579789"></a>
### `dbo._GetDivisionList` · P3
58 satır · DML işareti yok · 0 bağımlılık kaydı · ID 1333579789 · son DDL 2026-12-11

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GetContentList`, `dbo._GetFarmContentList`, `dbo._GetFarmList`, `dbo._GetModuleList`, `dbo._GetServerBodyList`, `dbo._GetServerCordList`, `dbo._GetServerMachineList`, `dbo._GetShardList` için şema, çağıran ve yetkileri kıyasla.

<a id="o1349579846"></a>
### `dbo._GetFarmContentList` · P3
58 satır · DML işareti yok · 0 bağımlılık kaydı · ID 1349579846 · son DDL 2026-12-11

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GetContentList`, `dbo._GetDivisionList`, `dbo._GetFarmList`, `dbo._GetModuleList`, `dbo._GetServerBodyList`, `dbo._GetServerCordList`, `dbo._GetServerMachineList`, `dbo._GetShardList` için şema, çağıran ve yetkileri kıyasla.

<a id="o1365579903"></a>
### `dbo._GetFarmList` · P3
58 satır · DML işareti yok · 0 bağımlılık kaydı · ID 1365579903 · son DDL 2026-12-11

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GetContentList`, `dbo._GetDivisionList`, `dbo._GetFarmContentList`, `dbo._GetModuleList`, `dbo._GetServerBodyList`, `dbo._GetServerCordList`, `dbo._GetServerMachineList`, `dbo._GetShardList` için şema, çağıran ve yetkileri kıyasla.

<a id="o1381579960"></a>
### `dbo._GetModuleList` · P3
58 satır · DML işareti yok · 0 bağımlılık kaydı · ID 1381579960 · son DDL 2026-12-11

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GetContentList`, `dbo._GetDivisionList`, `dbo._GetFarmContentList`, `dbo._GetFarmList`, `dbo._GetServerBodyList`, `dbo._GetServerCordList`, `dbo._GetServerMachineList`, `dbo._GetShardList` için şema, çağıran ve yetkileri kıyasla.

<a id="o1397580017"></a>
### `dbo._GetServerBodyList` · P3
58 satır · DML işareti yok · 0 bağımlılık kaydı · ID 1397580017 · son DDL 2026-12-11

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GetContentList`, `dbo._GetDivisionList`, `dbo._GetFarmContentList`, `dbo._GetFarmList`, `dbo._GetModuleList`, `dbo._GetServerCordList`, `dbo._GetServerMachineList`, `dbo._GetShardList` için şema, çağıran ve yetkileri kıyasla.

<a id="o1413580074"></a>
### `dbo._GetServerCordList` · P3
58 satır · DML işareti yok · 0 bağımlılık kaydı · ID 1413580074 · son DDL 2026-12-11

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GetContentList`, `dbo._GetDivisionList`, `dbo._GetFarmContentList`, `dbo._GetFarmList`, `dbo._GetModuleList`, `dbo._GetServerBodyList`, `dbo._GetServerMachineList`, `dbo._GetShardList` için şema, çağıran ve yetkileri kıyasla.

<a id="o1429580131"></a>
### `dbo._GetServerMachineList` · P3
58 satır · DML işareti yok · 0 bağımlılık kaydı · ID 1429580131 · son DDL 2026-12-11

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GetContentList`, `dbo._GetDivisionList`, `dbo._GetFarmContentList`, `dbo._GetFarmList`, `dbo._GetModuleList`, `dbo._GetServerBodyList`, `dbo._GetServerCordList`, `dbo._GetShardList` için şema, çağıran ve yetkileri kıyasla.

<a id="o1445580188"></a>
### `dbo._GetShardList` · P3
58 satır · DML işareti yok · 0 bağımlılık kaydı · ID 1445580188 · son DDL 2026-12-11

- **P3 KOPYA** — Ad ve yorumlar hariç eşleşiyor. `dbo._GetContentList`, `dbo._GetDivisionList`, `dbo._GetFarmContentList`, `dbo._GetFarmList`, `dbo._GetModuleList`, `dbo._GetServerBodyList`, `dbo._GetServerCordList`, `dbo._GetServerMachineList` için şema, çağıran ve yetkileri kıyasla.

<a id="o1461580245"></a>
### `dbo._UpdateAgentCount` · İzle
328 satır · UPDATE×32 · 2 bağımlılık kaydı · ID 1461580245 · son DDL 2026-12-11

Başvurular — `ServerBody`, `ServerCord`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1477580302"></a>
### `dbo._UpdateShardMaxUser` · İzle
76 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1477580302 · son DDL 2026-12-11

Başvurular — `Shard`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1493580359"></a>
### `dbo._UpdateShardName` · İzle
76 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1493580359 · son DDL 2026-12-11

Başvurular — `Shard`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

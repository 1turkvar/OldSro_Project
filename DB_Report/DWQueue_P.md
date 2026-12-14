# DWQueue · Prosedür incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o949578421"></a>
### `dbo.MessageQueueActivate` · İzle
14 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 949578421 · son DDL 2026-12-05

Başvurular — `MessageQueue`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o965578478"></a>
### `dbo.MessageQueueDeleteMessage` · İzle
10 satır · DELETE×1 · 1 bağımlılık kaydı · ID 965578478 · son DDL 2026-12-05

Başvurular — `MessageQueue`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o981578535"></a>
### `dbo.MessageQueueDequeueAccept` · İzle
13 satır · DELETE×1 · 1 bağımlılık kaydı · ID 981578535 · son DDL 2026-12-05

Başvurular — `MessageQueue`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o997578592"></a>
### `dbo.MessageQueueEnqueue` · İzle
40 satır · INSERT×1 · 1 bağımlılık kaydı · ID 997578592 · son DDL 2026-12-05

Başvurular — `MessageQueue`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1013578649"></a>
### `dbo.MessageQueuePeek` · P3
25 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1013578649 · son DDL 2026-12-05

Başvurular — `MessageQueue`

- **P3 OKUMA** — L15 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1029578706"></a>
### `dbo.MessageQueueReceive` · İzle
30 satır · SELECT×2 · 2 bağımlılık kaydı · ID 1029578706 · son DDL 2026-12-05

Başvurular — `MessageQueue`, `TransactionState`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1093578934"></a>
### `dbo.MessageQueueUpdate` · İzle
24 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1093578934 · son DDL 2026-12-05

Başvurular — `MessageQueue`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1109578991"></a>
### `dbo.TransactionStateCreate` · İzle
15 satır · INSERT×1 · 1 bağımlılık kaydı · ID 1109578991 · son DDL 2026-12-05

Başvurular — `TransactionState`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1045578763"></a>
### `dbo.TransactionStateDelete` · İzle
10 satır · DELETE×1 · 1 bağımlılık kaydı · ID 1045578763 · son DDL 2026-12-05

Başvurular — `TransactionState`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1061578820"></a>
### `dbo.TransactionStateGetCommittedOperationState` · İzle
10 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1061578820 · son DDL 2026-12-05

Başvurular — `TransactionState`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1077578877"></a>
### `dbo.TransactionStateGetCurrentOperationState` · P3
10 satır · SELECT×1 · 1 bağımlılık kaydı · ID 1077578877 · son DDL 2026-12-05

Başvurular — `TransactionState`

- **P3 OKUMA** — L6 · Kirli okuma adayı. Karar veren sorguda eşzamanlı geri alma testi yap.

<a id="o1125579048"></a>
### `dbo.TransactionStateUpdate` · İzle
16 satır · UPDATE×1 · 1 bağımlılık kaydı · ID 1125579048 · son DDL 2026-12-05

Başvurular — `TransactionState`

- Taranan kurallarda ek bulgu yok. Çağıranla normal ve geçersiz girdi dönüşlerini test et.

<a id="o1141579105"></a>
### `dbo.UpgradeDWQueue` · P3
149 satır · SELECT×3 UPDATE×1 DELETE×4 EXEC×1 · 3 bağımlılık kaydı · ID 1141579105 · son DDL 2026-12-05

Başvurular — `DWQueue.dbo.MessageQueue`, `DWQueue.dbo.TransactionState`, `dbo.TransactionState`

- **P3 DİNAMİK** — L118 · Üretilen sorgunun değer bağlamasını ve ad listesini denetle. Statik bağımlılık eksik kalabilir.

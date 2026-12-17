# DWQueue · Tablo incelemesi
[Ana rapor](README.md) · Öncelik ve tarama sınırları ana raporda. Satırlar SQL tanımına göredir.

<a id="o917578307"></a>
### `dbo.MessageQueue` · P3
0 satır · 0 KiB · 14 sütun · PK MessageId,QueueName · 5 indeks · 0 FK · 0 CHECK · ID 917578307 · son DDL 2026-12-05

İndeksler — `PK_MessageQueue` (MessageId, QueueName) UQ O/Y 14061/0 / `IX_MessageQueue_LookupField1` (LookupField1) O/Y ?/? / `IX_MessageQueue_LookupField2` (LookupField2) O/Y ?/? / `IX_MessageQueue_LookupField3` (LookupField3) O/Y ?/? / `IX_ActiveMessages` (QueueName, IsActive, Priority, DateActive, Sequence, MessageId) UQ O/Y 14061/0

Yerel statik çağıran / başvuran (8) — `dbo.MessageQueueActivate`, `dbo.MessageQueueDeleteMessage`, `dbo.MessageQueueDequeueAccept`, `dbo.MessageQueueEnqueue`, `dbo.MessageQueuePeek`, `dbo.MessageQueueReceive`, `dbo.MessageQueueUpdate`, `dbo.UpgradeDWQueue`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.

<a id="o901578250"></a>
### `dbo.TransactionState` · P3
0 satır · 0 KiB · 4 sütun · PK — · 1 indeks · 0 FK · 0 CHECK · ID 901578250 · son DDL 2026-12-05

İndeksler — `PK_TransactionState` (OperationId) UQ O/Y 28120/0

Yerel statik çağıran / başvuran (7) — `dbo.MessageQueueReceive`, `dbo.TransactionStateCreate`, `dbo.TransactionStateDelete`, `dbo.TransactionStateGetCommittedOperationState`, `dbo.TransactionStateGetCurrentOperationState`, `dbo.TransactionStateUpdate`, `dbo.UpgradeDWQueue`

- **P3 BOŞ** — Satır yok. Kurulum, dönemsel kullanım ve uygulama çağrılarını kontrol et.
- **P3 PK-YOK** — Tekil alternatif var. Anahtar sözleşmesini belgeleyin.

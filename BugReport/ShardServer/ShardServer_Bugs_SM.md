# ShardServer Hataları (`SM-*` ve `DB-*`)

Toplam `43` `SR_ShardManager` / veritabanı hata dokümanı listelenmiştir.

## `VSRO-Code-Fixes.md` — `SR_ShardManager` Notları

- **`RegisterRefTables()` başlangıç çökmesi (`0xC0000005`):** `CTableKeeper::RegisterTable()` için `T::s_TableInfo` kullanımı (`acf3ed03`); mevcut fork imzası not edildi.
- **`CMainProcess::InitGameWorld()` billing manager:** `CgiCallForMuiltiFarmMgr.cpp` üzerinden ayrı manager oluşturma yolu kullanılıyor.

## Dokümante `SM-*` / `DB-*` Kayıtları

| ID | Alan | Önem | Özet | `OldSro_Project` Konumu |
|---|---|---|---|---|
| `DB-005` | Database | `wrong` | Delete by key executes only the WHERE clause | `JMX_Library\BSLib\DB\Database.cpp:1973` |
| `SM-002` | SR_ShardManager DB records | `minor` | A blank CHAR column is stored as one blank instead of an empty string | `JMX_Library\BSLib\DB\Database.cpp:671` |
| `SM-003` | SR_ShardManager DB records | `minor` | COS owner changes are never marked for the database update | `SilkroadOnline\Server\ServerCommon\InstanceRecords.cpp:291`, `SilkroadOnline\Server\ServerCommon\InstanceRecords.cpp:316` (+1) |
| `SM-004` | SR_ShardManager DB records | `minor` | Resetting a server event reward does not mark RewardID for the update | `SilkroadOnline\Server\ServerCommon\InstanceRecords.cpp:2596`, `SilkroadOnline\Server\ServerCommon\InstanceRecords.cpp:2611` |
| `SM-009` | SR_ShardManager reference data | `minor` | Siege rows out of service are loaded | `SilkroadOnline\Server\ServerCommon\ReferenceData.cpp:598`, `SilkroadOnline\Server\ServerCommon\ReferenceData.cpp:614` (+1) |
| `SM-011` | SR_ShardManager reference data | `major` | A _RefRentItem row out of service stops the build | `SilkroadOnline\Server\ServerCommon\ReferenceData.cpp:877` |
| `SM-020` | SR_ShardManager reference data | `minor` | The silk price check of the package items never fails | `SilkroadOnline\Server\ServerCommon\RefDataShop.cpp:239` |
| `SM-030` | SR_ShardManager reference data | `minor` | A rejected _RefDropItemGroup row is kept in group 0 | `SilkroadOnline\Server\ServerCommon\RefDataDrop.cpp:408` |
| `SM-031` | SR_ShardManager reference data | `major` | A _RefMonster_AssignedItemRndDrop row out of service fails the reference build | `SilkroadOnline\Server\ServerCommon\RefDataDrop.cpp:607` |
| `SM-033` | SR_ShardManager reference data | `wrong` | A customizing drop of group 16 is written over the monster's Except columns | `SilkroadOnline\Server\ServerCommon\RefDataDrop.cpp:659` |
| `SM-083` | SR_ShardManager shard DB | `minor` | The mixed-case table names of the SQL keyword check never match | `SilkroadOnline\Server\ServerCommon\ShardDB.cpp:31` |
| `SM-101` | SR_ShardManager climate | `minor` | Rain and snow amounts wrap instead of being held at 255 | `SilkroadOnline\Server\SR_ShardManager\Climate.cpp:144` |
| `SM-102` | SR_ShardManager game worlds | `minor` | A reused game world layer keeps the old create parameter list | `SilkroadOnline\Server\ServerCommon\GameWorldCommon.cpp:31`, `SilkroadOnline\Server\ServerCommon\GameWorldCommon.h:26` |
| `SM-111` | SR_ShardManager association reputation | `minor` | Unknown temple codes count as Anubis | `SilkroadOnline\Server\SR_ShardManager\AssociationReputation.cpp:101` |
| `SM-112` | SR_ShardManager association reputation | `minor` | A Haroeris draw has no winner | `SilkroadOnline\Server\SR_ShardManager\AssociationReputation.cpp:244` |
| `SM-114` | SR_ShardManager guild siege authority | `minor` | The missing member check of the siege authority never fires | `SilkroadOnline\Server\SR_ShardManager\GuildSiegeAuthority.cpp:73` |
| `SM-132` | SR_ShardManager schedules | `minor` | DeleteInstance destroys the running job copy as IScheduleJob | `SilkroadOnline\Server\SR_ShardManager\ShardScheduleJob.h:71` |
| `SM-137` | SR_ShardManager server events | `minor` | The delayed job heap is ordered by the delay, not by the due time | `SilkroadOnline\Server\SR_ShardManager\ServerEventMgr.h:37` |
| `SM-139` | SR_ShardManager server events | `major` | A recycled CServerEvent cannot be attached again | `SilkroadOnline\Server\SR_ShardManager\ServerEvent.cpp:69` |
| `SM-145` | SR_ShardManager schedules | `minor` | The running copy of a schedule job is never freed | `SilkroadOnline\Server\SR_GameServer\GameSJ_TempleOfSelkisAndNeithGate.cpp:853`, `SilkroadOnline\Server\SR_ShardManager\ShardSchedule.cpp:371` (+1) |
| `SM-161` | SR_ShardManager flag world | `minor` | Flag world level request keeps the JID of a participant who went offline | `SilkroadOnline\Server\SR_ShardManager\FlagWorld.cpp:441` |
| `SM-163` | SR_ShardManager battle arena | `minor` | Party arena layer opened before the party members are looked up | `SilkroadOnline\Server\SR_ShardManager\BattleArena.cpp:1581` |
| `SM-164` | SR_ShardManager battle arena | `minor` | Random arena team keeps the level of the removed member | `SilkroadOnline\Server\SR_ShardManager\BattleArena.cpp:1474` |
| `SM-165` | SR_ShardManager battle arena | `minor` | Party and guild level lists are not cleared before the team building | `SilkroadOnline\Server\SR_ShardManager\BattleArena.cpp:1529` |
| `SM-200` | SR_ShardManager guilds | `minor` | A guild level-up whose master is offline is answered as a failure | `SilkroadOnline\Server\SR_ShardManager\Guild.cpp:1050` |
| `SM-202` | SR_ShardManager guilds | `minor` | The GP history clean-up result of a guild load is never checked | `SilkroadOnline\Server\SR_GameServer\Guild.cpp:4149`, `SilkroadOnline\Server\SR_ShardManager\GuildCommonShard.cpp:100` |
| `SM-203` | SR_ShardManager guilds | `major` | A guild war start that fails is answered as success or not at all | `SilkroadOnline\Server\SR_ShardManager\Guild.cpp:2280` |
| `SM-241` | SR_ShardManager party matching | `minor` | The master's party matching notice names the requester | `SilkroadOnline\Server\SR_ShardManager\PartyManager.cpp:814` |
| `SM-242` | SR_ShardManager party matching | `minor` | A failed accepted party matching join keeps the entry locked | `SilkroadOnline\Server\SR_ShardManager\PartyManager.cpp:760` |
| `SM-271` | SR_ShardManager party matching | `minor` | A party matching entry that fails to write leaves bytes in the list page | `SilkroadOnline\Server\SR_ShardManager\PartyManager.cpp:1223` |
| `SM-273` | SR_ShardManager training camps | `minor` | A failed accepted mentor application keeps the recruit entry locked | `SilkroadOnline\Server\SR_ShardManager\TrainingCamp.cpp:733` |
| `SM-275` | SR_ShardManager training camps | `minor` | Training camp honor points are cut to one byte | `SilkroadOnline\Server\SR_ShardManager\TrainingCamp.cpp:298` |
| `SM-276` | SR_ShardManager training camps | `minor` | A failed camp disband removes the members from the character map | `SilkroadOnline\Server\SR_ShardManager\TrainingCamp.cpp:584` |
| `SM-277` | SR_ShardManager votes | `major` | A reused vote keeps the tally of the previous vote | `SilkroadOnline\Server\SR_ShardManager\Vote.cpp:83` |
| `SM-302` | SR_ShardManager shard maintainer | `minor` | A failed revive statement is reported as a restored character | `SilkroadOnline\Server\SR_ShardManager\ShardMaintainer.cpp:362` |
| `SM-305` | SR_ShardManager one-by-one processor | `minor` | Silk history queries leak their message in the group 3 divisions | `SilkroadOnline\Server\SR_ShardManager\OneByOneProcessor.cpp:197` |
| `SM-316` | SR_ShardManager admin queries | `minor` | The siege data answer counts requests it does not write | `SilkroadOnline\Server\SR_ShardManager\AQSiegeJobs.cpp:157` |
| `SM-341` | SR_ShardManager admin queries | `major` | Item edits put unchecked names from the item row into the statement | `SilkroadOnline\Server\SR_ShardManager\CharDataEditor.cpp:737` |
| `SM-350` | SR_ShardManager admin queries | `minor` | Some magic options replace the item description built so far | `SilkroadOnline\Server\SR_ShardManager\AQCharDataQueries.cpp:717` |
| `SM-403` | SR_ShardManager main process | `minor` | A failed character create is acknowledged twice | `SilkroadOnline\Server\SR_ShardManager\MainProcessUser.cpp:545` |
| `SM-434` | SR_ShardManager main process | `minor` | The temple request gets no answer when a temple has no schedule | `SilkroadOnline\Server\SR_ShardManager\MainProcessEvent.cpp:384` |
| `SM-435` | SR_ShardManager main process | `minor` | The character rename answers the JID as error code | `SilkroadOnline\Server\SR_ShardManager\MainProcessEvent.cpp:101` |
| `SM-436` | SR_ShardManager main process | `minor` | An unknown rename type leaks the answer | `SilkroadOnline\Server\SR_ShardManager\MainProcessEvent.cpp:262` |

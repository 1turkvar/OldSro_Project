# Kritik Hatalar (`crash`, `major`, `hang`)

`docs/original-bugs/` altında `crash`, `major` veya `hang` olarak sınıflandırılmış tüm dokümante hatalar ve `OldSro_Project` kaynak kodundaki konumları:

| ID | Modül / Alan | Önem | Özet | `OldSro_Project` Konumu |
|---|---|---|---|---|
| `BSNET-002` | CMsg | **crash** | Reading past the end of a received packet crashes the process on purpose | `JMX_Library\BSNet\Msg.h:119` |
| `CL-002` | sro_client LogViewer | **crash** | Closing a log window reads the viewer after its own WM_DESTROY handler deleted it | `JMX_Library\gfx\gfxmainframe\LogViewer.cpp:83` |
| `CL-003` | sro_client LogViewer | **crash** | CloseAll advances the map iterator of the entry the close just erased | `JMX_Library\gfx\gfxmainframe\LogViewerMgr.cpp:143` |
| `CL-0982` | sro_client CGWnd | **hang / uninit-read** | DispatchEnabledPhases recurses forever on a bare CGWnd and returns uninitialized on the disabled path | `SilkroadOnline\Client\client\Windows\CGWnd.cpp:96` |
| `GS-1171` | SR_GameServer quest manager | **crash** | sub_580240 erases inside a ++ loop; erasing the last value steps past the end and throws out_of_range | `SilkroadOnline\Server\SR_GameServer\GameServer_2.cpp:159` |
| `GS-1950` | SR_GameServer navigation | **crash** | The region manager's object value setter has its found / not found test inverted and writes through the end iterator | `JMX_Library\NavMesh_new\RegionManagerBody.cpp:312`, `JMX_Library\NavMesh_new\RegionManagerBody.h:318` |
| `GS-2071` | SR_GameServer triggers | **crash** | Events of a trigger that failed to load stay in the layer's event map | `SilkroadOnline\Server\SR_GameServer\GameTriggerAction.cpp:538` |
| `GS-3410` | SR_GameServer schedule | **crash** | the 0x34FE handler reads a NULL packet raw through CMassiveMsg::Read (unreachable) | `SilkroadOnline\Server\SR_GameServer\GameSJ_TempleOfSelkisAndNeithGate.cpp:892` |
| `GS-3652` | SR_GameServer navmesh | **crash** | The terrain loader dereferences a missing object instance | `JMX_Library\NavMesh_new\RTNavMeshTerrain.cpp:448` |
| `GS-3670` | SR_GameServer quest script | **crash** | unknown quest IDs make the quest script functions use an argument as the quest pointer | `SilkroadOnline\Server\SR_GameServer\Quest\NormalEvent.cpp:898`, `SilkroadOnline\Server\SR_GameServer\Quest\QuestBase.cpp:120`, `SilkroadOnline\Server\SR_GameServer\Quest\QuestBase.cpp:1304` |
| `GS-3831` | SR_GameServer quest | **crash** | CQNO_CA_THIEF_2's full-inventory path writes page 150 into the mission handler vector (corrupts a handler pointer) | `SilkroadOnline\Server\SR_GameServer\Quest\QNO_CA_THIEF_2.cpp:222` |
| `SM-011` | SR_ShardManager reference data | **major** | A _RefRentItem row out of service stops the build | `SilkroadOnline\Server\ServerCommon\ReferenceData.cpp:877` |
| `SM-031` | SR_ShardManager reference data | **major** | A _RefMonster_AssignedItemRndDrop row out of service fails the reference build | `SilkroadOnline\Server\ServerCommon\RefDataDrop.cpp:607` |
| `SM-139` | SR_ShardManager server events | **major** | A recycled CServerEvent cannot be attached again | `SilkroadOnline\Server\SR_ShardManager\ServerEvent.cpp:69` |
| `SM-203` | SR_ShardManager guilds | **major** | A guild war start that fails is answered as success or not at all | `SilkroadOnline\Server\SR_ShardManager\Guild.cpp:2280` |
| `SM-277` | SR_ShardManager votes | **major** | A reused vote keeps the tally of the previous vote | `SilkroadOnline\Server\SR_ShardManager\Vote.cpp:83` |
| `SM-341` | SR_ShardManager admin queries | **major** | Item edits put unchecked names from the item row into the statement | `SilkroadOnline\Server\SR_ShardManager\CharDataEditor.cpp:737` |
| `SMCSC-002` | SMC ServerControl | **medium** | the suspected user request reuses a released message | `JMX_CommonServers\Tools\ServiceManager\Plugins\ServerControl\ArchitectureView.cpp:1965`, `JMX_CommonServers\Tools\ServiceManager\Plugins\ServerControl\ArchitectureView.cpp:1982`, `JMX_CommonServers\Tools\ServiceManager\Plugins\ServerControl\ArchitectureView.cpp:1987` |
| `SOCK-005` | Sockets | **crash** | A datagram without a message task is released twice (unreachable today) | `JMX_Library\BSNet\SockDatagram.cpp:345` |
| `THREAD-005` | Threads | **crash** | Task destructor clears its thread manager first, so worker threads are never stopped | `JMX_Library\BSLib\thread\Task.cpp:17` |

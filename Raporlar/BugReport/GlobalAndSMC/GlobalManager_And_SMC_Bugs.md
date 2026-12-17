# GlobalManager, FarmManager, MachineManager, DownloadServer ve SMC Hataları

Toplam `27` yönetim/altyapı modülü hata dokümanı listelenmiştir.

| ID | Alan | Önem | Özet | `OldSro_Project` Konumu |
|---|---|---|---|---|
| `DL-002` | DownloadServer | `wrong` | `USER_LIMIT` counts every engine session, server connections included | `JMX_CommonServers\DownloadServer\DownloadServerMainProcess.cpp:49` |
| `FM-001` | FarmManager (2007 framework) | `wrong` | A refused second cord session is still treated as established; patch data dropped and handshake replies sent to the closed session | `JMX_ServerFramework\ServerFramework\ServerBody.cpp:370` |
| `FM-002` | FarmManager (2007 framework) | `wrong` | Without a cord, the 0x6005 query lists every body the server cannot reach | `JMX_ServerFramework\ServerFramework\ServerProcessMain.cpp:192` |
| `GM-005` | GlobalManager | `-` | GM-005: the patch record progress is one message behind | `JMX_CommonServers\GlobalManager\ServiceManagerJobs.cpp:747` |
| `GM-006` | GlobalManager | `-` | GM-006: the punishment query sends one account text twice | `JMX_CommonServers\GlobalManager\ServiceManagerJobs.cpp:1155` |
| `GM-008` | GlobalManager | `-` | GM-008: the answer to 0x7410 has the opcode of 0x7409 | `JMX_CommonServers\GlobalManager\ServiceManagerJobs.cpp:396` |
| `GM-017` | GlobalManager | `-` | GM-017: a billing heartbeat timeout neither closes the session nor reconnects | `JMX_CommonServers\GlobalManager\Billing\StandardBillingMgr.cpp:184` |
| `GM-020` | GlobalManager | `-` | GM-020: the ipv4 and ipv6 summary lines of a RIR file do not fit the record | `JMX_CommonServers\GlobalManager\IPCountryTable.cpp:276` |
| `GM-021` | GlobalManager | `-` | GM-021: RIR summary lines are stored as address blocks | `JMX_CommonServers\GlobalManager\IPCountryTable.cpp:297` |
| `GM-022` | GlobalManager | `-` | GM-022: the IP statistics count every row for an empty country code | `JMX_CommonServers\GlobalManager\GlobalManagerSlave.cpp:315` |
| `GM-023` | GlobalManager | `-` | GM-023: a failed IP statistics query is never answered | `JMX_CommonServers\GlobalManager\GlobalManagerSlave.cpp:364` |
| `GM-028` | GlobalManager | `-` | GM-028: closing the CAS chats of a user session closes the wrong chats | `JMX_CommonServers\GlobalManager\CASChat.cpp:253` |
| `GM-029` | GlobalManager | `-` | GM-029: the CAS chat notices to the user are never released | `JMX_CommonServers\GlobalManager\CASChat.cpp:69` |
| `MM-003` | MachineManager | `wrong` | WM_CLOSE to a windowless module goes to MachineManager's own queue; the module is always killed after the timeout | `JMX_CommonServers\MachineManager\MachineManagerMainProcess.cpp:32` |
| `SMCCAS-008` | SMC CAS | `wrong` | CAS opens a direct GM call on the shard selected when the answer arrives | `JMX_CommonServers\Tools\ServiceManager\Plugins\CAS\DirectGMCallWindow.cpp:95` |
| `SMCMP-001` | SMC ModulePatch | `-` | La ventana devuelve `false` tras crearse | `JMX_CommonServers\Tools\ServiceManager\Plugins\ModulePatch\ModulePatchWindow.cpp:204` |
| `SMCSC-002` | SMC ServerControl | `medium` | the suspected user request reuses a released message | `JMX_CommonServers\Tools\ServiceManager\Plugins\ServerControl\ArchitectureView.cpp:1965`, `JMX_CommonServers\Tools\ServiceManager\Plugins\ServerControl\ArchitectureView.cpp:1982` (+1) |
| `SMCSEC-004` | SMC Security | `wrong` | Security's password change clears the account's name and organization | `JMX_CommonServers\Tools\ServiceManager\Plugins\Security\UserPropertyDlg.cpp:102` |
| `SMCUD-004` | SMC SR_UserData | `-` | Lectura de una sola palabra de 64 bits en inventarios | *(kod işareti yok)* |
| `SMCUE-002` | SMC SR_UserEdit | `-` | Los campos PK truncan el número al ancho de destino | `JMX_CommonServers\Tools\ServiceManager\Plugins\SR_UserEdit\DialogControls.h:41` |
| `SMCUE-014` | SMC SR_UserEdit | `-` | La experiencia de nivel se lee con 32 bits | `JMX_CommonServers\Tools\ServiceManager\Plugins\SR_UserEdit\RefRecords.cpp:650` |
| `SMCUE-043` | SMC SR_UserEdit | `-` | Sin punto elegido, el cambio de posición usa el primero de la lista | `JMX_CommonServers\Tools\ServiceManager\Plugins\SR_UserEdit\CharPositionWindow.cpp:249`, `JMX_CommonServers\Tools\ServiceManager\Plugins\SR_UserEdit\CharPositionWindow.cpp:280` |
| `SMCUE-053` | SMC SR_UserEdit | `-` | El diálogo de HonorPoint acepta valores inválidos | `JMX_CommonServers\Tools\ServiceManager\Plugins\SR_UserEdit\TrainingCampMemberHonorPointEditDlg.cpp:41` |
| `SMCUE-064` | SMC SR_UserEdit | `-` | Validación de Char Stat. | `JMX_CommonServers\Tools\ServiceManager\Plugins\SR_UserEdit\CharAttrWindow.cpp:257`, `JMX_CommonServers\Tools\ServiceManager\Plugins\SR_UserEdit\CharAttrWindow.cpp:302` |
| `SMCUL-002` | SMC SR_UserLog | `-` | Crear el plugin informa éxito aunque falle la ventana | `JMX_CommonServers\Tools\ServiceManager\Plugins\SR_UserLog\SR_UserLog.cpp:33` |
| `SMCUP-006` | SMC SR_UserPunishment | `minor (leak, dead code)` | SR_UserPunishment leaks a punishment template on an unreadable CSV line | `JMX_CommonServers\Tools\ServiceManager\Plugins\SR_UserPunishment\PunishmentTemplateList.cpp:139` |
| `SMCUP-009` | SMC SR_UserPunishment | `wrong` | SR_UserPunishment puts the begin time of a punishment into the end time picker | `JMX_CommonServers\Tools\ServiceManager\Plugins\SR_UserPunishment\PunishmentWindow.cpp:328` |

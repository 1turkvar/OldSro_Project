# Ortak Kütüphane ve Ağ Hataları (`BSNET`, `NET`, `FW*`, `GFX`, `SEC`, `SOCK`, `THREAD`)

Toplam `20` ortak kütüphane/ağ hata dokümanı listelenmiştir.

| ID | Alan | Önem | Özet | `OldSro_Project` Konumu |
|---|---|---|---|---|
| `BSNET-001` | CMsg | `wrong` | String writes clamp without the 2-byte length prefix and throw instead of truncating | `JMX_Library\BSNet\Msg.cpp:138` |
| `BSNET-002` | CMsg | `crash` | Reading past the end of a received packet crashes the process on purpose | `JMX_Library\BSNet\Msg.h:119` |
| `BSNET-003` | CMsg | `wrong` | String reads in pop-back mode return without reading and leave the output unchanged | `JMX_Library\BSNet\Msg.cpp:173`, `JMX_Library\BSNet\Msg.h:192` |
| `BSNET-004` | CMsg | `minor` | Constructor copies an uninitialised pointer into the WSABUF (overwritten right after) | `JMX_Library\BSNet\Msg.cpp:17` |
| `FW11-023` | Framework / Server | `-` | FW11-023: NewSchedule clears structures that hold std::string with memset | `SilkroadOnline\Server\SR_ShardManager\SiegeFortress.cpp:41`, `JMX_Library\BSLib\NewSchedule\Schedule.h:79` |
| `FW11-024` | Framework / Server | `-` | FW11-024: RebuildEventList reports running periods with uninitialised times | `JMX_Library\BSLib\NewSchedule\ScheduleManager.cpp:281` |
| `FW11-025` | Framework / Server | `-` | FW11-025: CSchedule_Repeat_Sometime puts the running slot after the current time | `JMX_Library\BSLib\NewSchedule\Schedule.cpp:1627` |
| `FW11-026` | Framework / Server | `-` | FW11-026: CSchedule_Once_Date mixes up time fields | `JMX_Library\BSLib\NewSchedule\Schedule.cpp:1713`, `JMX_Library\BSLib\NewSchedule\Schedule.cpp:1741` |
| `FWAPP-003` | Server app | `wrong` | Private-address test compares bit subsets instead of prefixes | `JMX_ServerFramework\ServerFramework\ServerApp.cpp:36` |
| `FWAPP-011` | Server app | `wrong` | The patch-file directory is formatted but never appended | `JMX_ServerFramework\ServerFramework\ServerApp.cpp:222` |
| `FWUTIL-007` | Date/time | `wrong` | Local smalldatetime ignores daylight saving time | `JMX_Library\BSLib\Util\DateTimeUtil.cpp:76` |
| `GFX-010` | GFXFileManager | `wrong` | Import/ExportDirectory with overwrite copy into `<name>\<name>` when the directory exists | `JMX_Library\gfx\GFXFileManager\CPFileManager.cpp:1964`, `JMX_Library\gfx\GFXFileManager\CPFileManager.cpp:2113` |
| `NET-003` | NetEngine | `wrong` | `Connect` and `AddKeepAliveTarget` resolve the bind address but never use it | `JMX_Library\BSNet\KeepAlive.cpp:91`, `JMX_Library\BSNet\NetEngine.cpp:271` |
| `NET-007` | NetEngine | `wrong` | A session whose socket cannot be attached stays registered after its connect event | `JMX_Library\BSNet\Session.cpp:111` |
| `NET-008` | NetEngine | `wrong` | A file transfer offset only moves the byte counter, not the file position | `JMX_Library\BSNet\FileTransfer.cpp:73` |
| `NET-011` | NetEngine | `wrong` | Accepted sessions are announced before the peer address is stored | `JMX_Library\BSNet\SockListener.cpp:79` |
| `NET-012` | NetEngine | `minor` | Keep-alive reconnects block with the lock held, stalling session closes | `JMX_Library\BSNet\KeepAlive.cpp:16` |
| `SEC-001` | Security | `wrong` | Blowfish encryption does not pad buffers shorter than 7 bytes and reads 8 source bytes | `JMX_Library\BSNet\security\BlowFish.cpp:276` |
| `SOCK-005` | Sockets | `crash` | A datagram without a message task is released twice (unreachable today) | `JMX_Library\BSNet\SockDatagram.cpp:345` |
| `THREAD-005` | Threads | `crash` | Task destructor clears its thread manager first, so worker threads are never stopped | `JMX_Library\BSLib\thread\Task.cpp:17` |

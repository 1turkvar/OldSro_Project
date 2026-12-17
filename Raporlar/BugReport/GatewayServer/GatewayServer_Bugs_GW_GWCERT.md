# GatewayServer Hataları (`GW-*` ve `GWCERT-*`)

Toplam `7` Gateway / Gateway Cert hata dokümanı listelenmiştir.

| ID | Alan | Önem | Özet | `OldSro_Project` Konumu |
|---|---|---|---|---|
| `GW-002` | Gateway | `wrong` | One shard without an AgentServer ends the shard map build | `JMX_CommonServers\GatewayServer\ShardConditionManager.cpp:68` |
| `GW-006` | Gateway | `minor` | Notice count of 0xA104 wraps at 256 | `JMX_CommonServers\GatewayServer\ArticleManager.cpp:32` |
| `GWCERT-004` | Gateway cert | `minor` | The reserve captcha images of the start-up are never made | `JMX_CommonServers\GatewayServer\IBUVProcess.cpp:131` |
| `GWCERT-008` | Gateway cert | `wrong` | Yahoo age check takes its last field from the wrong string | `JMX_CommonServers\GatewayServer\CertifyDB.cpp:327` |
| `GWCERT-009` | Gateway cert | `wrong` | Joymax login-fail notice repeats the login request when parsing fails | `JMX_CommonServers\GatewayServer\CertifyDB.cpp:457` |
| `GWCERT-011` | Gateway cert | `wrong` | Captcha failure counts per address never reset | `JMX_CommonServers\GatewayServer\IBUVProcess.cpp:376` |
| `GWCERT-012` | Gateway cert | `minor` | Handlers read the result row when the query returned none | `JMX_CommonServers\GatewayServer\CertifyDB.cpp:97` |

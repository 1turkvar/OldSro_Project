# AgentServer Hataları (`AS-*`)

## `VSRO-Code-Fixes.md` — `AgentServer` Notu

- **XTrap algılama (`XTrap_BroadcastStep1` `0x00404590`):** `build.cmd agent AGENT_XTRAP_DETECTION_OFF=1` ile tespit logu ve disconnect çağrısı atlanır (varsayılan derlemede kapalıdır).
- **İstemci oturum devri (`Trying to switch session`):** `dwAgentServerSession` (`+0x0C`) ve `dwClientID` (`+0x10`) alanları ayrıldı.

## Dokümante `AS-*` Kayıtları

| ID | Alan | Önem | Özet | `OldSro_Project` Konumu |
|---|---|---|---|---|
| `AS-002` | AgentServer | `wrong` | A session ID 0 stops the 0x220A multi-session relay | `JMX_CommonServers\AgentServer\AgentMainProcess.cpp:965` |
| `AS-005` | AgentServer | `minor` | 0x6103 compares the token with an unset address when the peer address is unknown | `JMX_CommonServers\AgentServer\AgentMainProcess.cpp:572` |

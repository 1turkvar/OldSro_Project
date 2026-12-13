# AgentServer

AgentServer is the server a game client plays through. The GatewayServer certifies the account and
hands the login over; the client then connects to an AgentServer of its shard, and every packet of
the client passes through it on the way to and from the shard's game server.

- **Login tokens.** The gateway relays 0x6203 {client address, account, password, JID, security
  groups, extras}; the AgentServer stores it as a `CToken` and answers 0xA203 with the token ID,
  which the gateway gives the client. A token is used up by the first login attempt and dropped
  after 10 s (timer 2 of the main process, every 3 s).
- **Client login (0x6103).** Token ID, account, password, content ID and a 6-byte MAC. The content
  must be the shard's, the token must match address, account and password (case-sensitive).
  The user (`sUser`) is registered and the login goes to the GlobalManager (0x6201 relayed;
  answer 0xA201), then to the game server (0x6204; answer 0xA204), which ends with 0xA103 {1} to
  the client. Every failure answers 0xA103 {2, error} and closes the session.
- **Relays.** A user's packets get the JID appended and go to the user's target body (the game
  server; 0x6207 / 0x6208 / 0xA208 move it to another body). The game server reaches the clients
  with 0x2209 (one session), 0x220A (a session list at the end of the packet) and 0x220F + 0x220E
  (collect targets, then send).
- **GlobalManager requests.** 0x2206 kicks sessions, 0x620D and 0x6905 ban a JID, 0x6902 passes a
  billing notice to the client. Lost sessions are logged out (0x6202 to the GlobalManager, 0x6205
  to the game server); a lost cord to a game server drops its users and sets server state 4.
- **Client filter.** While in service a session without a server cord may send only the login
  opcodes (0x2001, 0x2002, 0x2110, 0x6103, 0x6110, 0x6314, 0x6316) and plain client
  opcodes (bit 0x1000 set, 0x8800 clear); anything else closes it. A traffic filter (Server.cfg
  `traffic_filter_activity service_on`, `traffic_filter_packet_count`,
  `traffic_filter_check_perid`, default 100 packets / 60000 ms) closes users that send too much.

Security mode 2. Monitor graphs: UserCount, TokenCount, MsgSentCount, MsgSentBytes.

## 2011 framework

`AgentServer.exe` was built on 2011-07-01, on a newer JMX_Library / JMX_ServerFramework than the
2008 servers. Those differences are in the shared sources under `#ifdef JMX_FRAMEWORK_2011`
(see `JMX_ServerFramework\FRAMEWORK_2011.md`); `build.cmd agent` builds the libraries a second time
with `AGENT_DEFS` into `build\lib\agent` (`AGENT_LIBS`), and the AgentServer sources are compiled
with the same defines.

## Files

| File | Content |
|---|---|
| `AgentServer.h/.cpp` | `CAgentServer` (0x52ABE0), monitor graphs |
| `AgentMainProcess.h/.cpp` | `CAgentMainProcess` and all packet handlers |
| `Token.h/.cpp` | `CToken`, `CTokenManager`, the token ID pool |
| `User.h/.cpp` | `sUser`, the user pool, `CUserManager` and the traffic filter |
| `WinMain.cpp` | `WinMain` |

The original behavior documented in [AS-005](../../docs/original-bugs/AS-005.md) remains.

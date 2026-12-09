# OldSro Projesi — Sunucu ve İstemci Sınırlamaları (Cap & Limit) Analiz Raporu

Bu rapor, `OldSro_Project` kaynak kodlarında (`SilkroadOnline\Server`, `JMX_CommonServers` ve `SilkroadOnline\Client`) tanımlı olan seviye, mastery, ekonomi, envanter, sosyal sistemler, ağ ve arayüz sınırlamalarını özetlemektedir.

---

## 1. Sunucu Tarafı Sınırlamaları

### 1.1. Seviye (Level) ve EXP Sınırlamaları
| Sabit / Kural | Değer | Dosya ve Konum | Açıklama |
|---|---|---|---|
| `LEVEL_CAP_EXP` | `110` | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:1677` | Karakterin EXP kazanabileceği üst seviye sınırı (`CGObjPC::OffsetExpPoint`, satır `5347-5368`). `110` seviyesinde bir sonraki seviyenin 1 EXP altında durur; `110` üstünde EXP düşürülür. |
| `LEVEL_NO_EXP` | `140` | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:1679` | Bu seviyeden itibaren hiçbir EXP değişimi uygulanmaz (satır `5379`). |
| `STRONG_MOB_MAX_LEVEL` | `110` | `SilkroadOnline\Server\SR_GameServer\Quest\SummonScrollEvent.cpp:59` | Summon Scroll ile çağrılan güçlü canavarların maksimum seviyesi. |
| Canavar Spawn Seviye Sınırı | `110` | `SilkroadOnline\Server\SR_GameServer\AINest.cpp:237` | `*(m_pRefObj + 0x198) > 110` kontrolü ile AI Nest spawn sınırı. |
| Pet (COS) Seviye Sınırı | `110` | `SilkroadOnline\Server\SR_GameServer\GObjCOS_Pet.cpp:958` | `pRecord->Lvl >= 110 || pRecord->Lvl >= m_pOwner->GetLevel()` (Pet, sahibini veya `110` seviyesini geçemez). |
| `RESURRECT_MAX_LEVEL` | `10` | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:1244` | Ücretsiz/başlangıç dirilme (resurrect) seviye sınırı. |
| `TELEPORT_FREE_LEVEL` | `20` | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:1922` | Ücretsiz ışınlanma üst seviye sınırı. |
| `TELEPORT_FREE_LEVEL2` | `10` | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:1924` | İkincil ücretsiz ışınlanma seviye sınırı. |
| `LEVEL_AUTO_INVEST` | `19` | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:1683` | Otomatik stat dağıtımı üst seviyesi. |
| `LEVEL_MASTERY_40` | `40` | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:1681` | Mastery / ülke seviye eşiği (`40`). |
| `ASSOCIATION_MIN_LEVEL` | `105` (`0x69`) | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:869` | Job/Association NPC etkileşimi için minimum seviye. |
| `CAMP_TRAINEE_MAX_LEVEL` | `39` (`0x27`) | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:601` | Training Camp çırak (trainee) maksimum seviyesi. |
| `CAMP_MENTOR_MAX_LEVEL` | `59` (`0x3B`) | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:603` | Training Camp eğitmen (mentor) seviye eşiği. |
| `CAMP_MEMBER_MAX_LEVEL` | `2` | `SilkroadOnline\Server\SR_GameServer\TrainingCamp.cpp:106` | Kamp üyesi iç seviye/kademe sınırı. |

### 1.2. Karakter, Stat, Envanter ve Eşya Sınırlamaları
| Sabit / Kural | Değer | Dosya ve Konum | Açıklama |
|---|---|---|---|
| `MAX_CHARACTERS_PER_USER` | `4` | `SilkroadOnline\Server\SR_ShardManager\UserCharacter.cpp:26` | Bir hesapta oluşturulabilecek maksimum karakter sayısı. |
| `MAX_LOBBY_INVENTORY` | `9` | `SilkroadOnline\Server\SR_ShardManager\Character.cpp:30` | Lobi ekranında gösterilen ekipman/envanter slot sayısı. |
| `MAX_LOBBY_AVATAR` | `5` | `SilkroadOnline\Server\SR_ShardManager\Character.cpp:31` | Lobi ekranında gösterilen avatar slot sayısı. |
| `STAT_POINTS_PER_LEVEL` | `5` | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:1693` | Seviye başına kazanılan stat puanı. |
| `HWAN_COUNT_MAX` | `5` | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:1675` | Maksimum Berserk (Hwan) küresi sayısı. |
| `INVENTORY_SLOT_LIMIT` | `112` (`0x70`) | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:774` | Karakter envanter slot üst sınırı. |
| `ITEM_MAX_MAGPARAM` | `12` | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:429` | Bir eşyadaki maksimum magic param (blue/stat) sayısı. |
| `ATTR_VALUE_MAX` | `31.0` | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:436` | Maksimum özellik (attribute) değeri. |
| `BLESS_MAX_PARAM_VALUE` | `1700` | `SilkroadOnline\Server\SR_GameServer\Bless_AvatarItemWithNPC.cpp:33` | Avatar bless/enchant maksimum parametre değeri. |
| `ENCHANT_MAX_PARAM_VALUE` | `1700` | `SilkroadOnline\Server\SR_GameServer\Enchant.cpp:47` | Eşya/avatar enchant maksimum parametre değeri. |
| `COS_NAME_MAX` | `12` | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:470` | Pet/COS ismi maksimum karakter uzunluğu. |
| `TRIJOB_NAME_MAX` | `12` | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:786` | Job takma adı (alias) maksimum karakter uzunluğu. |

### 1.3. Ekonomi, Depo, Pazar (Stall) ve Takas Sınırlamaları
| Sabit / Kural | Değer | Dosya ve Konum | Açıklama |
|---|---|---|---|
| `FMARKET_MAX_PRICE` | `9,999,999,999` (`0x2540BE3FF`) | `SilkroadOnline\Server\SR_GameServer\FleaMarket.cpp:65` | Stall (tezgah) üzerindeki bir eşya için maksimum fiyat. |
| `COS_SELL_PRICE_MAX` | `10,000,000` | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:473` | COS satış maksimum fiyatı. |
| `STORAGE_REQUEST_GOLD_LIMIT` | `1,000,000,000` | `SilkroadOnline\Server\SR_GameServer\GObjCOS_Pet.cpp:192` | Depo işleminde tek seferlik altın sınırı (1 milyar). |
| `STORAGE_MSG_GOLD_LIMIT` | `1,000,000,000` | `SilkroadOnline\Server\SR_GameServer\GObjPCTokenMap.cpp:62` | Depo mesajı altın sınırı. |
| `MAX_ITEM_PER_SHOP_TAB` | `240` | `SilkroadOnline\Server\ServerCommon\RefDataShop.h:88` | NPC mağaza sekmesi başına maksimum eşya sayısı. |
| `TRADE_MAX_DISTANCE` | `320.0f` | `SilkroadOnline\Server\SR_GameServer\TradeMgr.cpp:55` | Takas (exchange) için maksimum mesafe. |
| `FMARKET_MAX_DISTANCE` | `100.0` | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:673` | Pazar (FleaMarket) etkileşim mesafesi. |

### 1.4. Sosyal Sistemler, PK, Mesajlaşma ve Ağ Sınırlamaları
| Sabit / Kural | Değer | Dosya ve Konum | Açıklama |
|---|---|---|---|
| `GUILD_MAX_LOCKABLE_MEMBERS` | `12` | `SilkroadOnline\Server\SR_GameServer\Guild.cpp:347` | Guild içinde kilitlenebilir/yetkilendirilebilir üye sınırı. |
| Training Camp Üye Sınırı | `2` Mentor / `5` Trainee | `SilkroadOnline\Server\ServerCommon\TrainingCampCommon.h:288-292` | `CountMentors() >= 2`, `CountTrainees() >= 5`. |
| `FREE_BATTLE_MAX_TEAM` | `5` | `SilkroadOnline\Server\SR_GameServer\Object\GObjPC_MsgHandler.cpp:1633` | Free Battle takım/katılımcı sınırı. |
| `PK_PENALTY_POINT_MAX` | `200,000` | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:296` | Maksimum PK ceza puanı. |
| `PK_COUNT_MAX` | `15` | `SilkroadOnline\Server\SR_GameServer\GObjPC.cpp:298` | Maksimum PK sayacı. |
| `MESSENGER_MAX_FRIENDS` | `20` | `SilkroadOnline\Server\SR_GameServer\MessengerMgr.cpp:61` | Arkadaş listesi maksimum kişi sayısı. |
| `MESSENGER_MAX_MEMOS` | `20` | `SilkroadOnline\Server\SR_GameServer\MessengerMgr.cpp:58` | Maksimum çevrimdışı mesaj (memo) sayısı. |
| `MSG_ABUSE_LIMIT` | `500` | `SilkroadOnline\Server\SR_GameServer\UserMsgDumpMgr.cpp:28` | Kullanıcı mesaj/paket suistimal eşiği. |
| `MAX_AGENT_SESSION` | `2048` (`0x800`) | `SilkroadOnline\Server\SR_GameServer\AgentMsg.h:37` | Agent oturum tablosu üst sınırı. |
| `g_nMaxUserPerIP` | `-1` (Varsayılan sınırsız) | `JMX_CommonServers\GlobalManager\ContentUser.cpp:19` | `Server.cfg` içindeki `"MaxUserForNonePCBangIP"` ile IP başına kullanıcı limiti (`GlobalManager.cpp:286`). |

---

## 2. İstemci (`Client`) Tarafı Sınırlamaları

### 2.1. Seviye, Mastery ve Karakter Sınırlamaları
| Sabit / Kural | Değer | Dosya ve Konum | Açıklama |
|---|---|---|---|
| `LEVEL_MAX` | `110` | `SilkroadOnline\Client\client\Network\NetProcessInObject.cpp:230` | İstemci tarafı maksimum karakter seviyesi sabiti. |
| `DEFAULT_MAX_LEVEL` / `LEVEL_MAX` | `110` | `SilkroadOnline\Client\client\Windows\CIFPartyMatch.cpp:62`, `CIFPartyMatchRegister.cpp:51` | Party Match arayüzündeki varsayılan/maksimum seviye. |
| `SLOT_MAX_MASTERY_LEVEL` | `110` | `SilkroadOnline\Client\client\Core\SMasterySlotTable.cpp:11` | Skill penceresinde gösterilecek maksimum tekil mastery seviyesi (satır `53`). |
| `MASTERY_LEVEL_LIMIT` | `120` | `SilkroadOnline\Client\client\Windows\CIFSkillBoard.cpp:50` | Skill Board mastery seviye limiti. |
| `CHINESE_LIMIT` | `330` | `SilkroadOnline\Client\client\Windows\CIFSkill.cpp:45` | Çin (Chinese) karakterler için toplam mastery limiti. |
| `EUROPEAN_LIMIT_MAX` | `240` | `SilkroadOnline\Client\client\Windows\CIFSkill.cpp:44` | Avrupa (European) karakterler için toplam mastery limiti. |
| `BALANCE_CAP` | `120` | `SilkroadOnline\Client\client\Windows\CIFPlayerInfo.cpp:39`, `CIFPlayerMiniInfo.cpp:105` | Karakter bilgi ekranında balance hesaplama üst sınırı. |
| `kMschDefaultMaxLevel` | `140` | `SilkroadOnline\Client\client\Entity\CIDecoSkill.cpp:135` | DecoSkill varsayılan maksimum seviyesi. |
| `MAX_CHARACTERS` | `4` | `SilkroadOnline\Client\client\Scenes\CPSCharacterSelect.h:104` | Karakter seçim ekranındaki maksimum karakter slotu. |
| `HWAN_COUNT_MAX` | `5` | `SilkroadOnline\Client\client\Entity\CICPlayer.h:39` | Berserk (Hwan) göstergesi üst sınırı. |
| `MAX_JOB_LEVEL` | `7` | `SilkroadOnline\Client\client\Windows\CIFPrevJobInfo.cpp:32` | Job seviye göstergesi üst sınırı. |
| `kBeginnerMarkMaxLevel` | `19` | `SilkroadOnline\Client\client\Windows\CNIFOption.cpp:86` | Başlangıç (beginner) işareti maksimum seviyesi. |
| `kMaxLevelFreeRebirth` | `10` | `SilkroadOnline\Client\client\Windows\CGInterface.cpp:5496` | Ücretsiz dirilme maksimum seviyesi. |
| `QUEST_COUNTRY_LEVEL_LIMIT` | `40` | `SilkroadOnline\Client\client\Windows\CGInterface.cpp:2982` | Ülke/bölge görev sınırı. |

### 2.2. Envanter, Eşya, Ekonomi ve Pet Sınırlamaları
| Sabit / Kural | Değer | Dosya ve Konum | Açıklama |
|---|---|---|---|
| `TAB_COUNT_MAX` | `3` | `SilkroadOnline\Client\client\Windows\CIFInventory.h:170` | Envanter maksimum sekme sayısı. |
| `SLOT_COUNT_MAX` | `99` | `SilkroadOnline\Client\client\Windows\CIFInventory.h:171` | Envanter sekme/slot görünüm sınırı. |
| `MAX_MAGPARAM_PER_ITEM` | `12` | `SilkroadOnline\Client\client\Gameplay\CSOItem.h:26` | Eşya başına maksimum magic param sayısı. |
| `MAX_QUANTITY` | `5` | `SilkroadOnline\Client\client\Gameplay\CItemMallConfirmBuy.h:53` | Item Mall'da tek seferde alınabilecek non-stackable ürün adedi. |
| `GOLD_DROP_MAX` / `kMaxGoldShop` | `100,000,000` | `SilkroadOnline\Client\client\Windows\CIFInventory.cpp:131`, `SItemOperation.cpp:6` | Yere atılabilecek / mağaza işlemi maksimum gold (100M). |
| `GOLD_TRANSFER_MAX` / `kMaxGoldDefault` | `1,000,000,000` | `SilkroadOnline\Client\client\Windows\CIFInventory.cpp:132`, `SItemOperation.cpp:7` | Transfer/takas maksimum gold (1B). |
| `STALL_FEE_MAX` | `100,000` | `SilkroadOnline\Client\client\Network\NetProcessInInner.cpp:350` | Stall komisyon üst sınırı. |
| `GOLD_LIMIT` (Guild War) | `500,000,000` | `SilkroadOnline\Client\client\Windows\CIFRequestGuildWar.cpp:87` | Guild savaşı maksimum altın limiti. |
| `COS_HUNGRY_LIMIT` | `3000` | `SilkroadOnline\Client\client\Windows\CIFCOSInfo.cpp:62` | Pet açlık uyarı eşiği. |
| `PET_NAME_MAX` | `12` | `SilkroadOnline\Client\client\Windows\CIFCOSInfo.cpp:64` | Pet ismi maksimum karakter uzunluğu. |

### 2.3. Parti, Guild, Mesajlaşma ve Arayüz Sınırlamaları
| Sabit / Kural | Değer | Dosya ve Konum | Açıklama |
|---|---|---|---|
| `MAX_PARTY_MEMBERS` | `8` | `SilkroadOnline\Client\client\Windows\CIFParty.cpp:62` | Maksimum parti üyesi sayısı (`MAX_MEMBERS_SHARED = 8`, `MAX_MEMBERS_EACH = 4` - `CIFPartyMatchSlot.h:30-31`). |
| `CAMP_MEMBERS_MAX` | `8` | `SilkroadOnline\Client\client\Windows\CIFMentorMatchSlot.cpp:28` | Training Camp maksimum üye sayısı (1 master, 2 guardian, 5 trainee). |
| `MAX_ARENA_MEMBERS` | `16` | `SilkroadOnline\Client\client\Windows\CNIFBattleArena.h:126` | Battle Arena takım üye sınırı. |
| `MAX_GUILD_LEVEL` | `5` | `SilkroadOnline\Client\client\Windows\CIFGuildLevelUp.h:33` | Maksimum guild seviyesi. |
| `MAX_FRIENDS` | `20` | `SilkroadOnline\Client\client\Windows\CIFFriends.h:44` | Arkadaş listesi limiti. |
| `MAX_BLOCKED` / `MAX_CONTACTS` | `20` / `30` | `SilkroadOnline\Client\client\Windows\CIFWhisperList.h:42, 63` | Engellenen ve kayıtlı fısıltı kişisi limiti. |
| `kMaxChatLength` / `CHAT_MAX_LENGTH` | `100` | `SilkroadOnline\Client\client\Windows\CGInterface.cpp:3558`, `CIFEInputChatBox.cpp:14` | Tek sohbet mesajı maksimum karakter uzunluğu. |
| `CHAT_LIMIT_SECONDS` | `10` | `SilkroadOnline\Client\client\Network\NetProcessInInterface.cpp:5174` | Sohbet kısıtlama süresi (saniye). |
| `MAX_TRACKED_QUESTS` | `3` | `SilkroadOnline\Client\client\Windows\CNIFMinimap.h:74`, `CNIFQuestList.h:43` | Ekranda aynı anda takip edilebilen görev sayısı. |
| `SHORTCUT_MAX` / `PACKED_MAX_SLOT` | `40` | `SilkroadOnline\Client\client\Windows\CIFAutoPotion.h:38`, `AutoPotion.cpp:32` | Auto-potion / kısayol slot sınırı. |
| `DELAY_MAX_MS` | `9500` | `SilkroadOnline\Client\client\Windows\CIFAutoPotion.cpp:46` | Auto-potion gecikme üst sınırı (ms). |
| `LOGIN_IP_LIMIT` | `11` | `SilkroadOnline\Client\client\Scenes\CPSTitle.h:390` | Giriş IP listesi sınırı. |
| `CAMERA_ZOOM_MAX` | `150.0f` | `SilkroadOnline\Client\client\Windows\CGInterface.cpp:6080` | Kamera uzaklaştırma üst sınırı. |

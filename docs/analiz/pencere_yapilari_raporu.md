# OldSro Projesi — Client Pencere (UI) Yapıları Analiz Raporu

Bu rapor, `SilkroadOnline\Client\client\Windows\` altındaki **Eski UI (`CIF*`)** ve **Yeni UI (`CNIF*` / `CIFNew*`)** pencere mimarilerini, [CGInterface.cpp](file:///c:/Users/semih/Desktop/GitHub/OldSro_Project/SilkroadOnline/Client/client/Windows/CGInterface.cpp) ve [targets.py](file:///c:/Users/semih/Desktop/GitHub/OldSro_Project/targets.py) üzerindeki aktiflik durumlarıyla birlikte özetlemektedir.

---

## 1. Genel Mimari: `CIF*` (Eski UI) vs `CNIF*` (Yeni UI)

İstemci, iki farklı arayüz katmanını **aynı anda** kaynak kodunda ve derleme listesinde ([targets.py](file:///c:/Users/semih/Desktop/GitHub/OldSro_Project/targets.py)) barındırmaktadır:
1. **Eski Arayüz Sistemi (`CIF*` / `m_windows`):**
   - `resinfo\ginterface.txt` ve `resinfo\*.txt` layout dosyalarını kullanır (`CGInterface.cpp:1623`).
   - Birçok eski pencere sınıfı (`CIFUnderBar`, `CIFQuest`, `CIFItemMall`, `CIFWorldMap`, `CIFCommunity`, `CIFOption`, `CIFStallNetwork`, `CIFAlchemyProcess` vb.) `targets.py` içinde derlenmeye devam etse de, `CGInterface.cpp` tarafından **doğrudan çağrılmamaktadır** (yerlerini `CNIF*` veya `CIFNew*` sınıfları almıştır).
2. **Yeni Arayüz Sistemi (`CNIF*` / `g_NInterfaceResource`):**
   - `res_ui\*.2dt` arayüz dosyalarını yükler (`CGInterface.cpp:1219, 7008-7039`).
   - Aktif oyun içi arayüzün ana omurgasını (`CNIFUnderMenuBar`, `CNIFWorldMap`, `CNIFQuest`, `CNIFGuildWnd`, `CNIFOpenMarket`, `CNIFStallNetwork`, `CNIFEnchantWnd`, `CNIFTargetMenu` vb.) oluşturur.

---

## 2. Öne Çıkan Pencere Yapıları (Eski vs Yeni Karşılaştırması)

| Sistem | Eski Pencere (Old UI) | Yeni / Aktif Pencere (New UI) | Mevcut Durum (`CGInterface.cpp`) |
|---|---|---|---|
| **MainPopup** | `CIFMainPopup` (`ID: 25`, `resinfo\ifmainpopup.txt`) | — *(Paneller `CIFMainPopup` içinde kalmaya devam ediyor)* | **Kısmen Aktif:** `m_pMainPopupWnd` oluşturuluyor ve panelleri (`Inventory`, `Equipment`, `Skill`, `Action`, `Party`, `PlayerInfo`, `Quest`, `ApprenticeShip`) aktif kullanılıyor. Ancak `CIFMainPopup::OnCreate` (`satır 160-167`) içinde üst/yan sekme butonları (`10`–`16` ve `CONTROL_4`) `SetVisible(0)` ile gizlenmiştir. |
| **Alt Menü Barı (Underbar)** | `CIFUnderBar` (`CIFUnderBar.cpp`) | `CNIFUnderMenuBar` (`res_ui\nifundermenubar.2dt`, `NIF_UNDER_MENU_BAR`) | **Yeni Aktif:** `CGInterface.cpp:7008` `CNIFUnderMenuBar` yükler. `CIFUnderBar` referansı `CGInterface.cpp` içinde `0` adettir. Eski `ToggleMainPopupWnd()` yalnızca `CIFUnderBar.cpp:731`'de çağrılır. |
| **Hedef Penceresi (Target)** | `CIFTargetWindow` (`ID: 16`, `WND_TARGET`) ve alt tipleri (`Player`, `JobPlayer`, `CommonEnemy`, `SpecialMob`, `FortressStructure`) | `CNIFTargetMenu` (`res_ui\targetmenu.2dt`, `NIF_TARGET_MENU`) | **İkisi Birlikte Aktif:** Ana hedef barı olarak `CIFTargetWindow` (`ID: 16`) halen aktif kullanılıyor (`CGInterface.cpp:6589, 8403`). Sağ tık/hedef menüsü için ise `CNIFTargetMenu` (`CGInterface.cpp:6274`) yükleniyor. |
| **Görev (Quest)** | `CIFQuest` (`CIFQuest.cpp`), `CIFQuestInfo`, `CIFQuestSlot*` | `CNIFQuest` (`res_ui\questlist.2dt`, `NIF_QUEST_LIST`), `CNIFMiniQuestWnd` (`res_ui\questminilist.2dt`), `res_ui\quest_re.2dt` | **Yeni Aktif:** `CGInterface.cpp:1335-1357, 7013, 7039` tamamen `CNIFQuest` ve `CNIFMiniQuestWnd` kullanır (`CIFQuest` referansı `0`). *(Not: Ödül penceresi `WND_QUEST_REWARD = 38` ve `CIFQuestReward` / `CNIFQuestReward` yapıları da mevcuttur.)* |
| **F10 Item Mall** | `CIFItemMall` (`CIFItemMall.cpp`) ve `CIFItemMall*` alt sınıfları (`Shop`, `HotStore`, `Inventory`, `Trunk`, `Zzim` vb.) | `CIFNewItemMall` (`ID: 167`, `WND_NEW_ITEM_MALL`) ve `CIFNewItemMall*` alt sınıfları | **Yeni Aktif:** `CGInterface.cpp:5779` `CIFNewItemMall` kullanır (`CIFItemMall` referansı `0`). |
| **Dünya Haritası (World Map)** | `CIFWorldMap` (`CIFWorldMap.cpp`) | `CNIFWorldMap` (`NIF_WORLD_MAP`), `CNIFWorldMapGuide` (`res_ui\worldmapguide.2dt`) | **Yeni Aktif:** `CGInterface.cpp:680, 2075, 2685, 4306` tamamen `CNIFWorldMap` kullanır (`CIFWorldMap` referansı `0`). |
| **Topluluk / Guild** | `CIFCommunity`, `CIFGuildWar`, `CIFGuildLevelUp`, `CIFGuildNotify*` | `CNIFGuildWnd` (`res_ui\guild.2dt`, `NIF_COMMUNITY`), `CNIFCommunityWnd`, `res_ui\guild_intro.2dt`, `res_ui\guild_gp.2dt` | **Yeni Aktif:** `CGInterface.cpp:695, 7011, 7663` `CNIFGuildWnd` (`NIF_COMMUNITY`) kullanır (`CIFCommunity` ve `CIFGuildWar` referansı `0`). |
| **Stall Network / Open Market** | `CIFStallNetwork` | `CNIFStallNetwork` (`res_ui\stallnetwork.2dt`), `CNIFOpenMarket` (`res_ui\open_market_main.2dt`, `open_market_2.2dt`) | **Yeni Aktif:** `CGInterface.cpp:3064, 3224, 7015` `CNIFStallNetwork` ve `CNIFOpenMarket` kullanır (`CIFStallNetwork` referansı `0`). |
| **Alchemy / Enchant** | `CIFAlchemyBox`, `CIFAlchemyProcess`, `CIFAlchemyReinforce`, `CIFAlchemyEnchantMagic` | `CNIFAlchemyWnd`, `CNIFEnchantWnd` (`res_ui\nifenchantwnd.2dt`, `NIF_ENCHANT`) | **Yeni Aktif:** `CGInterface.cpp:3329, 5413, 6372` `CNIFEnchantWnd` kullanır (`CIFAlchemyProcess` referansı `0`). *(Not: Eski `CIFAlchemy*` sınıfları `WND_COMPOSITE_ITEM` veya eski akışlar için derlenmektedir.)* |
| **Seçenekler (Option)** | `CIFOption`, `CIFOption_Video`, `CIFOption_Audio`, `CIFOption_Camera`, `CIFOption_Game`, `CIFOption_Input`, `CIFOption_Quit` | `CNIFOption` (`CNIFOption.cpp`) | `CNIFOption` yeni arayüz tarafında yer alır; `CIFOption_*` alt panelleri sistem menüsü üzerinden kullanılır. |

---

## 3. `CGInterface` Üzerinde Aktif Yüklenen Yeni UI (`.2dt`) Dosyaları

[CGInterface.cpp](file:///c:/Users/semih/Desktop/GitHub/OldSro_Project/SilkroadOnline/Client/client/Windows/CGInterface.cpp) içinde `g_NInterfaceResource.LoadInterfaceFile(...)` ile yüklenen tüm `.2dt` dosyaları:

- `res_ui\nifundermenubar.2dt` (`CNIFUnderMenuBar`) — Alt menü barı (satır `7008`)
- `res_ui\nifeventword.2dt` (`CNIFEventWord`) — Etkinlik kelime toplama (satır `7009`)
- `res_ui\guild.2dt` (`CNIFGuildWnd` / `NIF_COMMUNITY`) — Guild & Topluluk (satır `7011`)
- `res_ui\guild_intro.2dt` (`CNIFGuildIntroWnd`) — Guild tanıtım (satır `7018`)
- `res_ui\guild_gp.2dt` (`CNIFGPHistoryWnd`) — Guild GP geçmişi (satır `7023`)
- `res_ui\questlist.2dt` (`CNIFQuest`) — Görev listesi (satır `7013`)
- `res_ui\questminilist.2dt` (`CNIFMiniQuestWnd`) — Mini görev takip listesi (satır `7039`)
- `res_ui\quest_re.2dt` (`CNIFQuestReward`) — Görev ödülü (satır `1901`)
- `res_ui\open_market_main.2dt` & `res_ui\open_market_2.2dt` (`CNIFOpenMarket`) — Açık pazar (satır `7015`, `1219`)
- `res_ui\stallnetwork.2dt` (`CNIFStallNetwork`) — Stall ağı (satır `3064`)
- `res_ui\nifenchantwnd.2dt` (`CNIFEnchantWnd`) — Enchant/Alchemy penceresi (satır `3329`)
- `res_ui\targetmenu.2dt` (`CNIFTargetMenu`) — Hedef sağ-tık menüsü (satır `6274`)
- `res_ui\worldmapguide.2dt` (`CNIFWorldMapGuide`) — Dünya haritası rehberi (satır `2080`, `2678`)
- `res_ui\frpvp.2dt` (`CNIFFreeBattlePvp`) — Free Battle PvP (satır `1234`)
- `res_ui\reputation.2dt` (`CNIFConfirmReputation`) — İtibar/onay penceresi (satır `1886`)
- `res_ui\nifserverevent.2dt` (`CNIFServerEvent`) — Sunucu etkinliği (satır `3125`)
- `res_ui\nifcollectionwnd.2dt` (`CNIFCollectionWnd`) — Koleksiyon penceresi (satır `7028`)
- `res_ui\nifsummonpartyuserwnd.2dt` (`CNIFSummonPartyUserWnd`) — Parti üyesi çağırma (satır `7033`)

---

## 4. Aktif Kullanılan Eski (`CIF*`) Pencereler (Özet)

`CNIF*` sistemine geçilmiş olsa da aşağıdaki `CIF*` pencereleri `CGInterface` ve oyun içi akışta **halen aktif** olarak kullanılmaktadır:
- **`CIFMainPopup`** (`ID: 25`) ve alt panelleri: `CIFInventory` (`70`), `CIFEquipment` (`71`), `CIFParty` (`72`), `CIFSkill` (`73`), `CIFAction` (`74`), `CIFPlayerInfo` (`75`), `CIFApprenticeShip` (`77`).
- **`CIFTargetWindow`** (`ID: 16`) ve alt sınıfları (`Player`, `JobPlayer`, `CommonEnemy`, `SpecialMob`, `FortressStructure`).
- **`CIFPlayerMiniInfo`** (`ID: 11`), **`CIFQuickPartyWnd`** (`ID: 24`), **`CIFChatViewer`** (`ID: 1`), **`CIFMinimap`** (`ID: 10`), **`CIFExtQuickSlot`**, **`CIFAutoPotion`**.
- **NPC & Ticaret Pencereleri:** `CIF_NPCTalk` / `CIF_NPCWindow` (`ID: 30`), `CIFStore` (`ID: 15`), `CIFStorageRoom` (`ID: 19`), `CIFExchange` (`ID: 26`), `CIFStall` (`ID: 33`), `CIFSpecialtyDeal`.
- **Diğer:** `CIFNewItemMall` (`ID: 167`), `CIFMessageBox` (`ID: 31`), `CIFSystemWnd`, `CIFWholeChat` (`ID: 56`), `CIFGameGuide` (`ID: 32`), `CIFFortressMap` / `CIFFortressBusiness` / `CIFFortressWarApplyWnd`.

---

## 5. Özet Değerlendirme
Projede **Old UI (`CIFUnderBar`, `CIFQuest`, `CIFItemMall`, `CIFWorldMap`, `CIFCommunity`, `CIFStallNetwork`, `CIFAlchemyProcess`)** sınıflarının tamamı kaynak kodda ve `targets.py` derleme listesinde mevcuttur; ancak çalışma zamanında `CGInterface` bunların yerine **`CNIF*` (`res_ui\*.2dt`)** ve **`CIFNewItemMall`** pencerelerini kullanmaktadır. `CIFMainPopup` ve `CIFTargetWindow` ise hibrit biçimde aktif kalmaya devam etmektedir (`CIFMainPopup` sekmeleri gizli, `CIFTargetWindow` ise `CNIFTargetMenu` ile birlikte çalışır).

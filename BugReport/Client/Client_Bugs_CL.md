# İstemci Hataları (`Client`: `CL-*` ve `LD-*`)

Toplam `66` istemci hata dokümanı incelendi (`README.md` içinde 13, ek `CL-*.md` / `LD-*.md` olarak 53).

## Mimari / Porting Notları (`docs/HANDOVER_client_port.md`)

- **`CEFController.h/.cpp` hatalı boyut/slot:** Mevcut kodda `sizeof=4 / 2 slot` olarak port edilmiş; gerçek boyut `0x14`, `7 slot`, alanlar `+4 m_sortKey`, `+8 m_pOwner`, `+0xC m_pPrev`, `+0x10 m_pNext`.
- **`InstPool.h` padding hatası:** `itemSize` sabit `12` varsayılıyor; `CEFGroup` / `CEFEffect` için `roundup8(12 + sizeof(T))` (`16`) gerekli.
- **`CObjChild` `+0x14` alanı:** `LList<STimerEntry>` zamanlayıcı listesi olmasına rağmen mevcut portta yanlış etiketlenmiş.
- **`CIFOption::OnButton50Clicked`:** Henüz port edilmemiş 5 sayfa üye fonksiyonu (`0x6F2ED0`, `0x6EF330`, `0x6EFA40`, `0x6F2970`, `0x6F1680`) extern bırakılmış.

## Dokümante `CL-*` / `LD-*` Kayıtları

| ID | README? | Önem | Özet / Başlık | `OldSro_Project` Konumu |
|---|---|---|---|---|
| `CL-001` | Evet | `minor` | Saved log lines are cut at 49 characters (EM_GETLINE size word written as the text "1") | `JMX_Library\gfx\gfxmainframe\LogViewer.cpp:148` |
| `CL-002` | Evet | `crash` | Closing a log window reads the viewer after its own WM_DESTROY handler deleted it | `JMX_Library\gfx\gfxmainframe\LogViewer.cpp:83` |
| `CL-003` | Evet | `crash` | CloseAll advances the map iterator of the entry the close just erased | `JMX_Library\gfx\gfxmainframe\LogViewerMgr.cpp:143` |
| `CL-004` | Evet | `minor` | Wide sign test looks at the low byte only | `JMX_Library\gfx\gfxmainframe\StringProcessW.cpp:44` |
| `CL-005` | Evet | `wrong` | ReadDouble exponent and validity flag handling | `JMX_Library\BSLib\Util\StringCheck.cpp:407`, `JMX_Library\gfx\gfxmainframe\StringProcessW.cpp:244` |
| `CL-008` | Evet | `wrong` | TGA row order bit and run-length packets crossing a row | `JMX_Library\gfx\gfxmainframe\Tga.cpp:47`, `JMX_Library\gfx\gfxmainframe\Tga.cpp:492` |
| `CL-014` | Evet | `minor` | The delay rate divides by a zero total time | `SilkroadOnline\Client\client\Gameplay\ItemReuseDelayManager.cpp:25`, `SilkroadOnline\Client\client\Windows\SkillCoolTimeManager.cpp:26` |
| `CL-0930` | Evet | `minor` | ReleaseDirectDraw clears the DirectDraw pointer before releasing it (leak; unreachable) | `JMX_Library\gfx\gfxmainframe\LDDRAW.cpp:34`, `JMX_Library\gfx\gfxmainframe\LDDRAW.h:28` |
| `CL-0931` | Evet | `minor` | Lock passes sizeof(DDSURFACEDESC) as the DDSURFACEDESC2 size (lock fails; unreachable) | `JMX_Library\gfx\gfxmainframe\LDDRAW.cpp:50` |
| `CL-0965` | Evet | `minor` | WriteBytes allocates a spare empty node when a write fills exactly 4096 bytes | `SilkroadOnline\Client\client\FileSystem\MsgStreamBuffer.cpp:179` |
| `CL-0982` | Evet | `hang / uninit-read` | DispatchEnabledPhases recurses forever on a bare CGWnd and returns uninitialized on the disabled path | `SilkroadOnline\Client\client\Windows\CGWnd.cpp:96` |
| `CL-0985` | Evet | `robustness/leak` | BeginRendering/EndRendering ignore graphics failures and never roll back | `SilkroadOnline\Client\client\Renderer\CBufRender.cpp:98`, `SilkroadOnline\Client\client\Renderer\CBufRender.cpp:112` |
| `CL-0986` | Hayır (ek dosya) | `-` | CL-0986: ModDataTexAni constructor overwrites its freshly-set identity matrix | `SilkroadOnline\Client\client\Core\ModDataTexAni.cpp:31` |
| `CL-0987` | Evet | `minor` | Destructor leaks the pooled CPartyRegData registration values (only ClearRegistrations deletes them) | `SilkroadOnline\Client\client\Gameplay\CPartyRegDataMgr.cpp:41` |
| `CL-0989` | Hayır (ek dosya) | `-` | CL-0989: CWorldMapGuideData::ReadEventGuide truncates the flag column to a BYTE | `SilkroadOnline\Client\client\World\CWorldMapGuideData.cpp:195`, `SilkroadOnline\Client\client\World\CWorldMapGuideData.h:87` |
| `CL-1018` | Hayır (ek dosya) | `-` | CL-1018 — CICharactor drops pending health updates without returning them to their pool | `SilkroadOnline\Client\client\Entity\CICharactor.cpp:2575`, `SilkroadOnline\Client\client\Entity\CICharactor.cpp:2852` |
| `CL-1020` | Hayır (ek dosya) | `-` | CL-1020 — OnEventZoneObject looks up a zone's entry rule by the low byte of the zone id | `SilkroadOnline\Client\client\Windows\CIEventRuntimeObj.cpp:126`, `SilkroadOnline\Client\client\World\EventZoneCallback.cpp:45` |
| `CL-1032` | Hayır (ek dosya) | `-` | CL-1032 — CISkillObj::Render decides the stealth test by the last stealth kind only | `SilkroadOnline\Client\client\Entity\CISkillObj.cpp:144` |
| `CL-1076` | Hayır (ek dosya) | `-` | CL-1076: the dungeon portals are tinted by their portal id | `SilkroadOnline\Client\Landscape\MapEngine\SWorld.cpp:2869` |
| `CL-1302` | Hayır (ek dosya) | `-` | CL-1302: CIFSliderCtrl does not snap a dragged thumb to the step | `SilkroadOnline\Client\client\Controls\CIFSliderCtrl.cpp:228`, `SilkroadOnline\Client\client\Windows\CNIFSliderCtrl.cpp:364` |
| `CL-1607` | Hayır (ek dosya) | `-` | CL-1607: the timed effects of an item are never freed by its destructor or Reset | `SilkroadOnline\Client\client\Gameplay\CSOItem.cpp:133` |
| `CL-1900` | Hayır (ek dosya) | `-` | CL-1900: IsSml2Text accepts a markup text without the closing tag | `SilkroadOnline\Client\client\Core\CPMLParser.cpp:219` |
| `CL-1901` | Hayır (ek dosya) | `-` | CL-1901: the parallel-ray skip of the bounding-sphere test can never trigger | `SilkroadOnline\Client\client\Entity\CCObjAnimation.cpp:344` |
| `CL-1906` | Hayır (ek dosya) | `-` | CL-1906: an out-of-range compound kind of type 3 returns the kind as a pointer | `SilkroadOnline\Client\client\Resources\ResourceMgr.cpp:379` |
| `CL-1907` | Hayır (ek dosya) | `-` | CL-1907: the file name of a name without a backslash is empty | `SilkroadOnline\Client\client\Resources\ResourceMgr.cpp:520` |
| `CL-1908` | Hayır (ek dosya) | `-` | CL-1908: a reused animation keeps an extra resource reference | `SilkroadOnline\Client\client\Core\CResObject.cpp:696` |
| `CL-1912` | Hayır (ek dosya) | `-` | CL-1912: RestartTimer runs the timer in milliseconds instead of seconds | `SilkroadOnline\Client\client\Windows\CGInterface.cpp:1423` |
| `CL-1920` | Hayır (ek dosya) | `-` | CL-1920: S_ObjectAniToIndexDel looks its animation up in the wrong table | `SilkroadOnline\Client\client\Core\CGScript.cpp:1429` |
| `CL-1943` | Hayır (ek dosya) | `-` | CL-1943: the mentor registration store leaks its list pages on destruction | `SilkroadOnline\Client\client\Core\CMentorRegDataMgr.cpp:23`, `SilkroadOnline\Client\client\Core\CMentorRegDataMgr.h:25` |
| `CL-1946` | Hayır (ek dosya) | `-` | CL-1946: the manufacturing check compares uninitialised element counts | `SilkroadOnline\Client\client\Gameplay\CAlchemyMgrManufacturing.cpp:160` |
| `CL-1953` | Hayır (ek dosya) | `-` | CL-1953: auto-potion shortcut slots above 40 come back as slot 40 after a relog | `SilkroadOnline\Client\client\Gameplay\AutoPotion.cpp:211` |
| `CL-1962` | Hayır (ek dosya) | `-` | CL-1962: a magic stone treats a repairable equipment piece as a weapon | `SilkroadOnline\Client\client\Windows\CIFAlchemyReinforce.cpp:610` |
| `CL-1974` | Hayır (ek dosya) | `-` | CL-1974: a hawk created without a model crashes in CIDPHawk::OnCreate | `SilkroadOnline\Client\client\Core\CIDPHawk.cpp:122` |
| `CL-2007` | Hayır (ek dosya) | `-` | CL-2007: '*' in the second target column of an effect row changes the first column | `SilkroadOnline\Client\client\Effects\GlobalEffectManager.cpp:1230`, `SilkroadOnline\Client\client\Effects\SSkillEffectPhase.h:38` |
| `CL-2017` | Hayır (ek dosya) | `-` | CL-2017: only the selected guild war's time left counts down | `SilkroadOnline\Client\client\Windows\CNIFGuildWar.cpp:273` |
| `CL-2030` | Hayır (ek dosya) | `-` | CL-2030: the world map's fortress guild marks take the region row as their world z | `SilkroadOnline\Client\client\Windows\CNIFWorldMap.cpp:3060` |
| `CL-2034` | Hayır (ek dosya) | `-` | CL-2034: the minimap tile tint wraps and is never applied | `SilkroadOnline\Client\client\Windows\CIFMinimap.cpp:639` |
| `CL-2035` | Hayır (ek dosya) | `-` | CL-2035: the open market registration sends a record address as the type group | `SilkroadOnline\Client\client\Core\InterfaceNetSender.cpp:1920`, `SilkroadOnline\Client\client\Windows\CNIFOpenMarketRegistrationWnd.cpp:571` |
| `CL-2043` | Hayır (ek dosya) | `-` | CL-2043: the letter's job-suit check tests the text instead of the addressee | `SilkroadOnline\Client\client\Core\InterfaceNetSender.cpp:1823` |
| `CL-2057` | Hayır (ek dosya) | `-` | CL-2057: the "NeverExtinct" life command never ages an element at frame 1 | `SilkroadOnline\Client\client\Effects\CEFUpdater.cpp:268` |
| `CL-2061` | Hayır (ek dosya) | `-` | CL-2061: the script log line dereferences NULL for a handler missing from the function table | `SilkroadOnline\Client\client\Core\CGScript.cpp:4940` |
| `CL-2105` | Hayır (ek dosya) | `-` | CL-2105: CQuestManager::RemoveQuestEntry never deletes the quest | `SilkroadOnline\Client\client\Gameplay\CQuestManager.h:41` |
| `CL-2107` | Hayır (ek dosya) | `-` | CL-2107: __SQuestContents::ReadFromPacket drops the entries of a 255-entry objective | `SilkroadOnline\Client\client\ResInfo\__SQuestContents.cpp:97` |
| `CL-2117` | Hayır (ek dosya) | `-` | CL-2117: CIFSlotWithHelp::AppendPetHelp never shows the recall time | `SilkroadOnline\Client\client\Controls\CIFSlotWithHelp.cpp:4725` |
| `CL-2127` | Hayır (ek dosya) | `-` | CL-2127: the exchange window's empty-offer test and first-free-slot search | `SilkroadOnline\Client\client\Windows\CIFExchange.cpp:218`, `SilkroadOnline\Client\client\Windows\CIFExchange.cpp:629` |
| `CL-2131` | Hayır (ek dosya) | `-` | CL-2131: a storage withdraw from an unknown slot kind reads the target slot as the storage | `SilkroadOnline\Client\client\Windows\CIFInventory.cpp:621` |
| `CL-2132` | Hayır (ek dosya) | `-` | CL-2132: an equipment / avatar slot without an item sends an unset source slot | `SilkroadOnline\Client\client\Windows\CIFInventory.cpp:1507` |
| `CL-2133` | Hayır (ek dosya) | `-` | CL-2133: the item dialog result tests the wrong item for single-unit scrolls | `SilkroadOnline\Client\client\Windows\CIFInventory.cpp:1685`, `SilkroadOnline\Client\client\Windows\CIFInventory.cpp:1691` |
| `CL-2141` | Hayır (ek dosya) | `-` | CL-2141: the specialty deal's trade scale ignores the price it is given | `SilkroadOnline\Client\client\Windows\CIFSpecialtyDeal.cpp:267`, `SilkroadOnline\Client\client\Windows\CIFSpecialtyDeal.h:106` |
| `CL-2153` | Hayır (ek dosya) | `-` | CL-2153: the new item mall countdown badge shows the recommendation picture | `SilkroadOnline\Client\client\Windows\CIFNewItemMallShopItemSlot.cpp:461` |
| `CL-2154` | Hayır (ek dosya) | `-` | CL-2154: the new item mall basket purchase spends the same silk points again | `SilkroadOnline\Client\client\Windows\CIFNewItemMallMessageBox.cpp:563` |
| `CL-2157` | Hayır (ek dosya) | `-` | CL-2157: limited-period packages filed into the advertising list | `SilkroadOnline\Client\client\Windows\CIFNewItemMallShopSlot.cpp:779`, `SilkroadOnline\Client\client\Windows\CIFNewItemMallShopSlot.h:212` |
| `CL-2158` | Hayır (ek dosya) | `-` | CL-2158: new item mall shop records never freed | `SilkroadOnline\Client\client\Windows\CIFNewItemMallShopSlot.cpp:158`, `SilkroadOnline\Client\client\Windows\CIFNewItemMallShopSlot.h:179` |
| `CL-2192` | Hayır (ek dosya) | `-` | CL-2192: CIFCASRequestHelp submits an over-long request after reporting it | `SilkroadOnline\Client\client\Windows\CIFCASRequestHelp.cpp:276` |
| `CL-2200` | Hayır (ek dosya) | `-` | CL-2200: battery blink timer looked up by its interval | `SilkroadOnline\Client\client\Windows\CCountBox.cpp:242` |
| `CL-2203` | Hayır (ek dosya) | `-` | CL-2203: weather colour fade overlay gets green and blue swapped | `SilkroadOnline\Client\client\Environment\CGWeatherManager.cpp:490` |
| `CL-2207` | Hayır (ek dosya) | `-` | CL-2207 — CEScript::ClearObjects steps an iterator past an erased node | `SilkroadOnline\Client\client\Effects\CEScript.cpp:112` |
| `CL-2210` | Hayır (ek dosya) | `-` | CL-2210 — LoadNamedFileSection takes the section length from the marker size | `SilkroadOnline\Client\client\Core\ScriptText.cpp:224`, `SilkroadOnline\Client\client\Core\ScriptText.h:36` |
| `CL-2212` | Hayır (ek dosya) | `-` | CL-2212 — WriteIndexedBmpWithTag writes uninitialized palette bytes and ignores a failed destination | `SilkroadOnline\Client\client\World\IndexedBitmap.cpp:130`, `SilkroadOnline\Client\client\World\IndexedBitmap.h:26` |
| `CL-2216` | Hayır (ek dosya) | `-` | CL-2216: CPMLLayer: unchecked pool allocations and stray table alignment | `SilkroadOnline\Client\client\Core\CPMLLayer.cpp:400`, `SilkroadOnline\Client\client\Core\CPMLLayer.cpp:411` (+8) |
| `CL-2218` | Hayır (ek dosya) | `-` | CL-2218: CPMLLayer::ApplyLineAlignment is not idempotent | `SilkroadOnline\Client\client\Core\CPMLLayer.cpp:661` |
| `CL-2219` | Hayır (ek dosya) | `-` | CL-2219: CPMLParser::ProcessTableTag looks a table up by its tag id | `SilkroadOnline\Client\client\Core\CPMLParser.cpp:488` |
| `CL-2229` | Hayır (ek dosya) | `-` | CL-2229: CIFJobRank::RefreshPage looks up an uninitialised text key for an unknown row kind | `SilkroadOnline\Client\client\Windows\CIFJobRank.cpp:142` |
| `CL-2309` | Hayır (ek dosya) | `-` | CL-2309: list control never numbers an appended group start row | `SilkroadOnline\Client\client\Controls\CIFListCtrl.cpp:446` |
| `LD-002` | Hayır (ek dosya) | `-` | LD-002: removing a peer works the wrong way round | `Common\Framework\PeerTable.cpp:63` |
| `LD-123` | Hayır (ek dosya) | `-` | LD-123: disabled CImgScrollBar draws the arrows from outside their images | `SilkroadOnline\Client\Launcher\ImgScrollBar.cpp:118` |

# GameServer `VSRO-Code-Fixes.md` ve Hotfix Özeti

## 1. `VSRO-Code-Fixes.md` — `SR_GameServer` Düzeltmeleri

| Konu | Kök Neden ve Çözüm | Durum / Not |
|---|---|---|
| Siege Fortress dünya yapılandırması (`RefGameWorldConfig`) | Grup başına tek satır yerine `multimap` ile tüm satırların tutulması ve doğru field offsetleri | Mevcut fork `multimap` ve düzeltilmiş offsetleri kullanıyor |
| İlk oyun güncellemesinde sıfıra bölme (`0xC0000094`, `GameTickStat_End`) | Yavaş geçiş/nesne/mesaj sayaçları için `100` örnek başlangıç değeri (`0x00C669C0`, `0x00C669DC`, `0x00C669F8`) | Mevcut fork orijinal `100` değerini koruyor |
| Lua kapatma çökmesi (`0xC0000005`, `CNormalEvent::~CNormalEvent`) | Çift `lua_close()` çağrısını önlemek için `ScriptState` sahiplik temizliği | Eski dalda kaldı; mevcut fork doğrudan `lua_close()` içeriyor |
| İtem alırken NPC observer sonsuz döngüsü (`CGObjPC::FindInteractionNPC`) | `Map20_HasLowerBound()` kaldırılıp `std::set<CObserver*>` araması kullanıldı (`d83aa9bc`) | Eksik gözlemci için `0x1C0D` döner |
| Samarkand ışınlanma stack taşması (`0xC0000409`, `CGObjPC::OnTeleportRequest`) | `GetPosInfo()` 14 byte yazarken `WORD[4]` yerine `GOBJ_ENTRY_POINT` kullanıldı (`786d1308`) | Stack cookie bozulması giderildi |
| Yeniden bağlanmada petlerin kaybolması (`CGItemCOSSummoner::RefreshEngagedCOS`) | `AddPetData()` çağrısının geri eklenmesi (`698cc48f`) | `0x30C8` paketleri tekrar gönderiliyor |
| Ghost Walk Phantom kopması (`SkillAction_CalcMoveDest` / `ResolveMove`) | `CRegionManagerBody::ResolveMove()` çağrısına `&place` ve `&dest` geçildi (`85ae3b87`) | Düzeltildi (özel test bekliyor) |
| Yeni karakter Event Guide çökmesi (`0x70EA` -> `0xB0EA`) | `0xB1EA` yerine `0xB0EA` yanıt opcode'u (`a60e02f8`) | Mevcut fork `0xB0EA` gönderiyor |
| Dünya girişi sonrası Open Market kopması (`0x750E`) | `CSuspectUserManager` singleton pointer'ının (`ms_pInstance`) yapıcı/yıkıcı sırasına hizalanması (`865496a2`) | `0xB50E` yanıtı doğrulandı |
| Silk billing MD5 imzası (`0x006A1750`) | `CgiCallForMuiltiFarmMgr.cpp` içinde `CGI_SILK_CONSTANTS` ile gömülü imza doğrulaması | Derleme zamanı entegre |

## 2. `docs/hotfixes/` — GameServer Hotfixleri

- **`ground-teleport.md`:** `RefTeleportLinkedEvent::str20` (`+0x20`) ve `RefTeleportRow::vecLink` (`+0x38`, `GetLink(0)`) offset hataları giderildi (`C_ASSERT` eklendi).
- **`temple-gate-names.md`:** `RefGameWorld::WorldCodeName128` (`+0x04`) offset hatası giderildi; Selkis/Neith, Anubis/Isis, Haroeris/Seth ve `TempleWorldName()` düzeltildi.

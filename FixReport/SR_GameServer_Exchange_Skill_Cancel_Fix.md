# SR_GameServer — PvP Sırasında Exchange İle Seri Skill Basma (Animation Cancel) Düzeltmesi

**Tarih:** 2026-12-11  
**Modül:** `SR_GameServer`  
**İlgili Dosya:** `SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp`  
**Orijinal Referans Adresi:** `0x00515578` (`CGObjPC::OnTradeReq` — `0x5154E0 + 0x98`)

---

## 1. Sorun Özeti

PvP veya saldırı sırasında oyuncular skill kullandıktan hemen sonra kendilerine veya başka bir oyuncuya Exchange/Trade isteği (`0x7081`) gönderdiğinde, mevcut skill animasyon/bekleme kilidi sunucu tarafında sıfırlanıyordu. Bu durum oyuncuların skill bekleme/animasyon süresini atlayarak art arda seri skill basmasına (exploit) yol açıyordu.

---

## 2. Kök Neden Analizi

1. `CGObjPC::OnTradeReq(CMsg* pMsg)` (`0x5154E0`) fonksiyonu, paketten hedef ID'yi (`dwTargetID`) okumadan ve hedef geçerliliği, mesafe veya karakter durumu kontrollerini yapmadan **en başta** `this->vf426()` çağrısı yapıyordu (orijinal ikili dosyada `0x00515578` adresindeki 2 baytlık sanal çağrı).
2. `CGObjPC::vf426()` (`0x4EBE20`, `GObjPC.cpp:8072`) doğrudan `CGObjChar::StopActions(0)` çağırır.
3. `CGObjChar::StopActions(0)` (`GObjChar.cpp:833`) ise hareket ve otomatik navigasyonla birlikte `m_SkillBlock.Stop(0)` çalıştırarak aktif skill durumunu sıfırlar.
4. Sonuç olarak geçersiz bir exchange isteği (ör. kendi karakterine veya menzil dışındaki birine atılan `0x7081` paketi) bile `m_SkillBlock.Stop(0)` tetikleyerek skill iptaline izin veriyordu.
5. Aynı koşulsuz `this->vf426()` çağrısı `OnTradeConfirmReq` (`0x7082`) ve `OnTradeExchangeReq` (`0x7083`) işleyicilerinin başında da bulunuyordu.

---

## 3. Uygulanan Çözüm

`SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp` içinde şu düzenlemeler yapıldı:

1. **`CGObjPC::OnTradeReq`:**
   - Fonksiyon başındaki koşulsuz `this->vf426()` çağrısı kaldırıldı.
   - Tüm hedef (`pTarget && pTarget->IsPC()`, `dwTargetID != m_dwGameID`), durum (`CanStartTrade()`) ve mesafe (`TRADE_MAX_DISTANCE`) kontrollerinden sonra `IsCasting()` kontrolü eklendi; karakter cast durumundaysa `TRADE_ERROR_CANNOT` ile reddedilir.
   - `this->vf426()` çağrısı yalnızca `GetSingleton_CTradeMgr()->OpenTradeSession(this, dwTargetID, &dwTradeID) == 1` döndüğünde (yani trade oturumu gerçekten açıldığında) çalıştırılacak şekilde taşındı.
2. **`CGObjPC::OnTradeConfirmReq` ve `CGObjPC::OnTradeExchangeReq`:**
   - Başlarındaki koşulsuz `this->vf426()` çağrıları kaldırılarak yalnızca `ConfirmTrade(this) == 1` ve `Exchange(this) == 1` sonuçlarında çağrılacak şekilde sınırlandırıldı.

---

## 4. Doğrulama

- **Derleme:** `.\build.cmd FAST=1 gameserver` komutu ile `GObjPC_MsgHandler.cpp` ve `SR_GameServer.exe` (2/2 adım) hatasız derlendi ve linklendi.
- **Canlı Test Kontrol Listesi:**
  - PvP sırasında skill basarken kendisine veya başka bir oyuncuya exchange isteği gönderildiğinde skill kilidinin/animasyonunun sıfırlanmadığının doğrulanması.
  - Geçerli bir trade oturumu açıldığında yürüyüş ve otomatik saldırının normal şekilde durduğunun doğrulanması.

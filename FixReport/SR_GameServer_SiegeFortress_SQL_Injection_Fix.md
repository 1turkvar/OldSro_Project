# SR_GameServer — Kale Tanıtım (`_SiegeFortress.Introduction`) SQL Injection Düzeltmesi

**Tarih:** 2026-12-12  
**Modül:** `SR_GameServer`  
**İlgili Dosya:** `SilkroadOnline/Server/SR_GameServer/SiegeFortressCommon.cpp`  
**Orijinal Referans / Hata Kaydı:** `BUG(GS-2091)` (`0x0061E462` — `CSiegeFortress::BuildQuery`)

---

## 1. Sorun Özeti

Kale sahibi lonca lideri kale tanıtım yazısını (`_SiegeFortress.Introduction`) güncellerken (`0xB05E` alt türü 26 / `Sub62FA80`), istemciden gelen metin `SR_GameServer` tarafından SQL sorgusuna kaçış (escape) yapılmadan doğrudan yerleştiriliyordu. Metin içinde tek tırnak (`'`) bulunması SQL sorgusunu bozuyor veya kötü niyetli SQL enjeksiyonuna olanak tanıyordu.

---

## 2. Kök Neden Analizi

1. `CSiegeFortressMgr::Sub62FA80` (`SiegeFortressMgr.cpp:2386`) yalnızca metin uzunluğunun `0x78` (120) karakteri aşmadığını doğrular.
2. `CSiegeFortress::BuildQuery` (`SiegeFortressCommon.cpp:1162-1173`, `QUERY_SIEGE_MODIFY_GUILD_INTRODUCTION`) önbellekteki `m_str.c_str()` değerini doğrudan `"UPDATE _SiegeFortress SET Introduction = '%s' WHERE FortressID = %d AND GuildID = %d"` sorgusuna yazar.

---

## 3. Uygulanan Çözüm

`SilkroadOnline/Server/SR_GameServer/SiegeFortressCommon.cpp` içinde `QUERY_SIEGE_MODIFY_GUILD_INTRODUCTION` dalında sorgu oluşturulmadan önce `m_str` içindeki her tek tırnak (`'`) karakteri SQL standardına uygun olarak iki tek tırnağa (`''`) dönüştürüldü:

- `strEscaped` geçici `std::string` tamponuna `'` -> `''` şeklinde kopyalandı.
- `StringCchPrintfA` çağrısına `m_str.c_str()` yerine `strEscaped.c_str()` verildi (maksimum 120 karakterlik girdi kaçış sonrası en fazla 240 bayt olur ve `SIEGE_QUERY_SIZE = 0xC00` tamponuna güvenle sığar).
- Bu sayede hem SQL Injection engellendi hem de oyuncuların yazdığı kesme işaretleri (`'`) boşluğa çevrilmeden veritabanında korundu.

---

## 4. Doğrulama

- **Derleme:** `.\build.cmd FAST=1 gameserver` komutu ile `SiegeFortressCommon.cpp` ve `SR_GameServer.exe` (2/2 adım) hatasız derlendi ve linklendi.
- **Canlı Test Kontrol Listesi:**
  - Kale tanıtım yazısında tek tırnak (`'`) içeren metin kaydedildiğinde SQL hatası oluşmadığının ve metnin veritabanına doğru yazıldığının doğrulanması.
  - `' , Tax = 0 --` gibi SQL enjeksiyonu denemelerinin düz metin olarak saklandığının ve sorguyu kırmadığının doğrulanması.

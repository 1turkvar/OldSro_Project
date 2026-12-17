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

### `CSiegeFortress::BuildQuery`

[Kaynak dosya](../SilkroadOnline/Server/SR_GameServer/SiegeFortressCommon.cpp#L1122)

```cpp
BOOL CSiegeFortress::BuildQuery(int nKind, __int64 nValue, CGObjPC* pPC, std::string* pstrQuery)
{
    char szQuery[SIEGE_QUERY_SIZE];
    HRESULT hr;
    DWORD dwFortressID;
    DWORD dwCharID;

    if (!m_pRecord)
        BSAssertFail();
    switch (nKind)
    {
    case QUERY_SIEGE_TAX_RATIO:
        hr = StringCchPrintfA(szQuery, SIEGE_QUERY_SIZE,
                              "{?=CALL _UpdateSiegeFortressTaxRatio(%d,%d)}", GetFortressID(),
                              (int)(short)nValue);
        break;
    case QUERY_SIEGE_TAX_ACCUMULATE:
        hr = StringCchPrintfA(szQuery, SIEGE_QUERY_SIZE,
                              "UPDATE _SiegeFortress SET Tax = %I64d WHERE FortressID = %d",
                              nValue, GetFortressID());
        break;
    case QUERY_SIEGE_TAX_COLLECT:
        dwCharID = pPC->GetCharID();
        dwFortressID = GetFortressID();
        hr = StringCchPrintfA(szQuery, SIEGE_QUERY_SIZE,
                              "{?=CALL _SiegeFortressTaxCollect(%d,%d,%I64d)}", dwFortressID,
                              dwCharID, nValue);
        break;
    case QUERY_SIEGE_HIRED_NPC:
        dwFortressID = GetFortressID();
        dwCharID = pPC->GetCharID();
        hr = StringCchPrintfA(szQuery, SIEGE_QUERY_SIZE,
                              "{?=CALL _SiegeFortressHireNPC(%d,%d,%d,%d,%d)}", dwCharID,
                              dwFortressID, (int)(BYTE)nValue, 30000, 3000);
        break;
    case QUERY_SIEGE_TEMPORAL_OWNER:
        hr = StringCchPrintfA(szQuery, SIEGE_QUERY_SIZE,
                              "UPDATE _SiegeFortress SET TempGuildID = %d WHERE FortressID = %d",
                              (DWORD)nValue, GetFortressID());
        break;
    case QUERY_SIEGE_MODIFY_GUILD_INTRODUCTION:
    {
        DWORD dwGuildID = GetGuildID();
        dwFortressID = GetFortressID();
        // BUG(GS-2091): the cached introduction (the client's text) goes into the statement as
        // it is; a quote in it ends the string literal. Fixed by doubling single quotes.
        std::string strEscaped;
        strEscaped.reserve(m_str.size());
        for (size_t i = 0; i < m_str.size(); ++i)
        {
            if (m_str[i] == '\'')
                strEscaped.append("''", 2);
            else
                strEscaped.push_back(m_str[i]);
        }
        hr = StringCchPrintfA(szQuery, SIEGE_QUERY_SIZE,
                              "UPDATE _SiegeFortress SET Introduction = '%s' WHERE FortressID = "
                              "%d AND GuildID = %d",
                              strEscaped.c_str(), dwFortressID, dwGuildID);
        break;
    }
    case QUERY_SIEGE_6:
        dwCharID = pPC->GetCharID();
        hr = StringCchPrintfA(szQuery, SIEGE_QUERY_SIZE,
                              "{?=CALL _SiegeFortressEngageBlessBuff(%d,%d,%d)}", GetFortressID(),
                              (DWORD)nValue, dwCharID);
        break;
    case QUERY_SIEGE_7:
    {
        // Without a record the count is 0xFF (GetFortressID asserts it again).
        BYTE byCount = m_pRecord ? m_pRecord->CreatedDungeonCount : 0xFF;
        hr = StringCchPrintfA(szQuery, SIEGE_QUERY_SIZE,
                              "UPDATE _SiegeFortress SET CreatedDungeonCount = %d, "
                              "CreatedDungeonTime = GETDATE() WHERE FortressID = %d",
                              (int)byCount, GetFortressID());
        break;
    }
    case QUERY_SIEGE_8:
        dwCharID = pPC->GetCharID();
        hr = StringCchPrintfA(szQuery, SIEGE_QUERY_SIZE,
                              "{?=CALL _SiegeFortressEntryDungeon(%d,%d)}", GetFortressID(),
                              dwCharID);
        break;
    case QUERY_SIEGE_9:
        hr = StringCchPrintfA(szQuery, SIEGE_QUERY_SIZE,
                              "UPDATE _SiegeFortress SET CreatedDungeonCount = 0 WHERE "
                              "FortressID = %d",
                              GetFortressID());
        break;
    default:
        BSAssertFail();
        return 0;
    }
    return SiegeQuery_Finish(hr, szQuery, pstrQuery);
}
```

---

## 4. Doğrulama

- **Derleme:** `.\build.cmd FAST=1 gameserver` komutu ile `SiegeFortressCommon.cpp` ve `SR_GameServer.exe` (2/2 adım) hatasız derlendi ve linklendi.
- **Canlı Test Kontrol Listesi:**
  - Kale tanıtım yazısında tek tırnak (`'`) içeren metin kaydedildiğinde SQL hatası oluşmadığının ve metnin veritabanına doğru yazıldığının doğrulanması.
  - `' , Tax = 0 --` gibi SQL enjeksiyonu denemelerinin düz metin olarak saklandığının ve sorguyu kırmadığının doğrulanması.

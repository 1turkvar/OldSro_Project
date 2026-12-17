# Grab Pet bazı eşyaları yeniden seçmiyor

**Etkilenen akış** — Grab Pet otomatik toplama. Kaynak ve v188 decompile bulgusu doğrulandı. Kullanıcının canlı olayında ilk ret kodu bilinmiyor.

## Belirti

- Pet bir eşyayı yerde bırakıp diğerlerini toplamaya devam edebilir.
- Pet bir isteğin sonucunu beklerken diğer eşyalara da yönelmeyebilir.
- Eşya menzil veya filtre yüzünden hiç aday olmadığında istemci toplama isteği göndermez.

## Birincil hata

İstemci `0x70C5` paketini `DWORD petGid`, `BYTE 8`, `DWORD itemGid` sırasıyla gönderir. Gönderimden sonra eşyanın `dwFlags` alanında `0x2`, petin `dwField163B4` alanında `0x1` işaretlenir. Sunucu ret yanıtı `0xB0C5` için veri sırası `BYTE 2`, `BYTE 8`, `WORD error`, `DWORD petGid`, `DWORD itemGid` şeklindedir. [İstemci gönderimi](../../SilkroadOnline/Client/client/Objects/CDropItemManager.cpp) · [Sunucu yanıtı](../../SilkroadOnline/Server/SR_GameServer/AIState_PICKITEM.cpp)

Hatalı çağrı, `WORD` değerini `BYTE`'a daraltır.

```cpp
g_DropItemManager.HandlePickupResult(dwCosId, (BYTE)wError, dwItemGid);
```

`0x1899 → 0x99`, `0x189C → 0x9C`, `0x18B4 → 0xB4` ve `0x18B5 → 0xB5`. Sonuç işleyici, petin bitini temizler ve sadece `1`, `2`, `3` değerlerinde eşya kaydını siler. Eşyanın `0x2` biti kaldığında `dwFlags & 0x6` kontrolü onu sürekli eler. `UpdateItemTimers` yalnız `0x4` işaretli yeniden deneme kilidini azaltır. `0x304D` sahiplik kaldırma bildirimi mevcut kaydı günceller ve `0x2` bitini tek başına kaldırmaz. [Yanıt ayrıştırıcısı](../../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp) · [Aday ve süre kontrolleri](../../SilkroadOnline/Client/client/Objects/CDropItemManager.cpp)

Gönderim ve aday taramasındaki eski kod parçaları birlikte okunduğunda kilidin neden kaldığı görülür.

```cpp
DropItemMap::iterator itItem = m_mapDropItems.find(dwGid);
if (itItem != m_mapDropItems.end())
    itItem->second->dwFlags |= 0x2;
pCos->dwField163B4 |= 0x1;
```

```cpp
if (dwFlags & 0x6)
    continue;
```

| İlk ret | Kaynakta görülen durum |
|---|---|
| `0x1899` | Petten eşyaya hareket kontrolü engel bulur. |
| `0x189C` | Örneğin takipteki pet hareket ederken AI toplama komutunu geri çevirir. |
| `0x18B4` | Eşyanın yönlendirildiği pet deposunda yer bulunamaz. |
| `0x18B5` | Grup paylaşımı uygulanmayan yolda sahibin envanterinde yer bulunamaz. |

Kod yolları [hareket ve sahiplik kontrolü](../../SilkroadOnline/Server/SR_GameServer/GObjChar.cpp), [pet komutu](../../SilkroadOnline/Server/SR_GameServer/GObjCOS.cpp) ve [depo işlemi](../../SilkroadOnline/Server/SR_GameServer/GObjCOS_Pet.cpp) içinde doğrulandı.

## İkincil kilitlenme

Sunucu AI'ı `SetTarget` dönüşünü denetlemez. Yaklaşma boyunca `m_dwDuration` sıfırdır ve AI süre denetimi sıfırı süre sınırı yok olarak yorumlar. Hedefe ilerlenemezse ve başka bir AI olayı araya girmezse sunucu sonuç üretmeyebilir. İstemcide `dwField163B4 & 1` bekleme biti için de süre sınırı yoktur. [Pet AI](../../SilkroadOnline/Server/SR_GameServer/AIState_PICKITEM.cpp) · [AI süre kontrolü](../../SilkroadOnline/Server/SR_GameServer/AIState.cpp) · [İstemci bekleme kontrolü](../../SilkroadOnline/Client/client/Objects/CDropItemManager.cpp)

```cpp
int CAIState::Update()
{
    DWORD dwDuration = m_dwDuration;
    if (dwDuration && g_dwAITick - m_dwStartTime > dwDuration)
        return -1;
    return 0;
}
```

## Canlı ayırıcı test

1. Macro Av kapalıyken düz zeminde pet dururken iki uygun eşya düşür. Pet ve eşya GID'lerini kaydet.
2. Pet takipte hareket ederken ve ardından eşya engel kenarındayken aynı kontrolü yap. Ret gelirse `WORD` hata ve eşyanın `0x2` bitini kaydet.
3. Pet çantası doluyken normal ekipman düşür. İlk reddi kaydet. Yerdeki eşya dururken çantada yer aç ve aynı GID'ye tekrar istek gönderilip gönderilmediğine bak.
4. Pet takılı kalırsa `0x70C5` sonrası `0xB0C5` veya `0xB034` gelip gelmediğini ve yaklaşma konumunun ilerleyip ilerlemediğini kaydet.

İstemci petin sunucu konumundan üç boyutta 500 dünya biriminin altını tarar. Altın, ekipman, diğer eşya ve sahiplik filtreleri aday seçiminden önce uygulanır. Macro Av karakterin kendi toplamasını kullanır. Bu kontroller ilk isteğin çıkmadığı vakaları açıklayabilir. [Grab Pet adayları](../../SilkroadOnline/Client/client/Objects/CDropItemManager.cpp) · [Macro toplaması](../../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp)

Derleme ve kontrollü senaryo sonuçları [çözüm raporunda](../../FixReport/2026-12-12_Grab_Pet_Toplama_Duzeltmesi.md) kayıtlıdır.

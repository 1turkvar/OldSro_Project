# Mağaza sekmesi kimlik sorgusu

[DB_Report bölüm 4](../DB_Report/README.md) kapsamında 14 Aralık 2026 tarihinde yalnızca yerel SRO_VT_SHARD.dbo._FindRefShopTab değiştirildi. ACCOUNT ve LOG için değişiklik gerekmedi. Mağaza kayıtlarına yazılmadı.

## Hata ve çözüm

Eski yordamın 7. satırındaki `TabID` nedeniyle `MALL_CONSUME_SPECIAL` çağrısı SQL 207 verdi. Yerel _RefShopTab tablosunda ana kimlik ID, arama alanı CodeName128. 227 kodun tamamı benzersiz ve tek ülkeye ait. Ülke ve grup koduyla 227 sekme gruba bağlandı. Ülke ve sekme koduyla eşleşmeyen ürün satırı sayısı 0.

[SQL kaynağı](../SilkroadOnline/Server/ShopTab/FindRefShopTab.sql) mevcut varchar(129) girdisini ve int dönüşünü korur. Yönetim işlemleri kapalı sekmeleri de arayabildiği için Service süzülmedi. Ülke parametresi bulunmadığından aynı kodla iki kayıt varsa seçim yapılmaz.

```sql
SELECT @tab_id = CASE WHEN COUNT_BIG(*) = 1 AND MIN(ID) > 0 THEN MIN(ID) ELSE 0 END
FROM dbo._RefShopTab
WHERE CodeName128 = @ShopCodeName;
RETURN @tab_id;
```

## Doğrulama

[Kurucu](../SilkroadOnline/Server/ShopTab/Install.ps1) sürüm kontrolü sonrası ALTER uygular. İlk çalıştırmada tüm işlem geri alındı. İkinci çalıştırmada eski tanım yerel `build/ShopTab-8f1efbc39fc341fe86f4ef98be273121/_FindRefShopTab.sql` dosyasına kaydedildi ve başarılı testlerden sonra değişiklik kalıcılaştırıldı. Geri dönüş için yedekteki CREATE PROCEDURE başlığını ALTER PROCEDURE dbo._FindRefShopTab olarak uyarlamak gerekir. Geri dönüş eski 207 hatasını da geri getirir.

| Senaryo | Gözlenen |
|---|---|
| [Yeni SQL bağlantısı](../SilkroadOnline/Server/ShopTab/Verify.sql) | 213 açık ve 14 kapalı sekmenin 227/227 kimliği doğru |
| MALL_CONSUME_SPECIAL | 2397 |
| NULL, boşluk, bulunamayan kod | 0 |
| Geçici şema, iki ülkede aynı kod, sıfır ve negatif kimlik | 0 |
| 129 karakterlik kod | Beklenen 3 |
| Bağımlılıklar | ID ve CodeName128 doğrulandı. Geçici test şeması kalmadı. |

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/ShopTab/Install.ps1
sqlcmd -S . -E -C -b -d SRO_VT_SHARD -i SilkroadOnline/Server/ShopTab/Verify.sql
```

İlk komut test sonunda geri alır. Kalıcı geçiş için ilk komuta `-Apply` eklenir. SQL dışında çalışma zamanı kodu değişmedi. Canlı oyun testi yapılmadı.

## Ayrı kalan yönetim işlemleri

- _InsertRefShop sekme sorgusunu on kez çağırıyor. Yazma kısmında eski TabID_1–10 ve NPCID alanlarını bekliyor. Güncel yapıda _RefMappingShopWithTab ve _RefMappingShopGroup ilişkileri incelenmeli.
- _InsertRefShopGoods değişkenlerinde @tab_ID ve @tab_id ayrımı var. Eski AssocTabID ve ItemToSell yerine güncel tablo RefTabCodeName, RefPackageItemCodeName ve SlotIndex kullanıyor. Fiyat ve paket eşlemesi doğrulanmadan yazma işlemi denenmedi.
- Raporda sıradaki _InsertQuotation, _RefShop.NPCID bekliyor. _ItemQuotation stok ve oran alanları da eski yordamdan farklı. Bu düzeltme yalnız sekme sorgusunu kapsıyor.

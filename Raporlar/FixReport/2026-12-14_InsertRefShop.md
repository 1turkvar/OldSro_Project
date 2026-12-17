# Mağaza tanımı · SQL 8101

14 Aralık 2026 · [DB_Report bağlama sırası](../DB_Report/Baglama.md) · Yalnız SRO_VT_SHARD.dbo._InsertRefShop değiştirildi. ACCOUNT ve LOG değişmedi.

[SQL kodu](../SilkroadOnline/Server/RefShop/Insert.sql) · [Kurucu](../SilkroadOnline/Server/RefShop/Install.ps1) · [Testler](../SilkroadOnline/Server/RefShop/Verify.sql)

## Hata ve düzeltme

Özgün yordamın 73. satırında SQL 8101, ardından bağımlılık çözümlemesinde 2020 tekrarlandı. Eski INSERT, 17 değeri sütun belirtmeden _RefShop tablosuna gönderiyordu. Tabloda ID otomatik üretiliyor ve 11 yazılabilir sütun bulunuyor. UPDATE de eski NPCID, ShopType, TabID_1–10 ve metin alanlarını kullanıyordu.

[RefDataShop.cpp](../SilkroadOnline/Server/ServerCommon/RefDataShop.cpp) satır 737–824 mağaza, NPC grubu ve bağlantıları okur. Satır 137 ve 1037–1112 sekme grubunun tüm sekmelerini mağazaya, mağazayı da NPC grubuna ekler. Etkin erişim ve eşya kuralları mağazaya bağlıdır.

```sql
INSERT dbo._RefShop(Service,Country,CodeName128,
    Param1,Param1_Desc128,Param2,Param2_Desc128,Param3,Param3_Desc128,Param4,Param4_Desc128)
VALUES(1,@country,@ShopCodeName,-1,'xxx',-1,'xxx',-1,'xxx',-1,'xxx');
```

- SQL kimliği üretir. IDENTITY_INSERT açılmaz. Mevcut mağaza kimliği ve Param1–4 değerleri korunur. Ülke yeni mağazada sekmelerden, mevcut mağazada kendi kaydından alınır.
- 17 parametrenin sırası ve türleri korundu. StrID_Shop, ShopType, StrID_Greeting ve StrID_Farewell için güncel hedef sütun yok. Bu girdiler uyumluluk için kabul edilir ve saklanmaz.
- NPC için önce mevcut bağlantı, yeni mağazada tekil etkin grup kullanılır. Uygun grup yoksa çakışma kontrolüyle GROUP_ önekli grup oluşturulur. SILKMALL_ girdisi MALL_ mağazalarında GROUP_MALL ile eşlenir. Mevcut mağazayı başka bir NPC'ye taşımaya çalışan çağrı reddedilir.
- Bir sekme kodu **gruptaki tüm etkin sekmeleri** bağlar. Grup bir kez eklenir. Eski çağrının 10 sekme sınırına karşın 12 sekmeli mağazalar mevcut. Bu nedenle verilmeyen gruplar silinmez. Kapatmada mağaza ve bağlantıları pasifleştirilir. Yeniden açmada belirtilen gruplar etkinleştirilir. Birden çok etkin NPC grubu veya etkin erişim/eşya kuralı varsa kapatma reddedilir.
- Hata SQL istisnasıyla iletilir. Dış işlem yazılabilir durumda olduğunda yordam geri alma noktasına döner. İşlem sürdürülemez durumdaysa dış işlemi çağıran geri almalıdır.

## Testler

Yerel SHARD içinde geçici şemada kopyalar kullanıldı. İlk deneme geri alındı. Yordam kurulduktan sonra yeni bağlantıda testler ve bağımlılık denetimi tekrar geçti.

| Kontrol | Gözlenen |
|---|---|
| 75 etkin mağazanın 125 NPC ve sekme grubu birleşimi | Dört kopyada çift yönlü EXCEPT ve satır sayısı farkı yok |
| Yeni mağaza, tekrar, aynı gruptan birden fazla sekme | Tek mağaza ve tek grup bağı, kimlik ve özel parametre korundu |
| Silk Mall, kapatma, yeniden açma | GROUP_MALL doğrulandı. Test mağazasının bağlantıları tekrar etkinleşti |
| Geçersiz NPC, geçersiz sekme, ortak mağazayı kapatma, yanlış NPC, etkin erişim kuralı | Beş işlem reddedildi |
| Son eşleme yazımında zorlanan SQL 547 | Yeni mağaza, grup ve ara bağlantı geri alındı. Dış işlem açık ve yazılabilir kaldı |
| Kalıcı kurulum sonrası | 17 parametre, 9 tablo bağımlılığı, çözülemeyen etkin eşleme 0, geçici şema 0 |

| Önce ve sonra | Satır | IDENT_CURRENT | CHECKSUM_AGG |
|---|---:|---:|---:|
| _RefShop | 89 | 2642 | 297556424 |
| _RefShopGroup | 110 | 2828 | 1740288739 |
| _RefMappingShopGroup | 109 | — | -2061535689 |
| _RefMappingShopWithTab | 105 | — | -436846440 |

Kontrol toplamları kriptografik kanıt değildir. Asıl mağaza tablolarına test satırı eklenmedi. C++ değişmedi. Harici yönetim aracı, eşzamanlı iki yazıcı ve canlı oyun denenmedi. _InsertRefShopGoods ve _InsertRefShopTab ayrı yordamlardır, bu değişiklik onları kapsamaz.

## Tekrar ve geri dönüş

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/RefShop/Install.ps1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File SilkroadOnline/Server/RefShop/Install.ps1 -Apply
```

İlk komut denemeyi geri alır. İkinci komut sürüm kontrolü yapar ve değişikliği kalıcılaştırır. Özgün tanım yerel `build/RefShop-84db854106704254bdea7b019b0b8d52/_InsertRefShop.sql` altında. Geri dönüşte özgün başlığı ALTER PROCEDURE dbo._InsertRefShop olarak değiştirmek gerekir. Eski sürüm SQL 8101 hatasını da geri getirir.

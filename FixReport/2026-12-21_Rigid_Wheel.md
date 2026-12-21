# Rigid Wheel uyarlaması · 21 Aralık 2026

[Karşılaştırma ve Ghidra kaynakları](../Raporlar/AnalizRaporu/2026-12-20_Rigid_Wheel.md) · [D7 başlangıç kaydı](2026-12-20_D7_Wheel.md)

## Uygulanan değişiklikler

1. [Ortak sözleşme](../SilkroadOnline/Wheel.h), [klasik simya](../SilkroadOnline/Client/client/Windows/CIFAlchemyReinforce.cpp), [taş sekmesi](../SilkroadOnline/Client/client/Windows/CIFAlchemyEnchantMagic.cpp), [simya yöneticisi](../SilkroadOnline/Client/client/Gameplay/CAlchemyMgrReinforce.cpp) ve [gönderici](../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp) Wheel için yerel tür 8 ve 0x7151 üzerinde 02 19 02 hedef/taş kullanıyor. [Hazırlama](../SilkroadOnline/Server/SR_GameServer/Enchant_SocketStoneInserter.cpp), [zamanlayıcı ve iptal](../SilkroadOnline/Server/SR_GameServer/GObjPC_2.cpp), [çalıştırma](../SilkroadOnline/Server/SR_GameServer/Enchant_Reinforce.cpp) ve [taş denetimi](../SilkroadOnline/Server/SR_GameServer/Enchant_EnchantAvatarItem.cpp) birlikte güncellendi. İşlem ve malzeme uyuşmalı. Aktif işlem üzerine ikinci Wheel başlatılamaz.
2. [Yanıt okuyucu](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp) 0xB151 tamamlanma gövdesinde başarıdan sonra 0 standart, 1 toplu, 2 tek satır okuyor. 2 için WORD uzunluk, MATTR kodu, iki DWORD değer, yuva ve eşya geliyor. Eski doğrudan yuva biçimi de okunuyor. Pen tek satırın eski ve yeni değerini aynı çıksa da gönderir. Ekranda teknik MATTR adı kullanılır. Yerel ret kodu 0x5474. Rigid'de yalnız düşük bayt 0x74 doğrulandı. Eski istemci yeni yanıtı okuyamayabileceğinden iki uç birlikte güncellenmeli.
3. [Üretici](../SilkroadOnline/Server/SR_GameServer/WheelEnchant.inl) ilk Fate çekilişinde normal satır sayısını alt sınır alır. Tür ve değerler yenilenir. Kapasite yetmezse işlem reddedilir. Sonraki Fate sayıyı düşürebilir. Fortune sayıyı, Pen seçilen satırın türünü korur. [Kurallar](../SilkroadOnline/Server/SR_GameServer/WheelRules.h) ve [SR_Config](../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Config/WheelStore.h) Normal için 12 alan ekler. Eski 97 alan sırasını korur. NormalMax ve Normal yoksa Star başlangıç değerleri kullanılır. İlk başarılı ayar kaydında ayrı satırlar yazılır.
4. **Kayıt sınırı.** Mevcut 0x574C etiketleri ve koruma satırları korunuyor. [Çevrimdışı deneme](../tools/Wheel/TestRigidLayout.cpp) 62. bit işaretini, dokuz özel alanı ve 11 normal satır + dört korumayı bellekte sınar. SQL'de ilk satırı etiketli tek eşyada ID64 32, dokuz satır bulundu. Kopyasında etiket kaldırma ve geri ekleme birebir sonuç verdi. Canlı dönüşüm uygulanmadı. Eski biçimde dört koruma varsa en çok sekiz normal satır sığar. Dönüşüm öncesi güçlendirme, depo, Exchange, Item Linking, yeniden giriş ve geri alma uçtan uca doğrulanmalı. Rapora göre Degree eşitliği ve Fortune/Pen işaret şartı korundu. Rigid'in gerçek ağırlıkları ve işaretsiz eşya davranışı kesinleşmedi. Tam 1:1 eşitlik doğrulanmadı.
5. [SQL işlemi](../SilkroadOnline/Server/SR_GameServer/WheelTransaction.h) ve [asenkron iş](../SilkroadOnline/Server/SR_GameServer/WheelJob.inl) ayrı hedef kaydı ve tüketim yerine tek işlem kullanır. SQL önce iki yuvayı, sahipliği, seri ve referansları, stok ve eski mavi satırları doğrular. Birden fazla taşta Data bir azalır. Son taşta _STRG_DEL_ITEM_NoTX sonucu 1 olmalı. Hata halinde işlem geri alınır. Oyun nesneleri DB iş parçacığına taşınmaz. Başarı sonrası JID, karakter, oturum, eşya ve stok kontrol edilir. Belirsiz sonuçta yeniden yükleme için bağlantı kapatılır. Başarısız kuyruk gönderiminde havuza dönmüş iş tekrar serbest bırakılmaz. Aynı eski stokla ikinci yazma engellenir. Yeni durumu okuyan bağımsız istek için kalıcı işlem kimliği yoktur.

## Test kaydı

| Kontrol | Sonuç |
|---|---|
| [Test.cpp](../tools/Wheel/Test.cpp) | 162 ekipman senaryosu geçti. İlk Fate 7 → en az 7, sonraki zorlanmış çekiliş 2, taşan kapasite ret. İki STR üzerinde Pen 4 → 4 ve 4 → 5 geçti. Star/Moon/Sun için 100.000'er çekilişte üst sınıra 487/98/99 kez ulaşıldı. Bunlar yerel örneklem. |
| [TestEditor.cpp](../tools/Wheel/TestEditor.cpp) | 109 alan, geçersiz toplam ve sınır, eşzamanlı değişiklik, yeniden okuma ve yedekten geri alma geçti. |
| [TestTransaction.cpp](../tools/Wheel/TestTransaction.cpp) | Üretim sorgusuyla SQL Server üzerinde geçici tablolar ve taklit silme prosedürü. Stok 2 → 1, tekrar, eski hedef, silme hatası, son taş ve tekrar sırasıyla 1/0/0/0/1/0. Hatalı silmede iki kayıt geri geldi. Gerçek prosedürün gövdesi incelendi, canlı envanterde çağrılmadı. |
| Salt okunur SQL | Fate 85, Fortune 99 ve Pen 92 görüldü. Test oyuncu stoğu tüketmedi. |
| Derleme | `build.cmd FAST=1 client gameserver smc_srconfig` çıkış 0. NetProcessInInterface.cpp içinde mevcut _i64tow C4996 uyarısı. git diff --check geçti. |

### BinOut SHA-256

Üç çıktı ve karşılık gelen PDB dosyaları build/fast/bin ile eşleşti.

| Dosya | SHA-256 |
|---|---|
| Client_Bin/sro_client.exe | 0CA2BBF450E82E7FF4D6971DC645D588E43C5FD43F9DA60B9EE8D2EE367D4FEF |
| Server_Bin/SR_GameServer.exe | 13EC490BBA9F5067F2A946752E778269B4A596CEECE792BAA5AFBC6FB61DC75A |
| SMC_Bin/SMPlugins/SR_Config.dll | C81F843FCDBDB83A77515C6B63CBCA36FBA5AD8609D7DA69E634C2E762F76574 |
| Server_Bin/Wheel.cfg değişmedi | A217DD67EB3D83FCFDCA58BEB73FAD2AA96BBA9828171D870715A2FF3EA01FE5 |

**Canlı test yapılmadı.** İki simya arayüzünde standart taş, iptal, geçersiz hedef, ilk ve sonraki Fate, Fortune ve Pen bildirimleri denenmeli. Son taş ve çoklu stok sonrası SQL ve envanter karşılaştırılmalı. Sunucu bağlantısı kesilirse çift tüketim ve tekrar giriş kontrol edilmeli.

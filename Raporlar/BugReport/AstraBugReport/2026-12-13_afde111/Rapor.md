# OldSro yeniden inceleme · 13 Aralık 2026

Git tabanı `afde111`. İlk iş olarak geçmişte dump üreten harp kaydını ve Mastery işlem bütünlüğünü kontrol edin. Aynı sürümde AgentServer mesaj sahipliği ile Gori yanıt sırası için kontrollü testler çalıştırın.

## Kapsam ve doğrulama

[Modül sayımı](Moduller.csv) 25 grupta 4.043 dosya ve 876.749 satır içeriyor. [Dosya listesi](Dosyalar.csv) etiket bulunan veya `f6a6e4b` sonrasında değişen 400 dosyayı gösterir. 19 dosyada değişiklik var. 886 adet `BUG(...)` geçişi bulundu. Eski yorumlar ve tekrarlanan etiketler bu sayıya dahil. Bu sayıdan açık hata adedi çıkarılamaz.

Git’in izlediği Common, ShareCode, JMX_CommonServers, JMX_Library, JMX_ServerFramework ve SilkroadOnline içindeki 2.239 H, 1.787 CPP, 16 INL ve 1 INC dosyası sayıldı. Satır sayısı dosya içeriği satırlara bölünerek, BUG sütunu satır başına kapanan etiket eşleşmeleri sayılarak üretildi. Degisen sütunu ilgili yoldaki dosya sayısını gösterir. Arşiv kopyaları kapsam dışında. Gori SQL akışı ayrıca incelendi. Manuel inceleme aşağıdaki akışlarla sınırlı.

## Yüksek öncelik

**B01 · İstemci kaynak yükleme çöküşü — önceki dump ile doğrulanmış.** 19:31:41 kaydında `res\item\europe\weapon\harp_15_f.bsr` açılamadı. Hata işleyicisi dump üretmek amacıyla sıfır adresine yazıyor. Önceki arşiv kontrolünde aynı klasördeki `harp_15.bsr` okunmuştu. İki modelin eşdeğerliği bilinmiyor. İstenen yolu oluşturan eşya kaydını güncel Media ve Data arşivleriyle eşleştirin. Eksik modelde kontrollü görsel hata, geçerli modelde giyme, çıkarma ve bölge geçişi sınanmalı. [Önceki inceleme](../../../knowledge/client-audit.md) · [Yükleme](../../../SilkroadOnline/Client/client/Resources/ResourceMgr.cpp#L299) · [Assert](../../../SilkroadOnline/Client/client/Core/client.cpp#L75)

**B02 · GameServer Mastery — kuyruk reddinde kısmi güncelleme.** OnMasteryReq, RaiseMastery sonucuna göre bildirim yapıyor. RaiseMastery seviyeyi yazıp değişiklik işaretlerini temizliyor, oranları güncelliyor ve yedeklemeyi çağırıyor. Ardından GameDBJob_Post başarısız olursa hata dönüyor. SP düşümü daha sonra yapılıyor. Bu dalda önceki seviyeyi veya oranları geri yükleyen işlem yok. Kalıcı SQL etkisi bilinmiyor. Yeni seviyeyi geçici hesaplayıp iş kabulü ile kalıcı sonuç arasındaki sahipliği netleştirin. Ret ve asenkron hata testlerinde seviye, SP ve oranlar eski değerlerinde kalmalı. Başarıda tek artış ve tek kesinti olmalı. Yeniden girişte SQL ile karşılaştırın. [Giriş](../../../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L5357) · [Güncelleme](../../../SilkroadOnline/Server/SR_GameServer/ZoeZoeRnd.cpp#L7849) · [Kuyruk](../../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L6184)

**B03 · İstemci Mastery — eksik yerel kayıt.** Artış ve iade işleyicileri HasMastery başarısızlığında assert çağırıp devam edebiliyor. FindMastery eksik kayıtta NULL döndürüyor. İki dal da sonucu doğrudan kullanıyor. Tek arama yapın. Eksikse yerel yazmayı durdurup beceri listesini yeniden eşitleyin. İki yanıtta da mevcut, eksik ve yeniden yüklenen listeyle kontrol edin. [Kayıtlar](../../../SilkroadOnline/Client/client/Network/CNetProcessIn.cpp#L101) · [Artış](../../../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L4353) · [İade](../../../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L4413) · [Arama](../../../SilkroadOnline/Client/client/Entity/SPlayerSkillLists.cpp#L113)

**B04 · AgentServer AS-006 — mesaj sahipliği riski.** Genel yönlendirmede ServerBody_SendMsg başarılı gönderimden sonra mesajı bırakıyor. DispatchProtected dönüşte mesajı kontrol edip yeniden bırakıyor. Çıkış yönlendirmesi doğrudan SendMsg kullanıyor. Gerçek başvuru sayısı çalışırken ölçülmeli. Gönderim katmanındaki ek başvuruları doğrulayıp alım döngüsünün sahipliğini tek noktada tutun. Başarı, rota yokluğu ve gönderim hatasında tahsis ve bırakma dengesini ölçün. [Yönlendirme](../../../JMX_CommonServers/AgentServer/AgentMainProcess.cpp#L415) · [Gönderim](../../../JMX_ServerFramework/ServerFramework/ServerBody.cpp#L296) · [Alım](../../../JMX_ServerFramework/ServerFramework/ServerProcess.cpp#L138)

**B05 · Ortak eşya veri yükleyicisi SM-082 — bilinmeyen etiket.** Fabrika tanımadığı türde NULL döndürüyor. ParseDataStreams iki assert sonrasında aynı işaretçiden Parse çağırıyor. Assert geri dönerse geçersiz erişim oluşur. Kaynak kayıt kimliğini ve etiketini raporlayarak satırı kontrollü reddedin. Geçerli, bilinmeyen ve ikinci etiketi hatalı satırlarda kısmi kayıt kalmadığını kontrol edin. [Çağıran](../../../SilkroadOnline/Server/ServerCommon/RefDataObj.cpp#L533) · [Fabrika](../../../SilkroadOnline/Server/ServerCommon/RefDataObj.cpp#L558) · [Kullanım](../../../SilkroadOnline/Server/ServerCommon/RefDataObj.cpp#L592)

## Orta öncelik

**B06 · Gori — gecikmiş yanıt adayı.** Pencere kapanıp açılınca Reset çalışıyor. Aynı pencere yeni bir istek beklerken eski işlemin sonucu ulaşırsa Answer etkin pencerenin pending bilgisini kontrol edip seçimi sıfırlayabilir. Choices yuva ve kaynak kontrol ediyor, işlem sonucu ise tek baytlık başarı bilgisinden ibaret. Sunucuda karakter ve oyun kimliği kontrolü var. Aynı oturumda iki pencere açılışını ayıran bir kimlik görülmedi. Önce gecikmeli yanıtla kapatıp açmayı sınayın. Gerekirse pencere ömründen bağımsız tek bekleyen işlem tutun. [Pencere](../../../SilkroadOnline/Client/client/Windows/CIFGori.cpp#L192) · [Yanıt](../../../SilkroadOnline/Client/client/Network/CNetProcessSecond.cpp#L420) · [Reset](../../../SilkroadOnline/Client/client/Windows/CIFGori.cpp#L401) · [Oturum](../../../SilkroadOnline/Server/SR_GameServer/AsyncQuery_MutatedItem.cpp#L190)

**B07 · Gori — SQL sonrası teslimatın doğrulanması.** İstemci ve GameServer istek yolları ekipmanda 13, kuponda 15 bayt kullanıyor. SQL işlemi tamamlandıktan sonra OnItemMutated kaynak kaydını, yığın sayısını ve hedef yuvayı tekrar kontrol ediyor. Uygulama başarısız olursa QUERY_FAILED üzerinden bağlantı kapanıyor. Bu sırada SQL tamamlanmış olabilir. Kayıp veya çift ödül gözlenmedi. Test veritabanında commit sonrası nesne oluşturma hatası ve bağlantı kesilmesi uygulayın. Yeniden girişte eşya kimliği, miktar, altın ve ödeme kaydını karşılaştırın. Sonucu belirsiz işi tekrar çalıştırmadan önce kalıcı kaydı sorgulayın. [Gönderim](../../../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp#L1010) · [Alım](../../../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L3630) · [SQL](../../../tools/Gori/Install.sql#L120) · [Teslim](../../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L1235) · [Hata](../../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L6328)

**B08 · SMC — yarım iletinin ömrü.** Yeni başlık önceki m_pMassive değerini değiştiriyor. Devam dalı boş durum denetimi yapmıyor. Sunucu tarafındaki mevcut temizleme düzenini örnek alın. Normal tamamlanma, kesinti ve yeniden başlatmada elde kalan nesne sayısı sıfır olmalı. [SMC](../../../JMX_CommonServers/Tools/ServiceManager/SMC/SMProcess.cpp#L190) · [Ortak uygulama](../../../JMX_ServerFramework/ServerFramework/ServerProcessMain.cpp#L748)

**B09 · GameServer GS-1033 — harita yükleme hatasında bellek kaybı.** Yeni MAP_DATA_ENTRY, dosya sonu hatasında henüz haritaya eklenmediği için MapData_Clear bu nesneye ulaşamaz. Aynı bölge tekrar geldiğinde MapData_Insert de sahipliği almadan döner. Başarılı eklemeye kadar geçici sahip kullanın. Hatalı dosya sonu ve yinelenen bölgeyle 100 yükleme sonrası nesne sayısını karşılaştırın. [Ayırma](../../../SilkroadOnline/Server/SR_GameServer/AINavDataManager.cpp#L224) · [Ekleme](../../../SilkroadOnline/Server/SR_GameServer/AINavDataManager.cpp#L25) · [Yıkıcı](../../../SilkroadOnline/Server/SR_GameServer/AINavDataManager.h#L66)

**B10 · GlobalManager GM-026 — başlatma hatasında üç liste.** LoadSecurityDescriptions üç listeyi baştan ayırıyor. Sorgu hatasında sahiplik CertData_BuildPrivilegedIPMaps işlevine devredilmeden dönüyor. Her listeyi satırlarıyla birlikte temizleyen geçici sahip kullanın. Üç sorguyu sırayla başarısız kılıp her denemede açık nesne sayısını ve başarılı yeniden başlatmayı kontrol edin. [Yükleyici](../../../JMX_CommonServers/GlobalManager/GlobalManager.cpp#L224) · [Çağıran](../../../JMX_CommonServers/GlobalManager/GlobalManager.cpp#L349)

## Düşük öncelik ve bakım

- **B11 · FWAPP-016.** DeleteService hata dalında servis ve yönetici tanıtıcıları açık kalıyor. Başarı da hata yoluyla aynı ServiceMessage dönüşünü kullanıyor. Tanıtıcıları ortak çıkışta kapatın. Başarı kodu değiştirilmeden önce komut satırı çağıranının beklediği değeri sınayın. [Servis kaldırma](../../../JMX_ServerFramework/ServerFramework/NTService.cpp#L218)
- **B12 · MachineManager.** PerfCounter_Add başarılı eklemede de false dönüyor. Başlık bunu belgeliyor, mevcut çağıran dönüş değerini kullanmıyor. Aynı indeks yeniden verilirse insert sonucunun yok sayılması yeni nesneyi sahipsiz bırakabilir. Tekrarlı eklemeyi tahsis öncesinde karşılayın. Açma, aynı indeksi iki kez ekleme, örnek alma ve kapatmayı birlikte sınayın. [Sayaç](../../../JMX_CommonServers/MachineManager/PerfCounter.cpp#L40) · [Çağıran](../../../JMX_CommonServers/MachineManager/MachineManager.cpp#L55)

## Takip listesinin yeniden değerlendirilmesi

[ToDoList](../../../ToDoList.md) içindeki yedi satıra ilişkin güncel sonuçlar aşağıdadır. Durum değişiklikleri kabul testi sonrasında işlenmeli.

| Kayıt | Kaynakta gözlenen durum |
|---|---|
| Old Exchange | Tam takas sonrasında iki tarafın SQL sahipliği için canlı doğrulama bekliyor. |
| BSNET-002 | [Okuma](../../../JMX_Library/BSNet/Msg.h#L119) hata fırlatıyor. [Ortak döngü](../../../JMX_ServerFramework/ServerFramework/ServerProcess.cpp#L130) istisnayı karşılıyor. Diğer derleme ve dağıtım yollarında kabul testi gerekli. |
| AS-001 / AS-006 | [Tamamlanan ileti](../../../JMX_ServerFramework/ServerFramework/ServerProcessMain.cpp#L775) dağıtılmadan önce haritadan çıkıyor ve finally içinde bırakılıyor. AS-001 eski açıklaması bu akışla uyuşmuyor. AS-006 için B04 geçerli. |
| Karakter lobisi | [Bilinmeyen eylem](../../../SilkroadOnline/Server/SR_ShardManager/MainProcessUser.cpp#L451) assert sonrasında doğrudan dönüyor. Normal hata bildirimini doğrulayın. |
| GS-1390 | [RaiseMastery](../../../SilkroadOnline/Server/SR_GameServer/ZoeZoeRnd.cpp#L7782) yalnız tek seviyeyi kabul ediyor. Eski çoklu artış gerekçesi güncelliğini yitirmiş. B02 ayrı bir hata yolu. |
| İstemci Mastery | B03 iki işleyicide de sürüyor. |
| GS-771 / GS-772 | [Magic Stone](../../../SilkroadOnline/Server/SR_GameServer/Enchant_EnchantAvatarItem.cpp#L503) güncel sayıyı alıyor, sıfırı denetliyor ve seçimden özellik sayısını çıkarıyor. Ayrı [Attribute Stone](../../../SilkroadOnline/Server/SR_GameServer/Enchant_EnchantAvatarItem.cpp#L327) yolunda toplamın pozitifliğini test verisiyle doğrulayın. |

## Regresyon kontrolü

A01, A02, A05 için `4405091`, A03 için `7519dd4`, kalanlar için `f6a6e4b` ile güncel Git tabanı karşılaştırıldı. Bu commit’lerdeki 22 kaynak dosyasının içerikleri aynı. Dolaylı bağımlılıklar bu karşılaştırmanın dışında.

[Mevcut test betiği](../../../FixReport/2026-12-13_Astra_A04_A06_A15_test.py) VC++ 2005 SP1 ortamında sıfır çıkış koduyla tamamlandı. Faturalama 54, kaydırıcılar 408 kontrol geçti. İzleme tanıtıcıları 80 → 80, süreç tanıtıcıları 117 → 117 ve GDI 0 → 0 ölçüldü. PDH 100 çevrim geçti. A06, A07, A08, A13, A15 ve efekt kontrolleri de geçti. B01–B12 için bu turdaki kanıt kaynak incelemesi ve önceki dump kaydıdır. Yeni canlı oturum veya SQL hata testi yapılmadı.

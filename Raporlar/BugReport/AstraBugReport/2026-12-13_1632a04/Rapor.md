# B01–B12 sonrası açık bulgular · 13 Aralık 2026

**İlk iş C01 ve C02.** GlobalManager’da normal süre sonu işlemi ve başarısız mesaj aktarımı ortak servis kararlılığını etkiliyor. Ardından C03–C07 ile yapılandırma ve eksik referans kaynaklı durma risklerini ele alın. Depo miktarını C08 kapsamında iki onay yolunda birlikte düzeltin.

[Öncelik listesi](Oncelikler.csv) · [Modül sayımı](Moduller.csv) · [Dosya envanteri](Dosyalar.csv)

## Kapsam ve kanıt

Git tabanı `1632a04`. Altı kaynak kökünde `b0b2286` ile fark yok. [Önceki inceleme](../2026-12-13_afde111/Rapor.md), [çözüm listesi](../../../ToDoList.md) ve [B01–B12 düzeltmeleri](../../../FixReport/2026-12-13_Astra_B01_B12.md) karşılaştırıldı. Kapatılan A ve B kayıtları ile önceki düzeltmelerin canlı test bekleyen kısımları yeniden sayılmadı. Aynı modülde farklı kök nedenler ayrı değerlendirildi.

Common, ShareCode, JMX_CommonServers, JMX_Library, JMX_ServerFramework ve SilkroadOnline altında Git’in izlediği CPP, H, INL ve INC dosyaları tarandı. 25 grupta 4.043 dosya, 876.941 satır ve aynı satırda kapanan 880 `BUG(...)` eşleşmesi var. CSV’de B01_B12 sütunu ilgili commit’in değiştirdiği 27 kaynak dosyasını gösterir. Dosya düzeyinde 1 değişti, 0 değişmedi anlamındadır. Etiket sayısı eski yorumları ve tekrarları da içerir.

**18 bulgu grubunun 7’si P1, 6’sı P2, 5’i P3.** Sıralama beklenen etki, koşulun olağan akışta oluşabilmesi ve kod kanıtına dayanır. Elle inceleme aşağıda bağlantıları verilen yollarla sınırlı. Bulgular kaynak düzeyinde doğrulandı. Koşulların kurulu sistemde gerçekleşme sıklığı bilinmiyor. Kabul testleri sonraki düzeltmeler için öneridir.

## Çevrimdışı kontrol

- [B01–B12 betiği](../../../FixReport/2026-12-13_Astra_B01_B12_test.py) ve [A04 ile A06–A15 betiği](../../../FixReport/2026-12-13_Astra_A04_A06_A15_test.py) proje ortamında yeniden çalıştı, ikisi de çıkış kodu 0 verdi. A01–A03 ve A05 bu turda yeniden sınanmadı.
- Yeni bulgular için uygulama derlemesi, veritabanı işlemi veya canlı deneme yapılmadı. Önceki testlerin başarısı aşağıdaki yeni koşulları kapsamıyor.

## P1 · Servis ve istemci kararlılığı

### C01 · GlobalManager · Aktarım hatasında aynı mesaj iki kez bırakılıyor

Ticari kullanıcı yenileme işi mesajı relay işlevine devrediyor. Hedef yokken, iş ayrılamadığında veya gönderim başarısız olduğunda yardımcı zaten giriş mesajını bırakıyor. Çağıran false dönüşünde aynı nesneyi tekrar bırakıyor. Mesaj havuzunun tutarlılığı riskte.

**Öneri** — Sahipliği çağrıda devret. Çağıranda yalnızca hatayı kaydet. GlobalManagerSlave aynı sözleşmeye uyuyor.

**Kabul testi** — Başarı ve üç hata dalında giriş mesajı için tam bir bırakma say. Ayrı relay nesnesini ve iş havuzunu bağımsız izle.

`GM-009` · [GlobalManagerJobs.cpp L284](../../../JMX_CommonServers/GlobalManager/GlobalManagerJobs.cpp#L284) · [GlobalManagerJobs.cpp L293](../../../JMX_CommonServers/GlobalManager/GlobalManagerJobs.cpp#L293) · [ServerProcess.cpp L592](../../../JMX_ServerFramework/ServerFramework/ServerProcess.cpp#L592) · [ServerProcess.cpp L607](../../../JMX_ServerFramework/ServerFramework/ServerProcess.cpp#L607) · [ServerProcess.cpp L627](../../../JMX_ServerFramework/ServerFramework/ServerProcess.cpp#L627) · [ServerProcess.cpp L635](../../../JMX_ServerFramework/ServerFramework/ServerProcess.cpp#L635) · [GlobalManagerSlave.cpp L532](../../../JMX_CommonServers/GlobalManager/GlobalManagerSlave.cpp#L532)

### C02 · GlobalManager · Süresi biten ceza silindikten sonra geçersiz iterator ilerletiliyor

Periyodik Tick, aktif ve süresi dolmuş kaydı bildirimden sonra siliyor. itErased yalnızca it kopyası. Döngü sonundaki ++it silinen düğümü kullanıyor. Sonraki kayıtların işlenmesi güvenilir değil.

**Öneri** — Silmeden önce sonraki konuma ilerle. Silinmeyen dallarda da tam bir kez ilerle ve Release çağrısını koru.

**Kabul testi** — Ardışık iki bitmiş, bir devam eden ve bir başlayacak kayıtla iki tur çalıştır. Bitişler birer kez bildirilmeli, ikinci turda tekrar olmamalı.

`GM-015` · [GlobalManagerMainProcess.cpp L870](../../../JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.cpp#L870) · [PunishmentMgr.cpp L274](../../../JMX_CommonServers/GlobalManager/PunishmentMgr.cpp#L274) · [PunishmentMgr.cpp L287](../../../JMX_CommonServers/GlobalManager/PunishmentMgr.cpp#L287)

### C03 · GatewayServer · Kayıtsız shard için kullanıcı sayısı yazılıyor

Sayaç güncellemesinde haritada bulunamayan shard için NULL seçiliyor ve w557 alanına yazılıyor. Yapılandırma ile güncelleme listesi ayrışırsa servis durabilir. Canlı listelerin ayrıştığı doğrulanmadı.

**Öneri** — Eksik ve boş kayıtları atla, shard kimliğini sınırlı sıklıkta kaydet. Eksik kaydı sayaç verisinden oluşturma.

**Kabul testi** — Bilinen, eksik ve bilinen üç kayıtla iki geçerli sayacın da güncellendiğini kontrol et.

`GW-001` · [GatewayMainProcess.cpp L125](../../../JMX_CommonServers/GatewayServer/GatewayMainProcess.cpp#L125) · [GatewayMainProcess.cpp L350](../../../JMX_CommonServers/GatewayServer/GatewayMainProcess.cpp#L350) · [GatewayMainProcess.cpp L360](../../../JMX_CommonServers/GatewayServer/GatewayMainProcess.cpp#L360)

### C04 · GlobalManager · Sıfır kapasitede doluluk hesabı tanımsız

Yönetim ayarı wMaxUser alanını w548 içine yazıyor. Durum işi çevrimdışı shard için de 100 × kullanıcı / kapasite hesaplıyor. Sıfır payda kontrolü yok. Mevcut kapasite değerleri incelenmedi.

**Öneri** — Sıfırın operasyonel anlamını belirle. Hesap öncesi geçersiz kapasiteyi ayır ve durumu kaydet. BYTE dönüşümünden önce raporlama aralığını doğrula.

**Kabul testi** — Kapasite sıfırda bölüm yapılmamalı. 50/100 ve 100/100 için 50 ve 100 korunmalı. Aşım politikasını ayrıca test et.

`GM-010` · [ServiceManagerControl.cpp L529](../../../JMX_CommonServers/GlobalManager/ServiceManagerControl.cpp#L529) · [GlobalManagerJobs.cpp L337](../../../JMX_CommonServers/GlobalManager/GlobalManagerJobs.cpp#L337) · [GlobalManagerJobs.cpp L346](../../../JMX_CommonServers/GlobalManager/GlobalManagerJobs.cpp#L346)

### C05 · GameServer · Parti bulunamadığında dünya girişinde üye listesi okunuyor

CWicket::Init önce CollectMembers ardından EnterMembers çağırıyor. Mod 4 içinde FindParty başarısız olunca NULL dönüyor. Üye dolaşımı sonucu denetlemiyor. Parti kaydının kaybolduğu bir giriş yarım kalabilir.

**Öneri** — Mod 4 için eksik partiyi geçerli boş listeden ayır. Üyeleri taşımadan ilgili giriş işini iptal et ve çağıranın ayırdığı kaynakları geri ver.

**Kabul testi** — Geçerli parti, eksik parti ve yeniden giriş için taşıma ve bilet sayılarını karşılaştır. İptalde hiçbir üye taşınmamalı.

`GS-2311` · [BoxOffice.cpp L59](../../../SilkroadOnline/Server/SR_GameServer/BoxOffice.cpp#L59) · [BoxOffice.cpp L242](../../../SilkroadOnline/Server/SR_GameServer/BoxOffice.cpp#L242) · [Party.cpp L578](../../../SilkroadOnline/Server/SR_GameServer/Party.cpp#L578)

### C06 · GameServer · İki arena modu eksik dünya veya NPC kaydıyla devam ediyor

Point ve Flag başlatıcıları eksik referansı bildiriyor. BSAssertFail geri dönebiliyor. Devamında dünya alanları veya NPC vektörü okunuyor. Flag dalındaki NPC hata kaydı da dünya adını doğrudan DWORD olarak alıyor.

**Öneri** — Dünya ve NPC listesini ortak ön kontrolden geçir. Hata durumunda arenayı aktif etmeden işlemi sonlandır. Günlüğe dünya kimliği ve varsa güvenli ad metni yaz.

**Kabul testi** — İki modda dünya eksik, liste eksik, boş ve geçerli listeyi ayrı dene. Eksik veride kısmi doğum veya aktif maç kalmamalı.

`GS-3393 ve Flag` · [BattleArenaInfo.cpp L238](../../../SilkroadOnline/Server/SR_GameServer/BattleArenaInfo.cpp#L238) · [BattleArenaInfoPoint.cpp L311](../../../SilkroadOnline/Server/SR_GameServer/BattleArenaInfoPoint.cpp#L311) · [BattleArenaInfoPoint.cpp L328](../../../SilkroadOnline/Server/SR_GameServer/BattleArenaInfoPoint.cpp#L328) · [BattleArenaInfoFlag.cpp L293](../../../SilkroadOnline/Server/SR_GameServer/BattleArenaInfoFlag.cpp#L293) · [BattleArenaInfoFlag.cpp L309](../../../SilkroadOnline/Server/SR_GameServer/BattleArenaInfoFlag.cpp#L309) · [BSDebug.cpp L353](../../../JMX_Library/BSLib/BSDebug.cpp#L353) · [BSDebug.cpp L369](../../../JMX_Library/BSLib/BSDebug.cpp#L369)

### C07 · Client · Mağaza tablolarında eksik paket ve grup bağlantıları denetlenmiyor

İki arama da NULL dönebiliyor. Yedi ayrıştırıcı paket sonucunu doğrudan okuyor. Stok miktarında grup da aynı durumda. Fiyat yükleyicisindeki sonraki kontrol Parse içindeki erişimi korumuyor. B01 dosya yükleme günlüğü satırlar arası ilişkiyi doğrulamıyor.

**Öneri** — Satır başarısını anahtardan ayrı taşı. Hatalı kaydı indekslere ekleme, geçici nesneyi bırak. Dosya, satır, aranan anahtar ve beklenen tabloyu kaydet. Zorunlu tablo hatasında yüklemeyi kontrollü durdur.

**Kabul testi** — Bir eksik grup ve bir eksik paket içeren deneme tablolarıyla günlük ve indeksleri kontrol et. Sağlam veride fiyat, stok ve ödül değerleri aynı kalmalı.

`CL-SHOP-NULLDEREF` · [CGlobalDataManager.cpp L969](../../../SilkroadOnline/Client/client/Core/CGlobalDataManager.cpp#L969) · [CGlobalDataManager.cpp L1054](../../../SilkroadOnline/Client/client/Core/CGlobalDataManager.cpp#L1054) · [CGlobalDataManager.cpp L2690](../../../SilkroadOnline/Client/client/Core/CGlobalDataManager.cpp#L2690) · [CGlobalDataManager.cpp L2911](../../../SilkroadOnline/Client/client/Core/CGlobalDataManager.cpp#L2911) · [CShopItemStockQuantity.cpp L26](../../../SilkroadOnline/Client/client/Data/CShopItemStockQuantity.cpp#L26) · [CShopItemStockQuantity.cpp L30](../../../SilkroadOnline/Client/client/Data/CShopItemStockQuantity.cpp#L30) · [CShopItemStockPeriod.cpp L71](../../../SilkroadOnline/Client/client/Data/CShopItemStockPeriod.cpp#L71) · [CRefPricePolicyOfItem.cpp L38](../../../SilkroadOnline/Client/client/Data/CRefPricePolicyOfItem.cpp#L38) · [CRefConditionToSellPackageItem.cpp L26](../../../SilkroadOnline/Client/client/Data/CRefConditionToSellPackageItem.cpp#L26) · [CRefRewardPolicyToSellPackageItem.cpp L32](../../../SilkroadOnline/Client/client/Data/CRefRewardPolicyToSellPackageItem.cpp#L32) · [CRefRewardPolicyToSellScrapItem.cpp L27](../../../SilkroadOnline/Client/client/Data/CRefRewardPolicyToSellScrapItem.cpp#L27) · [CRefScrapOfPackageItemData.cpp L29](../../../SilkroadOnline/Client/client/Data/CRefScrapOfPackageItemData.cpp#L29)

## P2 · İşlem doğruluğu ve kaynak kullanımı

### C08 · Client · Depo miktarı yanlış kaynak yuvadan hesaplanıyor

Kişisel ve lonca deposundan çekişte sayfa ve yuva kaydediliyor. İki onay yolunda MovedQuantity ana çantanın aynı yerel indeksinden çağrılıyor. İlk DEPOSIT2 dalı ise hesaplanan sonucu atıyor. Bu durum özellikle özel parşömen miktarını etkileyebilir. Sunucuda eşya kaybı doğrulanmadı.

**Öneri** — Onayda gerçek kaynak alanı, sayfa, yuva ve eşya kimliğini yeniden doğrula. Boş veya değişmiş yuvada iptal et. İki diyalogda aynı miktar işlevinin sonucunu kullan.

**Kabul testi** — İkinci sayfada çantadan farklı türde nesne, özel parşömen, normal yığın ve onay öncesi değişen yuva ile iki depo türünü karşılaştır.

`CL-2133` · [CIFInventory.cpp L194](../../../SilkroadOnline/Client/client/Windows/CIFInventory.cpp#L194) · [CIFInventory.cpp L629](../../../SilkroadOnline/Client/client/Windows/CIFInventory.cpp#L629) · [CIFInventory.cpp L1684](../../../SilkroadOnline/Client/client/Windows/CIFInventory.cpp#L1684) · [CIFInventory.cpp L1696](../../../SilkroadOnline/Client/client/Windows/CIFInventory.cpp#L1696) · [CIFInventory.cpp L1773](../../../SilkroadOnline/Client/client/Windows/CIFInventory.cpp#L1773) · [CIFInventory.cpp L1783](../../../SilkroadOnline/Client/client/Windows/CIFInventory.cpp#L1783)

### C09 · GlobalManager · Silk sorgusu hatadan sonra beklemeden yinelenebiliyor

Etkin iş parçacığı her turda süreyi kontrol ediyor. 300000 ms eşiği aşıldıktan sonra iki SQL hata çıkışı da son zaman damgasını güncellemiyor. Bağlantı sorunu boyunca sorgu ve günlük yükü artabilir.

**Öneri** — İlk yükleme durumu ile sonraki deneme zamanını ayır. Üst sınırı olan artan bekleme uygula. Hata anında son satın alma numarasını ilerletme.

**Kabul testi** — Sahte saatle ilk ve sonraki sorguyu ayrı ayrı başarısız kıl. Bekleme süresince ek çağrı olmamalı. Düzelince aynı noktadan devam etmeli.

`GM-025` · [GlobalManagerSlave.cpp L183](../../../JMX_CommonServers/GlobalManager/GlobalManagerSlave.cpp#L183) · [GlobalManagerSlave.cpp L480](../../../JMX_CommonServers/GlobalManager/GlobalManagerSlave.cpp#L480) · [GlobalManagerSlave.cpp L499](../../../JMX_CommonServers/GlobalManager/GlobalManagerSlave.cpp#L499) · [GlobalManagerSlave.cpp L515](../../../JMX_CommonServers/GlobalManager/GlobalManagerSlave.cpp#L515) · [GlobalManagerSlave.cpp L531](../../../JMX_CommonServers/GlobalManager/GlobalManagerSlave.cpp#L531)

### C10 · ShardManager · Yönlendirilen yanıtın yerel referansı bırakılmıyor

OnMsg_B11C yeni mesaj ayırıp gönderiyor. Aynı dosyadaki yardımcı gönderimden sonra yerel referansı bırakıyor. NetEngine oturum bulunmadığında çağıranın referansına dokunmadan çıkıyor. Tekrarda havuz kullanımı artabilir.

**Öneri** — Mevcut gönder ve bırak yardımcısını kullan. Gönderim referansıyla çağıranın sahipliğini ayrı takip et.

**Kabul testi** — Başarı, kapanmış oturum ve anlık hata serilerinde gönderim kuyruğu boşalınca havuz sayacı başlangıca dönmeli.

`SM-433` · [MainProcessServer.cpp L43](../../../SilkroadOnline/Server/SR_ShardManager/MainProcessServer.cpp#L43) · [MainProcessServer.cpp L791](../../../SilkroadOnline/Server/SR_ShardManager/MainProcessServer.cpp#L791) · [NetEngine.cpp L536](../../../JMX_Library/BSNet/NetEngine.cpp#L536)

### C11 · GameServer · Trigger eylem parametreleri temizlenirken nesneler kayboluyor

LoadParams new ile kopya ayırıyor. Normal Clear ve bozuk satır yolunda yalnızca map temizleniyor. Yinelenen anahtarda insert sonucu yok sayılıyor. A07 kapsamındaki Condition temizliği Action sınıfına uygulanmamış.

**Öneri** — Action için tek sahipli temizleme kullan. Başarısız eklemede yeni kopyayı bırak, ilk değeri koru. Hata çıkışında yalnızca bu nesnenin sahip olduğu kopyaları sil.

**Kabul testi** — Normal, yinelenen anahtar ve ortada boş satırla art arda yükle ve temizle. Canlı parametre sayısı başlangıca dönmeli.

`GS-2331` · [GameTriggerAction.cpp L48](../../../SilkroadOnline/Server/SR_GameServer/GameTriggerAction.cpp#L48) · [GameTriggerAction.cpp L60](../../../SilkroadOnline/Server/SR_GameServer/GameTriggerAction.cpp#L60) · [GameTriggerAction.cpp L908](../../../SilkroadOnline/Server/SR_GameServer/GameTriggerAction.cpp#L908) · [GameTriggerAction.cpp L917](../../../SilkroadOnline/Server/SR_GameServer/GameTriggerAction.cpp#L917) · [GameTriggerAction.cpp L924](../../../SilkroadOnline/Server/SR_GameServer/GameTriggerAction.cpp#L924) · [GameTriggerCondition.cpp L26](../../../SilkroadOnline/Server/SR_GameServer/GameTriggerCondition.cpp#L26)

### C12 · ShardManager · Akademi buff sorgusu hatasında yanlış tabloyla temizlik yapılıyor

Üyeler ve buff kayıtları ayrı tablolardan okunuyor. Buff seçimi başarısızsa pBuffs listesi pMemberTable ile temizleniyor. Etki, hata çıkışında kısmi kayıt kalmasına bağlı. Böyle bir dönüş canlıda gözlenmedi.

**Öneri** — Listeyi onu üreten pBuffTable ile eşleştir. Seçim hatası ile gerçekten boş sonucu ayır.

**Kabul testi** — Boş ve kısmen dolu hata dönüşlerini tablo taklidiyle dene. Üye tablosuna hiçbir buff kaydı iade edilmemeli.

`SM-309` · [AQDBLoaders.cpp L371](../../../SilkroadOnline/Server/SR_ShardManager/AQDBLoaders.cpp#L371) · [AQDBLoaders.cpp L377](../../../SilkroadOnline/Server/SR_ShardManager/AQDBLoaders.cpp#L377)

### C13 · SR_UserData · Referans yüklemede hata ve tekrar yollarında bellek kalıyor

Parse başarısız olduğunda satır nesnesi, yinelenen anahtarda kabul edilmeyen kopya ve indeks okuma hatalarında parser bırakılmıyor. Başarılı sondaki delete erken dönüşleri kapsamıyor.

**Öneri** — Parser nesnesini yerel değişken yap. Kayıt sahipliğini yalnızca başarılı insert ile devret. Kısmi yükü geri alma politikasını tanımla.

**Kabul testi** — Eksik indeks, okunamayan parça, bozuk satır ve aynı ID ile tekrarlı yükte nesne sayısı artmamalı.

`SMCUD-055` · [RefDataMgr.cpp L31](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/RefDataMgr.cpp#L31) · [RefDataMgr.cpp L38](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/RefDataMgr.cpp#L38) · [RefDataMgr.cpp L50](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/RefDataMgr.cpp#L50) · [RefDataMgr.cpp L56](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/RefDataMgr.cpp#L56) · [RefDataMgr.cpp L71](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/RefDataMgr.cpp#L71) · [RefDataMgr.cpp L82](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/RefDataMgr.cpp#L82)

## P3 · Yönetim, görünüm ve bakım

### C14 · ShardManager · Havuzdaki olay sorgusunda önceki açıklama korunabiliyor

ReleaseId ve ReadRequest sorgu metnini sıfırlıyor. BuildDescription ise m_strDesc üzerine ekliyor ve Execute bu metni yanıta yazıyor. Etki nesnenin yeniden kurulmadan kullanılmasına bağlı.

**Öneri** — Açıklamayı oluşturmanın başında temizle. Havuzdan dönüşte metin alanlarını birlikte sıfırla.

**Kabul testi** — Aynı nesnede iki farklı günlük türünü sırayla hazırla. İkinci açıklamada yalnızca ikinci tür yer almalı.

`SM-315` · [AQBase.h L134](../../../SilkroadOnline/Server/SR_ShardManager/AQBase.h#L134) · [AQBase.h L150](../../../SilkroadOnline/Server/SR_ShardManager/AQBase.h#L150) · [AQServerEvent.cpp L170](../../../SilkroadOnline/Server/SR_ShardManager/AQServerEvent.cpp#L170) · [AQServerEvent.cpp L181](../../../SilkroadOnline/Server/SR_ShardManager/AQServerEvent.cpp#L181) · [AQServerEvent.cpp L236](../../../SilkroadOnline/Server/SR_ShardManager/AQServerEvent.cpp#L236) · [AQServerEvent.cpp L254](../../../SilkroadOnline/Server/SR_ShardManager/AQServerEvent.cpp#L254)

### C15 · GameServer · Yakın hedef çizgileri ilk nesnede birleşiyor

Görüntüleme döngüsünde sayaç değişiyor ama itNear sabit. İlk hedef silinmişse sonraki geçerli hedefler de çizilmiyor. İncelenen üretici en fazla 10 ID ekliyor. Bu nedenle GS-1094 için 255 üstü kilitlenme bu akışta doğrulanmadı.

**Öneri** — begin ve end arasında tek iterator kullan. İlerlemeyi döngü başlığına koy.

**Kabul testi** — Üç farklı konumda üç çizgi, ilk ID geçersizken kalan iki çizgi, boş listede sıfır çizgi beklenir.

`GS-1093` · [DisplayWindow.cpp L1044](../../../SilkroadOnline/Server/SR_GameServer/DisplayWindow.cpp#L1044) · [DisplayWindow.cpp L1051](../../../SilkroadOnline/Server/SR_GameServer/DisplayWindow.cpp#L1051) · [AITactics.cpp L1315](../../../SilkroadOnline/Server/SR_GameServer/AITactics.cpp#L1315) · [AITactics.cpp L1328](../../../SilkroadOnline/Server/SR_GameServer/AITactics.cpp#L1328) · [AITactics.cpp L1373](../../../SilkroadOnline/Server/SR_GameServer/AITactics.cpp#L1373) · [AITactics.cpp L1649](../../../SilkroadOnline/Server/SR_GameServer/AITactics.cpp#L1649)

### C16 · SR_UserData · Pet listesinde durum metni ve deneyim hatalı görünebiliyor

szState döngü öncesi sıfırlanıyor. Durumun yalnızca ikinci biti açıksa önceki satırın metnine ekleme yapılıyor. Sekiz baytlık deneyim x86 long dönüşümünde daralıyor. Etki yönetim ekranındaki gösterimle sınırlı.

**Öneri** — Her satırı bağımsız biçimlendir. Tanımsız durum için açık karşılık kullan. Deneyimi __int64 ile uyumlu %I64d biçiminde göster.

**Kabul testi** — Satır sırasını değiştirince aynı pet için metin değişmemeli. 4294967297 değeri eksiksiz görünmeli.

`SMCUD-032 / 033` · [PetWindow.cpp L328](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/PetWindow.cpp#L328) · [PetWindow.cpp L337](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/PetWindow.cpp#L337) · [PetWindow.cpp L359](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/PetWindow.cpp#L359) · [PetWindow.cpp L366](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/PetWindow.cpp#L366) · [PetWindow.cpp L383](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/PetWindow.cpp#L383)

### C17 · SR_UserData · Irka göre seçenek grubu tüm etkin seçenekleri topluyor

Boş metnin aynı anda xxx olması bekleniyor. Döngü durmuyor ve seçenek adını karşılaştırmadan tüm etkin ID’leri ekliyor. Grup yükleme sırasında üretiliyor. GetMagicOptionGroup tüketicisi bu eklentide bulunmadı. Oyun sunucusundaki MagOpt düzeltmesinden bağımsız.

**Öneri** — Veri şemasında boş alan ve sonlandırıcı davranışını doğrula. Etkin seçenekleri adla indeksle ve yalnızca atananları ekle.

**Kabul testi** — Ayrık atamalı iki ırk ve bir pasif seçenekle kümeleri karşılaştır. Pasif veya diğer ırka özel ID görünmemeli.

`SMCUD-050` · [RefDataMgr.cpp L173](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/RefDataMgr.cpp#L173) · [RefDataMgr.cpp L232](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/RefDataMgr.cpp#L232) · [RefDataMgr.cpp L242](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/RefDataMgr.cpp#L242) · [RefDataMgr.cpp L259](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/RefDataMgr.cpp#L259) · [RefDataMgr.cpp L268](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/RefDataMgr.cpp#L268)

### C18 · Client · Destek talebinde uzunluk uyarısından sonra onay açılıyor

Metin, e-posta veya karakter adı sınırı aşılınca ShowInputError sonrası ShowRequestConfirmation çağrılıyor. Arayüzün bu sınıra hangi girdilerle ulaşabildiği ayrıca denenmeli.

**Öneri** — Diğer doğrulama dalları gibi hata gösterildikten sonra dön.

**Kabul testi** — Her alan için sınırda ve bir karakter üzerinde dene. Diğer kontroller geçerken yalnızca geçerli metin onay açmalı.

`CL-2192` · [CIFCASRequestHelp.cpp L270](../../../SilkroadOnline/Client/client/Windows/CIFCASRequestHelp.cpp#L270) · [CIFCASRequestHelp.cpp L273](../../../SilkroadOnline/Client/client/Windows/CIFCASRequestHelp.cpp#L273) · [CIFCASRequestHelp.cpp L279](../../../SilkroadOnline/Client/client/Windows/CIFCASRequestHelp.cpp#L279)

## Kalıcı iyileştirmeler

1. **P1** — Mesaj yardımcılarının sahipliği hangi dönüşlerde devraldığını başlık dosyasında belirtin. C01 ve C10 için aynı çevrimdışı testte tahsis ve bırakma sayılarını ayrı izleyin.
2. **P1** — Dağıtım öncesi shard kapasitesi, arena dünya ve NPC ilişkileri ile mağaza paket ve grup anahtarlarını denetleyin. Hataları dosya ve kayıt kimliğiyle tek listede gösterin.
3. **P2** — Havuz ve yükleyici testlerinde aynı nesneyi art arda kullanın. Başarıdan sonra hata, hatadan sonra başarı ve yinelenen anahtar yollarını ayrı ölçün. C09 için veritabanına bağlanmadan sahte saat kullanın.
4. **P3** — Bir etiket kapatılırken açıklamayı ve regresyon testini aynı değişiklikte güncelleyin. C15’teki üretici sınırı ve C16’daki ilk satırın zaten sıfırlanması, yorumların tek başına neden yeterli olmadığını gösteriyor.

# Sınıf ve fonksiyon bulguları

[Envanter ve yöntem](README.md) · 13 Aralık 2026

A numaraları bu incelemeye aittir. Parantezdeki kimlikler mevcut kaynak etiketleridir. Her bulgu, belirtilen koşul oluştuğunda kaynakta izlenebilen davranışı anlatır. Kabul testleri düzeltme sonrasında uygulanacak kontrollerdir.

## Yüksek öncelik

### A01 · Rastgele eşya üretimi kapasiteyi aşabiliyor

[GenerateMonsterDrops](../../SilkroadOnline/Server/ServerCommon/RefItemDrop.cpp#L570) mevcut listeyi ve nMax değerini [CRefDropData::AddRndItemDrops](../../SilkroadOnline/Server/ServerCommon/RefItemDrop.cpp#L646) işlevine geçiriyor. 656. satırdaki kontrol gruba girerken yapılıyor. Yeni nLeft daha sonra hesaplanıyor. İç döngü [listeye eklerken](../../SilkroadOnline/Server/ServerCommon/RefItemDrop.cpp#L754) kalan kapasiteye bakmıyor. Bir yer kaldığında iki başarılı seçim listeyi bir öğe fazla büyütür. Komşu [AddAssignedItemDrop](../../SilkroadOnline/Server/ServerCommon/RefItemDrop.cpp#L312) her öğeyi ayrı kontrol ediyor.

**Öneri.** Başlangıç boyutu sınırdaysa çıkın. Ardından istenen sayıyı kalan kapasiteyle sınırlayın ve üretim sırasında üst sınırı koruyun. Tüm üreticilerin aynı listeyi doldurduğunu hesaba katın.

**Kabul testi.** Kapasite 10, başlangıç boyutları 0, 9 ve 10, grup miktarı 2 olsun. İki uygun kayıtta son boyutlar sırasıyla 2, 10 ve 10 olmalı. Eklenmeyen kayıt için havuzdan nesne ayrılmamalı.

### A02 · Seçilebilir satırlar tükenince döngü devam ediyor (GS-3130)

[Yükleyici](../../SilkroadOnline/Server/ServerCommon/RefDataDrop.cpp#L576) alt ve üst miktarları ve grubun varlığını denetliyor. Tekrarsız seçimde miktarın uygun satır sayısına sığmasını denetlemiyor. [Çekilişte](../../SilkroadOnline/Server/ServerCommon/RefItemDrop.cpp#L685) b20 değeri 1 iken seçilen indeks listeden çıkarılıyor. nLeft yalnızca başarılı eklemede azalıyor. Son satır tüketildiğinde hâlâ istek varsa bir sonraki seçim boş listenin boyutuyla mod almaya çalışıyor. Nesne oluşturma aşamasındaki retler de aday tüketebiliyor.

**Öneri.** Tekrarsız grupların kapasitesini yüklemede doğrulayın. Çekilişte boş aday listesine ulaşınca tanımlı bir sonuçla çıkın. Sürekli reddedilen seçimler için olasılık dağılımını koruyan bir sonlandırma politikası belirleyin. Oranı sıfır olan satırın kesinlikle seçilemeyeceğini varsaymayın. Mevcut karşılaştırma sıfır çekilişini kabul edebiliyor.

**Kabul testi.** Boş grup, tek adayla iki istek, son adayın geçersiz referansı ve normal çoklu grup için sonlanma, benzersizlik ve kayıt sayısını ölçün.

### A03 · Kale sahibinin lonca kaydı eksikse boş işaretçi kullanılıyor (GS-2810)

[CGObjPC](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L2685) → [CSiegeFortressMgr::WriteGuildInfo](../../SilkroadOnline/Server/SR_GameServer/SiegeFortressMgr.cpp#L243) → [CSiegeFortress::WriteGuildInfo](../../SilkroadOnline/Server/SR_GameServer/SiegeFortressCommon.cpp#L236). Geçici veya kalıcı sahip kimliği doluyken [FindGuild](../../SilkroadOnline/Server/ServerCommon/GuildCommon.cpp#L406) eşleşme bulamazsa NULL döndürüyor. [GameServer sarmalayıcısı](../../SilkroadOnline/Server/SR_GameServer/Guild.h#L317) sonucu doğrudan iletiyor. GetName çağrısı sonraki pGuild denetiminden önce gerçekleşiyor.

**Öneri.** İsim okumasını geçerli kayıt dalına taşıyın. Eksik kayıt için paket alanları ve sayaçları tutarlı tutan bir geri dönüş tanımlayın. Geçici sahip önceliğini koruyun.

**Kabul testi.** Sahipsiz kale, geçerli sahip, eksik geçici sahip ve yeniden yüklenmiş lonca ile yazılan veriyi istemci okuyucusundan geçirin. Sonraki kale alanları doğru hizalanmalı.

### A04 · Faturalama metninin uzunluğu ayrı yazıldığı için işlem yarım kalıyor (GM-019)

[CBillingPacket::WriteString](../../JMX_CommonServers/GlobalManager/Billing/BaseBillingMgr.cpp#L98) iki aşırı yüklemede de uzunluğu 4095 eksi yazma konumuna kırpıyor. [Write](../../JMX_CommonServers/GlobalManager/Billing/BaseBillingMgr.cpp#L89) önce iki bayt uzunluk yazarak konumu ilerletiyor. Kırpılan metnin sonu 4097 oluyor. 4096 sınırında ikinci yazım istisna üretiyor. Kırpma dalına girmeyen, yalnızca bir bayt boşluk bırakan metin de sığmıyor.

**Öneri.** İki biçimi tek yardımcıda birleştirin. Geniş türde kalan alanı hesaplayın, iki baytlık öneki ayırın, reddetme veya kırpma kararını ilk yazımdan önce verin. Uzunluğu en son WORD türüne daraltın.

**Kabul testi.** Kalan alan 0, 1, 2 ve 6 bayt olduğunda boş ve dört baytlık metni deneyin. Başarısızlıkta konum ve paket boyutu korunmalı. Başarıda uzunluk yazılan metinle eşleşmeli.

## Orta öncelik

### A05 · Büyük eşya gruplarında indeksler çakışıyor

[AddRndItemDrops](../../SilkroadOnline/Server/ServerCommon/RefItemDrop.cpp#L682) satırları BYTE vektörüne aktarıyor. 256 numaralı indeks 0 oluyor. 257 satırda ilk satır iki kez temsil ediliyor ve son satıra erişilemiyor. Tekrarsız seçim de aynı satırı iki kez seçebiliyor. [Grup kopyası](../../SilkroadOnline/Server/ServerCommon/RefDataDrop.cpp#L441) vektör boyutunu koruyor. Kullanımdaki en büyük grubun boyutu bilinmiyor.

**Öneri ve test.** Yerel indeksleri size_t ile saklayın. Seçili konumu doğrudan silin. 255, 256 ve 257 satırlı gruplarda kontrollü indeks dizisiyle tüm satırların bire bir ulaşılabilir olduğunu ölçün.

### A06 · Üretim malzemesi reddinde ayrılan kayıt kayboluyor (GS-810)

[NewEntry](../../SilkroadOnline/Server/SR_GameServer/MakeStuff.cpp#L124) ham bellek ayırıyor. [ResolveMaterial::AddItem](../../SilkroadOnline/Server/SR_GameServer/MakeStuff.cpp#L310) tür denetiminden, [Compound::AddItem](../../SilkroadOnline/Server/SR_GameServer/MakeStuff.cpp#L519) tarif sırası ve malzeme denetimlerinden önce çağırıyor. Erken dönüşlerde kayıt AddEntry ile sahip listeye ulaşmıyor ve serbest bırakılmıyor.

**Öneri ve test.** Önce tüm kuralları doğrulayın. Ardından kaydı ayırın ve ekleme tamamlanana kadar yerel sahiplikle koruyun. Yanlış tür, ilk sırada malzeme, ikinci tarif ve geçerli tarif dizisinde ayrılan ve bırakılan kayıtların farkını ölçün.

### A07 · Üç tetikleyici koşulunda taban başlatıcı iki kez çalışıyor (GS-2712, GS-3413)

[MONSTER_KILL](../../SilkroadOnline/Server/SR_GameServer/GameTriggerCondition_2.cpp#L535), [MONSTER_RARITY_KILL ve MONSTER_LEVEL_KILL](../../SilkroadOnline/Server/SR_GameServer/GameTriggerCondition_2.cpp#L734) ilk Init sonucunu atıp aynı çağrıyı tekrar yapıyor. [LoadParams](../../SilkroadOnline/Server/SR_GameServer/GameTriggerCondition_2.cpp#L144) her seferinde new ile kopya oluşturuyor. [Tek anahtarlı harita](../../SilkroadOnline/Server/SR_GameServer/GameTriggerCondition_2.h#L31) ikinci eklemeyi reddedince yeni kopyanın sahibi kalmıyor. Hata dalında ham işaretçili haritayı clear ile boşaltmak da nesneleri serbest bırakmıyor.

**Öneri ve test.** Tabanı bir kez çağırın. Geçici parametrelerin sahipliğini başarılı eklemeyle devredin. Üç koşulu benzersiz, yinelenen ve eksik parametrelerle tekrar başlatıp kapatın. İlk hata doğru dönmeli ve etkin nesne sayısı başlangıca dönmeli.

### A08 · Kale yayınında hazırlanan ileti kayboluyor (SM-160)

[CSiegeFortressMgr::OnMsg_385F](../../SilkroadOnline/Server/SR_ShardManager/SiegeFortress.cpp#L71) içinde 7, 12 ve 13 dalları pRelay ayırıp dolduruyor, ardından [gelen iletiyi](../../SilkroadOnline/Server/SR_ShardManager/SiegeFortress.cpp#L136) yayımlıyor. pRelay ne devrediliyor ne bırakılıyor. Dal 8 hazırlanan iletiyi kullanıyor. İstemcide gözle görülür veri farkı doğrulanmadı.

**Öneri ve test.** Yayın yordamının sahiplik kuralını izleyerek tek bir çıkış iletisi kullanın. Alıcısız ve çok alıcılı durumda 7, 8, 12 ve 13 için yayımlanan alanları ve havuza dönen ileti sayısını karşılaştırın.

### A09 · Modül başlatma sonrasında iki Windows tanıtıcısı açık kalıyor (MM-002)

[CMachineManagerMainProcess::OnMsg_6301](../../JMX_CommonServers/MachineManager/MachineManagerMainProcess.cpp#L100) başarılı CreateProcessA sonrasında yalnızca sonucu yazıyor. Yerel PROCESS_INFORMATION içindeki işlem ve ilk iş parçacığı tanıtıcıları saklanmadan kapsamdan çıkıyor.

**Öneri ve test.** Başarılı dalda hThread ve hProcess tanıtıcılarını kapatın. Yalıtılmış testte zararsız bir yardımcı uygulamayı tekrar başlatıp yönetici sürecinin açık tanıtıcı sayısının sabit kaldığını doğrulayın.

### A10 · İzleme iş parçacığı kapanışında kaynak durumu temizlenmiyor (FWUTIL-005)

[MonitorGraph_StopUpdateThreadAndFreeCounters](../../JMX_ServerFramework/ServerFramework/MonitorGraph.cpp#L83) olay nesnesini kapatıyor ancak değerini sıfırlamıyor. İş parçacığını bekledikten sonra tanıtıcısını açık bırakıyor. İkinci kapanış geçersiz veya yeniden kullanılmış bir tanıtıcıya erişebilir.

**Öneri ve test.** Olay ve iş parçacığı oluşturma sonuçlarını ayrı kontrol edin. İş parçacığının bittiğini doğruladıktan sonra iki tanıtıcıyı kapatıp sıfırlayın. Başlat–durdur–durdur ve kısmi başlatma hatasında sayaç silme sırasını doğrulayın.

### A11 · Sekme düzeni her yenilendiğinde grafik kaynakları birikiyor (SMCSH-001)

[CTabWindow::Create](../../JMX_CommonServers/Tools/ServiceManager/Plugins/Common/TabWindow2010.cpp#L26) bellek DC’si ve bitmap oluşturuyor. [LayoutTabs](../../JMX_CommonServers/Tools/ServiceManager/Plugins/Common/TabWindow2010.cpp#L96) aynı üyelerin üzerine yeni tanıtıcılar yazıyor. AddTab ve boyut değişikliği bu yolu tekrar çalıştırıyor.

**Öneri ve test.** Boyut değişmediyse tamponu yeniden kullanın. Değiştiyse yeni tampon hazır olduktan sonra önceki seçimi geri yükleyin, bitmap ve DC’yi serbest bırakın. Yüz boyut değişikliği ve pencere kapanışı boyunca GDI nesne sayısını izleyin.

### A12 · İki kaydırıcıda değer adım aralığına oturmuyor (CL-1302)

[CIFSliderCtrl::UpdateThumbDrag](../../SilkroadOnline/Client/client/Controls/CIFSliderCtrl.cpp#L228) ve [CNIFSliderCtrl::UpdateThumbDrag](../../SilkroadOnline/Client/client/Windows/CNIFSliderCtrl.cpp#L364) adım sayısına 0,5 ekliyor ancak çarpmadan önce tamsayıya çevirmiyor. [SetPos](../../SilkroadOnline/Client/client/Controls/CIFSliderCtrl.cpp#L286) sınırları uyguluyor. 0–100 aralığında 100 piksel iz ve 10 birim adımda orta nokta 55 oluyor.

**Öneri ve test.** Pozitif adım ve iz boyunu doğrulayın. Adım sayısını önce yuvarlayıp alt sınırı ekleyin. Her iki denetimde sürükleme ve düğme sonuçlarını alt, orta, üst ve sıfırdan farklı alt sınırda karşılaştırın.

## Düşük öncelik

### A13 · Yinelenen yapılandırma grubunun kümesi kayboluyor (FWDATA-003)

[CertData_BuildPrivilegedIPMaps](../../JMX_ServerFramework/ServerFramework/CertData.cpp#L72) her grup için yeni küme oluşturuyor ve insert sonucunu kullanmıyor. İkinci aynı anahtar reddedildiğinde [temizleme döngüsü](../../JMX_ServerFramework/ServerFramework/CertData.cpp#L29) yalnızca haritaya giren ilk kümeyi görebiliyor.

**Öneri ve test.** Yinelenen kimliği ayırmadan önce tanılayın. Mevcut ilk kayıt davranışını koruyun. Aynı kimlikle iki satır yükleyip kapatıldığında tüm kümelerin bırakıldığını ölçün.

### A14 · Performans sorgusu yanlış değerle kapatılıyor (MM-001)

[PerfCounter_OpenQuery ve PerfCounter_CloseAll](../../JMX_CommonServers/MachineManager/PerfCounter.cpp#L14) açılış için gereken değişken adresini kapanışta da kullanıyor. Kapatma sonucunu denetlemeden saklanan tanıtıcıyı sıfırlıyor.

**Öneri ve test.** PdhCloseQuery çağrısına g_hPerfQuery değerini iletin. Kapanış sonucunu kaydedin. Açma, örnek alma ve iki kez kapatma akışında tek başarılı kapatma beklenir.

### A15 · DirectDraw nesnesinin son Release çağrısına ulaşılamıyor (CL-0930)

[CLDDRAW::ReleaseDirectDraw](../../JMX_Library/gfx/gfxmainframe/LDDRAW.cpp#L36) m_pDD değerini 40. satırda NULL yapıyor, 45. satırda aynı değeri koşul olarak kullanıyor. Release çağrısı kısa devreyle atlanıyor. Bu grafik yolunun güncel istemcide kullanım sıklığı bilinmiyor.

**Öneri ve test.** Nesne başvurusunu yüzeyler bırakılana kadar koruyun. Release sonucunu saklayıp üyeyi temizleyin. Geçerli nesne ve iki ardışık kapanış için COM çağrılarını sayaçla doğrulayın.

## Çalışma zamanı kanıtı gereken adaylar

- **Efekt süresi.** [CEFUpdater::AgeElementsLoop](../../SilkroadOnline/Client/client/Effects/CEFUpdater.cpp#L277) nLife ile mod alıyor. [Kare sayısı](../../SilkroadOnline/Client/client/Effects/CEEGlobalData.cpp#L14) sıfır başlıyor ve arşivden okunuyor. Bu yolun sıfır süreyle çağrıldığı doğrulanmadı. Önce etkin çağıranı ve yükleyicideki asgari süreyi bulun. Aynı dosyadaki AgeElementsNeverExtinct için kare 1’in özel anlamını doğrulamadan sabiti değiştirmeyin.
- **Bağlantı bildirimleri.** [CClientNetBase::Start](../../Common/Framework/ClientNetBase.inl#L114) yol verilmediğinde m_bUseMsgQueue atamasından önce başarı dönüyor. [Bildirim dağıtımı](../../Common/Framework/ClientProcessBase.inl#L82) bu alanı okuyor. Gerçek çağıranlarda boş yol ve farklı kuyruk tercihlerinin birlikte kullanılıp kullanılmadığını ölçün.
- **Kale amblemi.** [CNIFWorldMap::LoadGuildMarks](../../SilkroadOnline/Client/client/Windows/CNIFWorldMap.cpp#L3075) dünya Z alanına bölge numarasını, harita Y hesabına yerel koordinatı veriyor. Ekran konumu harita değerinden hesaplandığı için görünür kayma henüz kanıtlanmadı. Dünya konumunu okuyan kodu ve iki farklı yakınlaştırma düzeyini kontrol edin.

## Bakım önerileri

- [CGCharAutoCommandActor::HandleSkill](../../SilkroadOnline/Server/SR_GameServer/GCharAutoCommandActor.cpp#L1361) boş hedef çıkışından sonra aynı büyüklüğü iki defa daha sınar. [TargetListSize](../../SilkroadOnline/Server/SR_GameServer/GCharAutoCommandActor.cpp#L81) yalnızca alan okuyor. Arada liste değişimi olmadığını doğrulayıp tek denetime indirin. Sıfır, bir ve çok hedefli akışlarda mevcut ilk hedef davranışını koruyun.
- [CGlobalDataManager::LoadData](../../SilkroadOnline/Client/client/Core/CGlobalDataManager.cpp#L351) 1.681 satır. Yükleme sırasını ve her hata dönüşünde dolu kalan tabloları kayıt altına alın. Daha sonra bağımlılık sırasını koruyan küçük yükleyicilere ayırın.
- [CNetProcessIn::ApplyItemMove](../../SilkroadOnline/Client/client/Network/NetProcessInInner.cpp#L1754) 791 satır. Hareket türlerine göre girdi ve beklenen envanter durumlarını kaydedin. Ayrıştırma ve durum uygulama adımlarını bu testlerle ayırın.
- [CSiegeFortress::OnQuerySucceeded](../../SilkroadOnline/Server/SR_GameServer/SiegeFortressCommon.cpp#L4128) 768 satır. İşlem türü başına kayıt sahibi, oyuncu oturumu ve sonuç iletisini belirleyin. Alt işleyicilere ayırmadan önce tekrar gelen sonuçları sınayın.

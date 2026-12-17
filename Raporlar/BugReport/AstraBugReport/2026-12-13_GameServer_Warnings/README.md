# GameServer derleyici uyarıları · 13 Aralık 2026

İlk iş **W01** olmalı. VC8, yapay zekâ havuzunu temizleyen kodda yıkıcının çağrılmadığını açıkça bildiriyor. **W02** envanter kapasitesi hesabını etkiliyor. **W03** mevcut GS-1152 kaydına bağlı ve çağrı kapsamı doğrulanmalı. Bu incelemede üretim kodu değişmedi.

[Uyarı envanteri](Warnings.csv) her tanının dosyasını, satırını, tekrar sayısını ve derleyici mesajını içerir. Review sütunundaki W kodu incelemeyi başlatan tanıyı gösterir. Boş alan hatasızlık garantisi vermez.

## Kapsam ve yöntem

**Zaman sınırı.** Sayılar 23:34:55'te tamamlanan ikinci tam derlemenin günlüğüne aittir. Çalışma ağacı eşzamanlı değişti. Son kontrolde GObjPC.h bazı nesne dosyalarından yeniydi ve Ninja 280 adım planladı. Bu yüzden satır numaraları derleme anına aittir ve son kaynak durumunda birebir aynı sayılar garanti edilemez. İki derlemede de W01–W05 tanıları görüldü.

- Git tabanı `4e2d582`. Yerel değişiklikler, C4172 ve C4701 düzeltmeleri dahil mevcut çalışma ağacı incelendi.
- VC++ 2005 SP1 x86. Güncel `targets.py` kopyasında strict çıktı dizini `build/gs-warn-final` olarak ayrıldı. `tools/gen_ninja.py` ile SAFETY=strict kuralları üretildi. Ninja gameserver hedefinde 490 derleme ve bir bağlama adımı geçti. Release, FAST ve BinOut kullanılmadı.
- /Od /RTC1 /GS /W4 ve /we4172 /we4700 /we4715 /we4789 etkin. C4701 dahil bu beş kod için sıfır tanı. Günlük SHA-256 özeti `74cdeab3af6c25b388b9d56293fb8c9efaf2b96805165bcd981a2ce959da9ff4`. Yerel günlük `build/gs-warn-final/full.log`. Önceki 29.110 sayısı yalnız artımlı derlemeye aitti.
- 158 dosyada 50.660 uyarı satırı var. Yol ayraçları ve mutlak yollar normalleştirildi. Dosya, satır ve kod üçlüsüyle 730 kayıt, mesaj da eklenince 1.092 kayıt kaldı. Aynı imzadaki farklı parametreler böylece ayrıldı. Bağımlılıklar dahil edildi.
- İlk tam derleme sırasında hedef listesine ItemChest.cpp eklendi. İkinci tam derlemede 50.592 satırdan 50.660 satıra çıkıldı. Satır numarası dışarıda tutulduğunda dosya, kod ve mesaj kümesi değişmedi. Nihai sayılar ve CSV ikinci derlemeden alındı.
- Öncelik, olası etkinin ağırlığı ve kod yoluna ilişkin kanıta göre verildi. P1 ilk düzeltme sırası, P2 koşullu düzeltme veya önce doğrulama demek. Kaynak incelemesi seçilen yolları kapsıyor. Her bir parametrenin iş kuralı ayrı ayrı doğrulanmadı. Çökme, eşya kaybı veya canlı veri bozukluğu gözlenmedi. Oyun ve SQL çalıştırılmadı.

## Öncelik sırası

### 1 · W01 · P1 · C4150 · AI havuzunda eksik tür

- **Doğrudan tanı.** `AISquadManager.cpp` derlenirken `AITactics.h:87` ileri bildirimiyle `AISquadManager.h:49` içindeki CChunkAllocatorST<CSquad> somutlaştırılıyor. `JMX_Library/BSLib/ChunkAllocator.h:129` için VC8 mesajı “no destructor called”.
- `AITactics.cpp:272` havuzdan nesne alıyor. Blok başına 5.000 nesne ayarı `AISquadManager.cpp:61` içinde. `GameAI.cpp:175–178` yöneticiyi siliyor. Yönetici kendi haritasını temizledikten sonra havuz yıkıcısı `ChunkAllocator.h:67–69,126–130` üzerinden dizi siliyor. `AISquad.h:30,64` sanal yıkıcı ve nesneye ait std::map içeriyor. Boş yıkıcı gövdesi bile üye yıkımını gerektirir.
- **Risk.** Havuz sonlandırılırken üye kaynakları temizlenmeyebilir. Nihai bağlantıda hangi şablon gövdesinin seçildiği ve gerçek çalışma zamanı etkisi ölçülmedi.
- **Düzeltme ve kabul.** Şablon üyesinden önce tam CSquad tanımını görünür yap. Başlık döngüsü varsa yıkım kodunu tam türün görüldüğü birime taşı. Sınıf yerleşimini koru. Tam derlemede C4150 sıfır olmalı. Boş, tek ve çok bloklu havuzda kurulan ve yıkılan nesne sayıları eşleşmeli. AI kapanışını tekrarla.

### 2 · W02 · P1 · C4244 · Malzeme ayrıştırmada yuva hesabı

- **Doğrudan tanı.** `MakeStuff.cpp:346–374,439–472` içinde Execute stok miktarını alıyor. HasRoomForMaterials dört çıktı için gerekli yuvayı BYTE ile topluyor. Bölüm önce BYTE'a çevriliyor, toplam da yeniden daralıyor. 255'i aşan toplam küçük bir sayıya dönebilir. Ölçülen canlı stok aralığı bilinmiyor.
- **Aynı hesapta ek koşullar.** Pozitif toplam ve sıfır MaxStack bölüm için geçersiz. Çarpım DWORD içinde yapılıyor. Tam katlarda ilk yuva zaten sayıldığından mevcut yöntem örneğin iki tam yığın için üç yuva sayıyor. Pozitif miktarlarda bölümü ve kalanı birlikte değerlendirmek gerekir. Sıfır miktarın mevcut anlamı ayrıca korunmalı.
- Çevrimdışı aritmetik modelde mevcut yığına birleştirme olmadan tek malzeme için sınır 10 alındı. 10, 11, 20 ve 21 birimde mevcut hesap 1, 2, 3 ve 3 yuva verdi. Matematiksel gereksinim 1, 2, 2 ve 3. BYTE modelinde 255 sonrasında 256 sıfıra döndü. Bu kontrol sunucu işlevini çalıştırmadı.
- `MakeStuff.cpp:396–425` çıktıları sırayla ekliyor, sonra kaynak eşyayı siliyor. Rondo daha sonra tüketiliyor. Bu işlevde ara hata için yerel geri alma görünmüyor. Dış katmandaki geri alma doğrulanmadığı için kalıcı kayıt kaybı kesinleşmedi.
- **Düzeltme ve kabul.** Hesabı geniş ve denetimli yap. Geçersiz referansı ilk eklemeden önce reddet. Mevcut yığın kapasitesiyle aynı kuralları kullan. Tam kat, kalanlı miktar, boş yer sınırı, 255/256 geçişi ve ara ekleme hatasında envanter ile rondo tutarlılığını doğrula.

### 3 · W03 · P2 · C4100 çevresinde bilinen GS-1152 · Görev silme sayacı

- `QuestGameServer.cpp:593–604,937–989` içindeki C4100 kullanılmayan pnCount ve nMode ile ilgili. Açık miktar parametresini kullanmamak tek başına hata kanıtı sağlamıyor. Asıl bulgu aynı işlevdeki mevcut GS-1152 notu.
- DelItemsMode2 sabit uzunluklu anRemoved dizisini nItemCount üzerinden dolaşıyor. Fonksiyon ve dağıtıcı içinde kapasite doğrulaması görülmedi. Sonuç hesabı da aynı sınıra bağlı. Projede bu sanal yolun etkin çağırıcısı ve normal görevlerin üst sınırı doğrulanamadı. Aktif kullanımı doğrulanırsa P1 olarak ele alınmalı.
- **Düzeltme ve kabul.** Desteklenen sayıyı görev sözleşmesinden belirle. Kontrol ve uygulama yollarında geçersiz sayıyı işlem öncesinde aynı biçimde reddet. Sınır altı, sınır ve geçersiz sayı için çıktı sayaçlarını ve envanterin değişmediği hata yolunu doğrula.

### 4 · W04 · P2 · C4127 çevresinde bilinen GS-794 · Asenkron iş sahipliği

- `Enchant_Reinforce.cpp:713–719` içindeki bAdded sabit TRUE. `GItem.cpp:1226` ve `ServerCommon/InstanceRecords.cpp:1374` zinciri void döndürüyor. Ölü dal tek başına kayıt hatasını kanıtlamıyor.
- **Ayrı bulgu.** Aynı işlemde `Enchant_Reinforce.cpp:644–649,725–738` içinde Init başarısız olursa iş havuza dönüyor, ardından aynı iş GameDBJob_Post çağrısına veriliyor. `AsyncQuery_BindOptionWithItem.cpp:25,63–85` içinde görülen FALSE yolu sayısal alanların 0xC00 boyutlu tampona biçimlendirilmesinin başarısız olmasına bağlı. Normal veride tetiklendiği gösterilmedi.
- **Düzeltme ve kabul.** Havuz iadesinden sonra hemen çık. Çağıranın başarısızlık bayrağını nasıl işlediğini doğrula. Yapay Init hatasında tek iade ve sıfır gönderim, başarıda tek gönderim bekle. Gönderim hatasında sahipliği ayrıca kontrol et.

### 5 · W05 · P2 · C4244 · Blok oranının erken daraltılması

- `ZoeZoeRnd.cpp:3631–3640,3728,5602` hedef oranını ve saldırı türü katkısını BYTE içinde birleştirip ardından düzeltme uyguluyor. `Formulae.cpp:1237` katkıyı referans parametrelerinden okuyor. Erken daraltma sonucu sonraki oran hesabını değiştirebilir. Geçerli verinin bu aralığı aştığı doğrulanmadı.
- **Düzeltme ve kabul.** Önce geçerli parametre aralığını ve eski oyun davranışını karşılaştır. Gerekirse geniş ara sonuç kullanıp dönüşümü son aşamaya taşı. Doğrulama olmadan yüzde 100 sınırı ekleme. Fiziksel, büyülü ve katkısız yollar için aynı rastgelelik dizisinde sonuçları karşılaştır.

## Tüm uyarı sınıfları

| Kod | Ham | Farklı mesajlı kayıt | Değerlendirme |
| --- | ---: | ---: | --- |
| C4100 | 47.464 | 944 | Kullanılmayan parametreler. QuestBase.cpp 102, MissionBase.h 94, BasicQuest.cpp 74 kayıt. Sanal imzaları topluca değiştirme. W03 ve çıktı parametreli varsayılan işlevler önce incelenmeli. |
| C4201 | 1.677 | 10 | Adsız yapı veya union. Bellek düzenini koru. |
| C4127 | 1.046 | 34 | CClassLink.h:72 tek başına 970 satır. Şablon, yapılandırma ve görev makroları ağırlıklı. W04 ayrı incelendi. |
| C4244 | 383 | 28 | Msg.h:91 maskeli WORD dönüşü 354 kez geçiyor. W02 ve W05 öncelikli. |
| C4996 | 37 | 37 | Tamamı ThirdParty/lua-5.1. Biçimleme, dosya ve zaman API'leri. Bağımlılık bakımı kapsamında uyumluluk testi gerekli. |
| C4706 | 18 | 8 | Guild, kuşatma ve BSDebug içinde atama sonucunun kontrolü. İncelenen ifadelerde yanlış karşılaştırma kanıtı yok. |
| C4995 | 9 | 9 | VC8 standart başlık bildirimleri. Çağrı kanıtı yok. |
| C4661 | 6 | 6 | FileTransMgr.h:118,123 şablon tanımları. Mevcut bağlantı geçti. Yeni kullanımda tanım görünürlüğünü denetle. |
| C4389 | 5 | 5 | GObjChar tür alanları, GObjPC kupon adedi, TrainingCamp bağışçı kimliği. İşaretli değerlerin anlamını doğrulamadan cast ekleme. |
| C4189 | 4 | 4 | Kullanılmayan yereller. Başlatıcıların yan etkisini koru. |
| C4505 | 3 | 3 | Kullanılmayan yerel yardımcılar. |
| C4510 | 3 | 1 | VC8 list düğümünde varsayılan kurucu bildirimi. |
| C4610 | 3 | 1 | Aynı STL düğümünün kurulabilirliği. Bu hedefte çalışma hatası gösterilmedi. |
| C4150 | 1 | 1 | W01 ilk öncelik. |
| C4702 | 1 | 1 | GObjCOS.cpp:523 tüm dalları dönen switch sonrasındaki erişilemeyen dönüş. |

**Ek ayrım.** Msg.cpp:105–117 okuma ve yazma öncesi sınır kontrolü içeriyor. Msg.h:91 için 0x7FFF maskesi WORD aralığında. ConsignmentMgr.cpp:87 sütun indeksi sabit sekiz turluk döngüde 1–8 arasında. Bu üç örnek için daraltma uyarısından tek başına veri kaybı sonucu çıkarılmadı.

**Kapanış.** Yeniden derleme ve günlük sayımı tamamlandı. Önerilen kabul testleri henüz çalıştırılmadı. İlk uygulama sırası W01, W02, ardından W03 çağrı sözleşmesi ve W04 hata yolu. W05 için referans değerleri gerekiyor.

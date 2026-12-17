# Auto Hunt geliştirme raporu

14 Aralık 2026 · OldSro_Project · İncelenen sürüm `77a4147` · İstemci ve kaynak incelemesi

**İlk sürümde hedef seçimini ve hareketsiz kalma nedenlerini ele alın.** Barus Wolf örneğinde karakterin yanında başka mob varken ağacın arkasındaki hedefe zaman harcaması, haritada daha çok seçenek sunarak çözülemez. Önce botun hangi adayı neden seçtiğini ölçmek, sonra tekrar başarısız olan yaklaşımı değiştirmek gerekir. Ekran görüntüsü tek başına takılmanın nedenini kanıtlamaz.

## 1. Kaynaklar ne gösteriyor?

| Kaynak | Doğrulanan davranış | OldSro için karar |
|---|---|---|
| [OSB kullanım kılavuzu](https://github.com/corevider/osb/blob/main/docs/manual.md) | İsim ve sınıf tercihleri, saldırgan önceliği, sınıfa göre beceri sırası ve Berserk, olay günlüğü | Sınıf kuralı ve isim filtresi eklenebilir. Oyuncunun kesin dışlamaları saldırgan önceliğinden güçlü kalsın. |
| [OSB özellikleri](https://github.com/corevider/osb#features) | Oturum istatistikleri, başlangıç kontrolleri, engel aşma ve şehirden dönüş | Önce durum ve hata kaydı. Otomatik şehir alışverişi ayrı kapsam. |
| Yerel RSBot-master, [TargetBundle.cs](file:///D:/Masaüstü/GitHub/Open_Silkroad_Online/Kaynaklar/RSBot-master/Botbases/RSBot.Training/Bundle/Target/TargetBundle.cs#L119) ve [AvoidanceBundle.cs](file:///D:/Masaüstü/GitHub/Open_Silkroad_Online/Kaynaklar/RSBot-master/Botbases/RSBot.Training/Bundle/Avoidance/AvoidanceBundle.cs#L15) | Saldıranları ayrıca değerlendiriyor. Kaçınma, tercih ve Berserk için ayrı sınıf listeleri tutuyor. | Aynı satırda hedef tercihi ve Berserk kutusu. RSBot karşılaştırması yerel kopyaya aittir, güncel çevrimiçi sürümü doğrulanmadı. |
| [phBot Training Area](https://guide.phbot.org/phbot/training-area) | Av ve toplama için ayrı yarıçaplar, seçilen alana yürüyüş, seviyeye bağlı alan değişimi | Mevcut isimli çokgenlere ek tercihler bağlanabilir. Önce aynı bölgede elle başlatılan yürüyüş. |

Bu karşılaştırma yayımlanmış davranışları ve yerel kodu kapsar. Botlar aynı sunucuda çalıştırılarak hız veya verim ölçülmedi.

## 2. Mevcut sistemdeki somut boşluklar

Kaynak bağlantıları proje içindedir. Satırlar incelenen sürüme aittir.

- [Tür ve alan kontrolü](../SilkroadOnline/Client/client/Entity/CICMonster.cpp#L203) çiçekleri, taşıyıcıları ve yapıları eler. [Hedef menüsü](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp#L1911) beş hazır filtre ve üç arama modu sunar. Bu filtreler aynı anda “şampiyona öncelik ver, devi atla, yalnız Barus Wolf seç” kuralını ifade edemez.
- [Aday sınırı](../SilkroadOnline/Client/client/Entity/CICMonster.h#L86) dört. [Sıralama](../SilkroadOnline/Client/client/Entity/CICMonster.cpp#L247) öncelik, mesafe ve nesne kimliği kullanır. [Son seçim](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp#L3825) ilk öncelik grubunda doğrudan erişimi arar. İlk dört aday engel arkasındaysa beşinci açık aday o taramada değerlendirilemez. Bu, koddan türetilmiş test senaryosudur.
- [Navigasyon](../SilkroadOnline/Client/client/World/HuntNavigation.cpp#L537) rota yenileme, hareket ilerlemesi, hedef canı ve yan adımı zaten denetliyor. [Geçici atlama](../SilkroadOnline/Client/client/World/HuntNavigation.cpp#L335) hedef kimliğine bağlı. Eksik ağ veya başarısız seçimde 3 saniye, diğer nedenlerde 10 saniye uygulanıyor. Farklı hedeflerin aynı geçişte takılmasını tek başına engellemiyor.
- [Av döngüsü](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp#L3907) seçim yanıtı beklerken duruyor. Geçerli hedef yokken bazı durumlarda karakter toplaması yeni seçimden önce çalışıyor. Devriye, bekleme, toplama ve rota sorunu oyuncuya benzer görünebilir. [Sınır dışına çıkış](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp#L3889) avı durduruyor.
- [Alan kaydı](../SilkroadOnline/Client/client/Windows/HuntAreaLibrary.h#L8) karakter başına 32 ad ve geometri saklıyor. [Alan yükleme](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp#L2627) aynı bölgeyle sınırlı. Hedef, takip, beceri ve toplama tercihleri bu kaydın içinde yer almıyor.
- [Beceri döngüsü](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp#L3584) bekleme sürelerini ve etkin buff durumunu kontrol ediyor. [Berserk](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp#L3970) beş kürede tetikleniyor. [Şehir dönüşü](../SilkroadOnline/Client/client/Windows/CNIFMacroWnd.cpp#L3770) süre, dolu çanta ve iksir tükenmesini zaten ele alıyor.

## 3. Önerilen geliştirme sırası

Efor görecelidir. Küçük tek akışı, orta birden çok istemci bileşenini, büyük ise yeni hareket veya veri doğrulama akışını ifade eder.

| Sıra | Özellik | Uygulama ve oyuncuya etkisi | Efor ve risk |
|---|---|---|---|
| 1 | Neden bekliyorum? | Durum satırında “4 aday elendi, 2 alan dışında, 2 yol kapalı” gibi gerçek sayaçlar. Son kararlar ve süreleri oturumda saklansın. | Küçük. Her karede metin üretmeyin. |
| 2 | Erişilebilir hedef | İlk dört adayın yolu kapalıysa aynı taramada sınırlı sayıda ek adayın doğrudan yaklaşımını sına. Tam rota hesabını seçilen hedefle sınırla. | Orta. Kalabalıkta kare süresini ölçün. |
| 3 | Tekrarlanan engelden kaçınma | Aynı konumdan aynı yöne başarısız geçişe kısa süreli düşük öncelik ver. Alternatif yönü veya açık hedefi dene. | Orta. Dar geçidi kalıcı kapatmayın. |
| 4 | Mob kuralları | Yakındaki türlerden seçilenleri öncelikli, normal veya hariç tut. Sınıf ve isteğe bağlı yalnız listedekiler filtresi ekle. | Orta. Ekran adı değişse bile kararlı tür anahtarı kullanın. |
| 5 | Bana saldıranı öncele | Doğrulanmış saldırganı yeni hedef seçiminde öne al. Tehlike varken karakterin eşya peşine koşmasını ertele. | Orta. Hasar kaynağı ve mağdur eşleşmesi doğrulanmalı. |
| 6 | Alan profilleri | İsimli çokgene hedef kuralları, takip mesafesi, devriye ve karakter toplama mesafesi bağla. Yüklerken farkları göster. | Orta. Eski kayıtlar ve iptal davranışı korunmalı. |
| 7 | Sınıfa göre beceri ve Berserk | Normal ve güçlü hedefler için iki sıra. Boş sıra genel sırayı kullansın. Berserk için sınıf kutuları ekle. | Orta. Sınıf ve beceri uygunluğu kontrol edilmeli. |
| 8 | Devriye hafızası | Son gidilen noktalar yerine çokgen içinde daha az taranan, erişilebilir noktaları öncele. Sonuç yoksa durumu bildir. | Orta. İçbükey alanda her adımın tamamı sınanmalı. |
| 9 | İkmal ve başlangıç kontrolü | Başlamadan önce kullanılabilir saldırı, konum ve dönüş gereçlerini kontrol et. İksir bitmeden veya son çanta yuvalarında uyar. | Küçük ila orta. Eksik dönüş parşömeninde istek döngüsü oluşmasın. |
| 10 | Alana git | Aynı bölgedeki kayıtlı alana oyuncunun isteğiyle yürü. İptal ve varış bildirimi sağla. Seviye bazlı alan önerisini sonradan ekle. | Büyük. Av dışı yürüyüş ayrı durum gerektirir. |

## 4. İlk sürüm için davranış sözleşmesi

**Hedef seçimi.** Tür, canlılık, bölge, alan, takip sınırı ve kesin dışlamalar önce uygulanır. Geçici atlamalar korunur. Geçerli hedefte ilerleme varsa hedef değişmez. Yeni seçimde doğrulanmış saldırgan, oyuncunun tercihleri, erişim ve mesafe değerlendirilir. Eşitlikte mevcut nesne kimliği sırası korunur. Saldırgan bilgisi doğrulanamıyorsa bu seçenek kapalı kalır. Yakın olmak saldırı kanıtı sayılmaz.

**Ağaç ve duvar.** Başarısız geçiş bilgisi bölge, başlangıç çevresi ve yönle sınırlı tutulur. Sadece gerçekten ilerlemeyen hareketler sayılır. Sunucu yanıtı bekleme, eksik NavMesh, beceri bekleme ve elle hareket ayrı nedenlerdir. İlk deneyde aynı yönde iki başarısızlıktan sonra 10 saniyelik düşük öncelik önerilir. Bunlar ayarlanacak deney değerleridir. Geçiş başarısı, avı durdurma ve bölge değişimi geçmişi temizler. Tek geçit kalırsa tekrar denenebilir.

**Toplama.** [FindHuntItem](../SilkroadOnline/Client/client/Gameplay/NearestItemSearch.cpp#L100) içinde karakterden ölçülen ayrı mesafe üst sınırı mevcut arama ve alan kontrollerini yalnızca daraltsın. Pet Filter bağımsız kalsın. Bir eşya için bekleyen toplama isteği ikinci kez gönderilmesin.

**Kayıt uyumu.** 184 baytlık mevcut çokgen kaydını değiştirmeden sürümlü ek bölüm kullanın. Karakter, kayıt yuvası ve geometri eşleşmeden ek tercihleri yüklemeyin. Kayıt silinip yuva yeniden kullanıldığında eski tercihler taşınmasın. Eski kayıtta ek bölüm yoksa mevcut tercihler korunsun. Yükle taslağı, Kaydet etkin ayarları değiştirsin. İlk sürümde sunucu paketini genişletmeye gerek görülmüyor. Sunucuya kaydedilen seçeneklerde mevcut onay yolu korunmalı.

## 5. Mevcut pencereye yerleşim

| Sayfa | İçerik |
|---|---|
| Genel | Mevcut hızlı filtreler, devriye, dönüş ve anahtarlar. Yeni seçenekler varsayılan olarak kapalı. |
| Harita | İsimli alan seçimi, isteğe bağlı karakter toplama çemberi, son başarısız geçişler ve “Alana git / Durdur”. |
| Hedefler | Sınıf satırları, tercih seçimi, Berserk kutusu, yakındaki mob listesinden ekleme ve hariç tutma. |
| Oturum | Şu anki işlem, son kararlar, hedef arama süresi, başarısız yaklaşım sayısı, av ve toplama süreleri. |

Mevcut Beceri penceresine sıra seçimi eklenebilir. Dar pencerede dört sekme sığmazsa aynı sayfa genişliğinde önceki ve sonraki sayfa düğmeleri kullanın. Renklerin yanında kısa metin gösterin.

## 6. Kabul testleri ve ölçüm

| Senaryo | Beklenen sonuç |
|---|---|
| Dört kapalı hedef ve beşinci açık hedef | Ek tarama açıkken eşit öncelikli açık hedef seçilir. Ek tarama bütçesi aşılmaz. |
| Aynı ağacın arkasında iki farklı mob | Aynı engelli harekette sonsuz tekrar oluşmaz. Alternatif adım, açık hedef veya gerekçeli bekleme görülür. |
| Çiçek, taşıyıcı ve alan dışı saldırgan | Hiçbiri hedef olmaz. Yalnız geçersiz aday varsa seçili arama modu çalışır. |
| İçbükey çokgen, sınır ötesinde kısa yol | Karakterin devriye, takip ve toplama adımları sınırı kesmez. Elle yürüyüş devralınmaz. |
| Yavaş seçim yanıtı ve uzun beceri | Bekleme sebebi doğru gösterilir. İkinci seçim gönderilmez, engel geçmişi kirlenmez. |
| Eski alan, aynı adla güncelleme, silip yeni kayıt | Geometri korunur. Başka karakter veya eski yuva tercihleri taşınmaz. İptal etkin ayarı değiştirmez. |
| Dolu Berserk, normal mob ve ardından dev | Yalnız dev seçiliyse normalde harcanmaz, devde bir kez kullanılır. |
| Tek geçit, eksik NavMesh veya boş alan | Geçit kalıcı yasaklanmaz. Eksik veri, gerçek engel ve mob yokluğu ayrı gösterilir. |

**Ölçüm önerisi.** Aynı karakter, beceri ve alanda eski ve yeni davranışı açık arazi, ağaçlık bölge ve içbükey çokgende dönüşümlü olarak üçer 10 dakikalık oturumla karşılaştırın. Görünen geçerli adaydan ilk doğrulanmış hasara süreyi, 10 saniyeyi aşan ilerlemesiz beklemeleri, 100 seçimde başarısız yaklaşımı ve kare süresinin 95. yüzdelik değerini kaydedin. Hasar kaynağı doğrulanamıyorsa ilk saldırı isteğini ayrı ölçün. Başarı ölçütü bekleme ve başarısız yaklaşımın azalması, sınır ihlali ve geçersiz hedef sayısının sıfır kalmasıdır. Bu raporda ölçülmüş performans kazancı yoktur.

**Sonraki karar.** Şehirden otomatik dönüş, NPC alışverişi ve eşya satışı için ayrı değerlendirme yapın. Bölge geçişi, envanter sahipliği ve başarısız işlem sonrası tekrarlar ayrıca doğrulanmadan bu işlemleri ilk sürüme eklemeyin.

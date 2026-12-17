# TRSRO ünvan ve başarım sistemi

16 Aralık 2026 · [TRSRO derleme kimliği](../../decompile_sro_client/trsro_sro_client/PE_Metadata_Report.md) · [Rigid karşılaştırması](rigid-title-ikinci-kontrol.md)

## Öncelikli bulgu

TRSRO etkin ünvan değişikliğini, ad etiketini yeniden oluşturarak gösteriyor. OldSro mevcut ünvan metin alanını kullanıyor. Ayrım, Hwan ve başarım ünvanlarının aynı anda nasıl gösterildiğini sınarken önemli. Geçmiş oturumda ünvanın hangi nedenle görünmediği tek başına bu bulguyla belirlenemiyor.

| Aşama | TRSRO kaynak kanıtı | OldSro açısından sonuç |
|---|---|---|
| Etkin kayıt | [0x00DCDAF0](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0175.c#L3486) başarı baytından sonra nesne kimliği ve ünvan kimliğini okuyor. [0x009FF920](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0125.c#L405) kimliği nesne +0x908 alanına yazıyor. [0x009F87B0](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0124.c#L7739) aynı alanı okuyor. | Rigid'de +0x95C. İki ofset de sürüme özel. OldSro'daki nesne eşlemesini koru. |
| Adı hazırlama | [0x009F7F00](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0124.c#L7256) yerel ve uzak görünürlük bayraklarını ayrı okuyor. Normal dalda referansın +0x28 metni ile [0x00D25E40](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0167.c#L14259) üzerinden gelen metni biçimlendiriyor. [0x0084BC70](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0091.c) durum 1 ve 2 için farklı dal seçiyor. | [LocalLabel](../SilkroadOnline/Client/client/Windows/CIFTitleWnd.cpp) yüzde işaretli her metni reddediyor. Geçerli isim şablonları da yedek ada düşebilir. Ham çeviri metnini printf biçimi olarak çalıştırmadan doğrulanmış isim alanını değiştir. |
| Etiketi çizme | [CICUser slot 31, 0x009C3EE0](../../decompile_sro_client/trsro_sro_client/by_class/CICUser.c#L2450) etkin ünvan yanıtının çağırdığı +0x7C yoludur. [Slot 30, 0x00D25380](../../decompile_sro_client/trsro_sro_client/by_class/CICUser.c#L2426) ayrı bir alanı 0xFFFFE65B ile güncelliyor. | [RestoreName](../SilkroadOnline/Client/client/Windows/CIFTitleWnd.cpp) doğrudan [SetTitle](../SilkroadOnline/Client/client/Core/CIGIDObject.cpp) yoluna gidiyor. Üyelik, sohbet ve hedef seçiminde kullanılan gerçek adı değiştirmeden ayrı görünen ad oluşturulmalı. Slot 30 rengi etkin ünvanın rengi için kanıt sayılmaz. |
| Görünürlük | [CIFOption_Game 0x00BD6C30](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0151.c#L2587) ve [0x00F2A730](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0198.c#L3215) kendi ve diğer karakterlerin ünvan seçeneklerini sunuyor. [0x010812C0](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0220.c#L806) yerel karakteri ve çevredeki uygun oyuncuları yeniden çizdiriyor. | Me ve Other kontrolleri ve Title.ini yerel uygulamaya özel. TRSRO ayar menüsü davranışı ayrı sınanmalı. |

## D penceresi

[0x00855C50](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0091.c#L8847) indeks 0x20 için 0x44 atıyor. [0x00849560](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0091.c#L1112) bu indeksi 0x8020 komutuna çeviriyor. [0x0084EAF0](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0091.c#L5360) ve [0x00882D50](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0094.c#L1522) mevcut 0x2EE penceresini gösteriyor veya gizliyor. [OldSro CGInterface](../SilkroadOnline/Client/client/Windows/CGInterface.cpp) 0x8020 değerini kale düşmanlarını gizlemek için kullanıyor. Rigid ile ortak 0x8022 korunmalı.

[0x0087F830](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0093.c#L8715) eksikse 0x2EE title_main.2dt, 0x2EF title_infopopup.2dt ve 0x2F0 title_linkpopup.2dt yükler. [Sınıf dizini](../../decompile_sro_client/trsro_sro_client/classes_index.csv) bağımsız Title, Achievement, iki satır sınıfı, kategori ve metin kutusunu doğruluyor. Ölçü ve tam konumlar için TRSRO kaynak dosyaları gerekiyor.

[0x00F58DB0](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0202.c#L3789) kategori 0–4, başarım özeti ve tümü metinlerini seçiyor. Aynı dosyada 0x00F59C00 gereksinim türlerini, 0x00F5C670 renkli ve gri ikonları, 0x00F5DAB0 tamamlanma oranını ele alıyor. [0x00F60990](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0203.c#L323) önizlemede UIIT_STT_TITLE_NAME2 metnini ünvan kalıbına yerleştiriyor. 0x00F64600 kalan süreyi, 0x00F64CB0 ilişkili başarımı işliyor.

## Ağ ve veri

- [0x00F61AE0 ve 0x00F61A00](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0203.c#L953) doğrudan 0x7602, BYTE 1 ve DWORD seçilen ID veya 0 gönderiyor. Yerel istemcideki BYTE 0 yenileme uzantısı bu iki işlevde bulunmuyor.
- [0x00DCDCD0](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0175.c#L3563) işlemden 1 çıkarıyor. Ağdaki 1 ve 3, ID ve isteğe bağlı saniye içeriyor. 2 kaldırıyor ve etkinse kimliği sıfırlıyor. 4 listeyi okuyup pencereyi hazırlıyor.
- [0x00DC3C90](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0174.c#L18757) 0–6 dallarını, 64 bit sayacı, 2/3/4 için 1/2/3 durumlarını ve 5/6 için iki DWORD içeren satırları doğruluyor. [0x00D80C30](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0173.c#L8035) alıcıları DAT_014A2704, DAT_014A2708 ve DAT_014A270C üzerinden kaydediyor. Bu adreslerdeki sabitler çözülemediği için TRSRO gelen opcode değerleri kesinleştirilmedi.
- [0x008F6CE0](../../decompile_sro_client/trsro_sro_client/by_chunk/chunk_0108.c#L2961) refachievement, ödül, metin, koşul, eşya, seviye, yaratık, reftitle ve refmagicoptbytitle dosyalarını kullanıyor. İstemcide dosya adının bulunması sunucu formülünü, açık başarımları veya gerçek stat değişimini kanıtlamaz.

## Önerilen doğrulama

Normal durumda ünvan kapalı ve açıkken gerçek karakter adını, görünen etiketi ve Hwan satırını iki istemcide ayrı kaydet. Kendi ve diğer ünvanlarını tek tek gizle. Job geçişi, bölge değişimi ve yeniden giriş sonrasında aynı kontrolleri tekrarla. Ünvan kaldırıldığında gerçek ad ve Hwan satırı korunmalı. İsim şablonunun gösteriminde ad iki kez yazılmamalı.

## İstemci uyarlaması · 16 Aralık 2026

İlk analizden sonra masaüstündeki TR_SRO/SilkroadTR kurulumunun EXE özeti PE_Metadata_Report.md ile eşleşti. Bu sürümün 0x014A2704, 0x014A2708 ve 0x014A270C adreslerindeki DWORD değerleri sırasıyla 0x3601, 0xB602 ve 0x3612. Yukarıdaki gelen opcode belirsizliği giderildi. TRSRO ile BinOut Media.pk2 içinden okunan title_main.2dt, title_infopopup.2dt ve title_linkpopup.2dt dosyalarının SHA256 değerleri çiftler halinde eşleşti. OldSro bu ekran için hâlâ programatik CIF kontrollerini kullanıyor. Dosya eşitliği tek başına çizim eşitliğini göstermiyor.

[CICharactor](../SilkroadOnline/Client/client/Entity/CICharactor.cpp) görünür adı oluştururken [CIFTitleWnd](../SilkroadOnline/Client/client/Windows/CIFTitleWnd.cpp) üzerinden etkin ünvan desenini uygular. Yalnız tek isim alanı desteklenir. Geçersiz desende yerel ad kullanılır. Hwan metni ve kayıtlı karakter adı değiştirilmez. Normal karakter görünümü dışında mevcut Job etiketi korunur.

[CIFOption_Game](../SilkroadOnline/Client/client/Windows/CIFOption_Game.cpp) ve [CNIFOption](../SilkroadOnline/Client/client/Windows/CNIFOption.cpp) görünürlük seçeneklerini yükler, varsayılana alır ve Uygula ile kaydeder. Eski ayar dosyasının yapısı korunur. Title.ini içinde ShowSelf ve ShowOthers kullanılır. [TitleVisibility.ps1](../tools/tests/TitleVisibility.ps1) gerçek biçimlendirme ve tercih kodunu taklit edilen karakter ve fontla sınar.

TRSRO 302 ünvan tanımı içeriyor. Yerel 196 tanımın tamamı eşleşiyor. TRSRO'da 136 başarım satırının 29'u etkin. Yerel sunucu 32 başarım ve 196 ünvan kullanıyor. Örneğin 18 numaralı ünvanın MagicOpt kimliği TRSRO'da 593, yerel sistemde 569. Sunucu ve SQL değiştirilmedi. Karakter adı, ikinci istemciden görünüm, Hwan satırı, ayarların yeniden girişte korunması ve gerçek ekran yerleşimi canlı doğrulanmalı.

## 16 Aralık 2026 · D, ESC, renk ve ad etiketi kontrolü

TRSRO Media reftitle.txt içindeki 302 anahtarı yerel TitleLabels.h ile karşılaştırdım. Yerel 196 kaydın tamamı aynı ID ve anahtarla eşleşiyor. TRSRO'ya özgü 106 kayıt yerel katalogda yok. Bu kontrol çevrilmiş metinlerin ve ödül koşullarının eşitliğini kanıtlamaz.

- TRSRO by_chunk/chunk_0094.c satır 1522, 0x2EE penceresinin görünürlüğünü tersine çevirir. OldSro CGInterface::ToggleTitleWnd artık modal listeye eklemiyor. D tekrarını ve sohbet odağını korur. CGInterface::HandleEscape önce bilgi veya bağlantı penceresini, ardından ana pencereyi kapatır. CGWndBase.cpp satır 544 görünür modal çocuk varken normal yönlendirmeyi engeller. Canlı tuş izleme yapılmadı.
- TRSRO by_class/CICUser.c satır 2436 ayrı slot 30 için 0xFFFFE65B uygular. OldSro CICharactor::SetHwanMode aynı renkli CIGIDObject::SetTitle yolunu kullanır. Slot 31 ve by_chunk/chunk_0124.c içindeki FUN_009f7f00 ad şablonunu işler. Achievement için sabit ayrı renk doğrulanmadı. OldSro m_nameFont rengini korur. D penceresinde seçili satırın 0x40C49A43 kaplaması karakter etiketinden bağımsızdır.
- Yerel CIFTitleWnd::ComposeTitle, eksik yerelleştirmede düz ada dönen kayıtları da köşeli olmayan açılı ayraçlarla gösterir. Mevcut <Ünvan> korunur. Adın başta olduğu şablonda Ad <Ünvan> kullanılır. Bu, talep edilen yerel gösterim kuralıdır. TRSRO tüm metinler için ayraç zorlamaz. İş takma adı ve görünürlük seçenekleri korunur.
- TitleKeys, TitleVisibility, TitleButtons ve TitlePackets çevrimdışı testleridir. Oyun içinde D ile aç/kapat, açık bilgi penceresinde iki kez ESC, sohbet kutusunda D, Hwan ile birlikte Title aç/kapat ve isim renklerinin korunması kontrol edilmeli.

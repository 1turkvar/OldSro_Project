# VC8 bağımsız bellek ve kod kalitesi profili • 13 Aralık 2026

[İlk değerlendirme](../AnalizRaporu/2026-12-13_VC8_Bellek_Guvenligi_Degerlendirmesi.md) · [Kullanım ve sahiplik kuralları](../MEMORY_SAFETY_RULES.md) · [Profil testi](../tools/tests/test_memory_profile.py)

## Sonuç ve kapsam

Win32 VC++ 2005 SP1 (14.00.50727.762) için iki seçenek eklendi. Ana kaynak ağacında mevcut C01–C18 ve ConsignmentTrade çalışmaları korunarak denendi. Başlangıç karşılaştırması çalışan dizinin değişiklik öncesi haliyle yapıldı. Karşılaştırma yalnızca Git HEAD içeriğini esas almıyor.

| Komut | Çıktı dizini | Sonuç |
| --- | --- | --- |
| `build.cmd SAFETY=1 gateway global shard smc_userdata` | `build/safety` | 375/375 adım, çıkış 0 |
| `build.cmd SAFETY=1 gameserver client` | `build/safety` | 1.642/1.642 adım, çıkış 0 |
| `build.cmd SAFETY=strict gateway` | `build/safety-strict` | 86/86 adım, çıkış 0 |

**Sınırlar.** Sıkı kipte yalnızca GatewayServer derlendi. Diğer beş hedef için sıkı derleme başarısı iddia edilmiyor. Statik kalite kontrolü tüm proje üzerinde çalıştırılmadı. Cppcheck kurulu değildi. Üretim uygulamaları başlatılmadı. Canlı oyun, SQL ve servis testi yapılmadı.

## Tasarım ve dosyalar

- [targets.py](../targets.py#L89) SAFETY=1 ve SAFETY=strict için sabit dizinleri seçiyor. FAST veya OUT ile birlikte kullanımı ve bilinmeyen modları derlemeden önce reddediyor. IDE'nin mevcut Makefile hedefleri, [build.cmd](../build.cmd) ve uygulama kaynakları değiştirilmedi.
- [Ninja üreticisi](../tools/gen_ninja.py#L97) özel C derleme adımı dahil iki profildeki 2.464'er komuta /Od /RTC1 /GS /W4, SRO_MEMORY_CHECKS=1 ve güvenli CRT aşırı yükleme tanımını ekliyor. /O2, /GL ve /LTCG kullanılmıyor. /MT ve mevcut C++ /EHa ile NDEBUG seçimi korunuyor. Yalnızca strict kipinde /we4172 /we4700 /we4715 /we4789 zorunlu. VC8'in seçenekleri kabul etmesi her tanıyı üreteceğini garanti etmez.
- [Yayın koşulu](../tools/gen_ninja.py#L344) SAFETY çalışırken ana BinOut eşitlemesini çağırmıyor. Ayrı OUT seçmenin tek başına yetmediği önceki değerlendirmede belirlenmişti.
- [Common/SafeMemory.h](../Common/SafeMemory.h) tekil nesne ve dizi sahiplerini, sahiplik devrini ve ödünç görünümü sağlar. x86 boyut kontrolleri sahip başına 4, görünüm için 8 bayt doğruladı. Pooled nesneler, COM ve mesajlar mevcut iade sözleşmelerini kullanmaya devam eder. Önceki kod otomatik dönüştürülmedi.
- [Komut dosyası](../tools/check_memory_safety.cmd) yerel VC8 ortamını açar. [Python denetleyicisi](../tools/check_memory_safety.py) hedef grafiğini doğrudan üreticiden alır. Gerektiğinde --build ile seçili hedefleri derler. Harici süreçlere kaynak metnini veya derleme veritabanındaki ham komutları çalıştırma talimatı olarak iletmez.
- [.clang-tidy](../.clang-tidy) gereksiz tekrar, bildirim, kontrol akışı ve kopyalama için kalite kuralları kullanır. Yinelenen include hata sayılır. Bu seçim derin bellek açığı taraması yapmaz. İsteğe bağlı Cppcheck adımı yalnızca ön işlemci yapılandırmasını denetler.

## Test matrisi

| Deneme | Beklenen ve gözlenen |
| --- | --- |
| [C++03 test programı](../tools/tests/safe_memory.cpp) | VC8 derleme, bağlama ve program çıkışı 0. Erken dönüşte yıkım, aynı adresi tekrar verme, iki kez sıfırlama, release devri, dizi elemanı yıkımı ve sayaçların sıfıra dönmesi geçti. |
| SafeSpan | Boş görünüm, sabit dizi boyutu, const görünüm, son geçerli eleman ve try_get ile boyut sınırı ve size_t üst değeri geçti. Programı durduran operatör dalı çalıştırılmadı. |
| Dört olumsuz derleme | İki sahip türünün kopyalama yapıcısı ve ataması özel erişim nedeniyle C2248 verdi. Geçici birimler çalıştırılmadı ve kaldırıldı. |
| Python profil testleri | Beş test geçti. Release ve FAST bayrakları, çakışan modlar, yayın çağrısının engellenmesi, proje filtresi, komut çeşitleri, eksik araçlar ve süre aşımı kontrol edildi. |
| Clang-Tidy 18.1.8 | Yeni test örneği bir komutta geçti. Üç gerçek proje dosyasının beş komut çeşidi geçti. Aynı başlığı iki kez içeren geçici, geçerli C++ örneği readability-duplicate-include ile reddedildi. |
| Eksik Cppcheck | Varsayılan isteğe bağlı kipte atlandı. Zorunlu kipte araç yokluğu denetimi başarısız döndü. Gerçek Cppcheck sonucu yok. |

**Deneme sırasında düzeltilenler.** İlk Clang geçişi VC8 PlatformSDK winnt.h içindeki iki LONG* bildirimi ile Clang'ın volatile LONG* bildirimleri çakıştığı için başarısız oldu. Sadece Clang komutunda ilgili iki ada farklı isim verildi. SDK ve VC8 komutu değişmedi. Bu iki intrinsic için yerleşik Clang semantiği doğrulanmadı. Ayrıca ilk testte bütün C dosyalarının Release /GL dışında kaldığı varsayılmıştı. Başlangıç grafiğine göre yalnızca tools/dxguid_vc8.c istisna. Test beklentisi düzeltildi.

**Örneklem.** JMX_Library/BSLib/PoolSpinLock.cpp ve Common/Framework/ClientNetBase.cpp için ikişer farklı hedef, SilkroadOnline/Client/client/Data/EventData.cpp için bir hedef sınandı. Clang tarafı i686-pc-windows-msvc, C++98, MS uzantıları ve 14.00 uyumluluk sürümünü kullandı. C dosyaları ve ThirdParty ana birimleri statik örnekleme dahil edilmedi. Profil derlemesi bunları da içeriyor. Araç depo içindeki build/quality-tools altına kuruldu.

## Yalıtım doğrulaması

İlk değişiklikten önce ve sonra aynı toolchain ortamında Ninja üreticisinin sıralı derleme listesi, bütün derleme ve bağlama adımları ile hedef takma adları JSON olarak karşılaştırıldı. Her iki profilin de 2.464 komutlu grafiği aynı kaldı. SHA-256 değerleri aşağıda. Bunlar derleme tanımlarının özetleridir.

| Kip | Önce ve sonra ortak SHA-256 |
| --- | --- |
| Release | `ba0ec3b683d9502813998a1441dc439c8f20887e81e86921a436a307b2408ceb` |
| FAST | `e415ba2bed651df752f65c6255aecde8a2d709027be65a27cf3d25f718d042ff` |

Başlangıçta build/bin ve build/fast/bin altında toplam 62, ana BinOut'un Client_Bin, Server_Bin ve SMC_Bin dizinlerinde toplam 75 EXE, DLL ve PDB izlemeye alındı. İlk karşılaştırmada 137 dosya da aynıydı. Son karşılaştırmada 133 dosya değişmedi. Eşzamanlı FAST görevi altı GameServer birimini derleyip bağladı. build/fast/.ninja_log bu adımları gösteriyor. Değişen dört dosya FAST ve BinOut içindeki SR_GameServer.exe ve SR_GameServer.pdb kopyalarıdır. Ana BinOut FAST ile eşleşti. Güvenlik profili ikilisi ve sembolleri ayrı kaldı.

| GameServer | FAST ve ana BinOut ortak SHA-256 | SAFETY=1 SHA-256 |
| --- | --- | --- |
| EXE | `9CF383334D752EDEA4BB154906DBDDAE978BF7AC1D4AF2E0E43306D0CDE331F4` | `4482E530914466257D025ABB46E24C1F98048401B372E064F6E35B4F857A31CF` |
| PDB | `D79175F74BD8188180D7832BEC90BEDC36F862E18C590E72C6C41DE2BC514F56` | `730CD594C476D1CB843A2872310F9DAD023E33981D667C5027B445BE69BD5A87` |

Güncellenen altı kaynağı kapsamak için SAFETY=1 ile altı hedef tekrar istendi. build/safety-final.log içinde 7/7 adım tamamlandı. Son Ninja kuru çalışması `no work to do` döndürdü.

Bu görevde Release ve FAST için temiz üretim derlemesi başlatılmadı. İki profilin komut eşitliği, hedef ayarları, ayrı çıktı kökleri, yayın engeli ve mevcut dosya özetleri kontrol edildi. Başka bir FAST derlemesine müdahale edilmedi.

## Uyarılar ve yorum

| Günlük | Derleyici uyarı satırı | C4172 | C4700 / C4715 / C4789 |
| --- | ---: | ---: | --- |
| safety-first.log | 746 | 0 | 0 / 0 / 0 |
| safety-main.log | 60.213 | 5 | 0 / 0 / 0 |
| safety-strict-gateway.log | 106 | 0 | 0 / 0 / 0 |
| safety-final.log | 651 | 0 | 0 / 0 / 0 |

Sayılar günlükteki warning C satırlarını kapsar. Ortak başlıklar ve şablonlar her derleme biriminde tekrar sayılır. İlk iki derlemede 60.959 uyarı satırı görüldü. Bunlar benzersiz hata sayısı değildir. Özellikle C4100 ve C4127 tekrarları yoğun. Önceki değerlendirmedeki beş C4172 uyarısı sürdüğü için GameServer üzerinde strict kipinin geçmesi beklenmemeli. Mevcut uyarılar topluca kapatılmadı. Uygulama kodunun davranışı değiştirilmedi.

## Yeniden doğrulama

```bat
tools\check_memory_safety.cmd --vc8-only
tools\check_memory_safety.cmd
tools\check_memory_safety.cmd --build gateway --strict --source JMX_Library/BSLib/PoolSpinLock.cpp --source Common/Framework/ClientNetBase.cpp --source SilkroadOnline/Client/client/Data/EventData.cpp
call toolchain\env.cmd
python -I tools\tests\test_memory_profile.py
```

Yerel sonuçlar build/safety-reports altında vc8.json, fixture.json ve quality.json dosyalarında. Derleme günlükleri build/safety-first.log, build/safety-main.log ve build/safety-strict-gateway.log dosyalarında. Bu geçici çıktılar Git'e dahil edilmez.

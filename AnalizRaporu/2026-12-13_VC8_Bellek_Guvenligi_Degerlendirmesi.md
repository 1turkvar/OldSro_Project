# VC++ 2005 bellek güvenliği taslağı • 13 Aralık 2026

**Karar — Taslağı revize ederek uygulayın.** Mevcut Debug hedefi de optimize ediliyor. İstenen çalışma zamanı kontrolünü doğrudan eklemek derlemeyi durduruyor. Ayrıca dört uyarıyı birden hata yapmak mevcut GameServer derlemesini engelleyecek. İlk adım varsayılan çıktılardan ayrılmış bir deneme yapılandırması olmalı.

İnceleme `4e2d582` tabanlı güncel çalışma ağacına ve yerel 32 bit `cl 14.00.50727.762` derleyicisine dayanıyor. Kapsam teklif değerlendirmesi. Araç kurulmadı, hedef tanımları ve üretim kaynakları değiştirilmedi. Aşağıdaki tasarım önerileri uygulanmış özellikler değildir.

## 1. Projede gerçekte ne çalışıyor?

| Yerel kanıt | Gözlem | Karara etkisi |
| --- | --- | --- |
| [Çözüm](../OpenVSRO.sln#L2), [IDE tanımı](../ide/Client.vcxproj#L24), [ortak ayarlar](../ide/OpenVSRO.props#L3) | Git'te 0 vcproj, 42 vcxproj var. 42'si de Makefile. | IDE dosyalarına VCCLCompilerTool XML alanları eklemek gerçek derleyici komutlarını yönetmez. |
| [İstemci Debug](../ide/Client.vcxproj#L44), [derleme girişi](../build.cmd#L30), [hedefler](../targets.py#L87) | Debug, FAST=1 ile çalışıyor. FAST seçeneği /GL ve LTCG maliyetini azaltıyor. /O2, /MT, /EHa, /GS, /W3, /Z7 ve NDEBUG ortak. | FAST bir süre optimizasyonu. Debug etiketinin varlığı sınır kontrollerinin açık olduğunu kanıtlamıyor. |
| [Komut üretimi](../tools/gen_ninja.py#L226), [ortak bayraklar](../targets.py#L99), [özel C hedefi](../targets.py#L638) | build/fast/compile_commands.json içinde 2.464 komut, 1.901 farklı yol, 121 birden çok komutla derlenen yol var. 2.463 komutta /GS, /W3 ve NDEBUG açık. Tümünde /O2 var. /W4 ve /RTC1 yok. | tools/dxguid_vc8.c özel komutunda /GS açıkça yazılmamış. Buradan korumanın kapalı olduğu sonucu çıkarılamaz. Komut sayısı derlenmiş veya denetlenmiş dosya sayısı değildir. |
| [Derleme sonrası kopyalama](../tools/gen_ninja.py#L290) | Başarılı standart derleme BinOut eşitlemesi yapıyor. | Deneme profilinde ayrı OUT tek başına yeterli olmayabilir. Ana BinOut eşitlemesini de ayırın. |

## 2. Derleyici ve CRT kararı

Geçici, geçerli ve küçük bir C++ çeviri birimi yalnızca nesne dosyasına derlendi. Bir yerel diziye boyutu belirtilerek kısa metin kopyalandı. Deneme bitince geçici dosyalar kaldırıldı.

| Yerel VC8 denemesi | Sonuç |
| --- | --- |
| `/O2 /RTC1` | Çıkış 2, D8016. Seçenekler uyumsuz. |
| `/Od /RTC1` | Çıkış 0. Yürütme ve bağlama sınanmadı. |
| `/O2 /W4 /GS /we4172 /we4700 /we4715 /we4789 /D_CRT_SECURE_CPP_OVERLOAD_STANDARD_NAMES=1` | Çıkış 0. Seçeneklerin kabulü doğrulandı. Her uyarının bu sürümde üretilebildiği kanıtlanmadı. |

- **Yüksek öncelik.** [targets.py](../targets.py#L99) içinde ayrı, optimizasyonsuz bir deneme profili tanımlanmalı. /RTC1 çalışma sırasında etkilidir. Bu profil için bağlama, CRT uyumu ve test programının çalıştırılması ayrıca doğrulanmalı. FAST ve Release davranışı korunmalı. [Microsoft çalışma zamanı kontrolleri](https://learn.microsoft.com/en-us/cpp/build/reference/rtc-run-time-error-checks?view=msvc-170).
- **Yüksek öncelik.** Mevcut C01–C18 temiz kopyasının build/C18check/check.log günlüğünde beş C4172 kaydı var. Aynı günlükte C4700, C4715 ve C4789 görülmedi. Bu gözlem /W3 kapsamıyla sınırlı. /we4172 öncesinde dönüş sözleşmeleri ve çağıranların beklentileri incelenmeli. Uyarıları topluca susturmayın. Tam /W4 maliyeti henüz ölçülmedi.
- **Orta öncelik.** [Yerel CRT başlığı](../toolchain/msvc8sp1/VC/include/crtdefs.h#L430) aşırı yükleme seçeneğini varsayılan olarak 0 yapıyor. Derleyici boyutunu bildiği dizilerde desteklenen çağrıları yönlendirebilir. İşaretçiye dönüşmüş tamponlar, dinamik bellek ve her biçimlendirme işlevi için aynı güvence yok. Mevcut uyarı bastırma tanımlarıyla etkileşim ayrı ölçülmeli. [Microsoft güvenli şablon aşırı yüklemeleri](https://learn.microsoft.com/en-us/cpp/c-runtime-library/secure-template-overloads?view=msvc-170).

## 3. Harici analiz önerisinin sınırları

Bu oturumun PATH ortamında clang-tidy, clang-cl ve cppcheck bulunamadı. Sürüm, kural desteği ve proje başlıklarının ayrıştırılabilirliği doğrulanamadı. Kurulu araçların tüm bilgisayardaki envanteri çıkarılmadı.

- [Clang-Tidy belgeleri](https://clang.llvm.org/extra/clang-tidy/) ışığında başlık filtresi tanıların gösterimini sınırlar. Ana kaynakların seçimini veya SDK başlıklarının ayrıştırılmasını tek başına yönetmez. Proje köklerini açıkça seçmek ve üçüncü taraf dosyalarını kapsam dışında tutmak gerekir.
- MSVC uyumluluk sürümü tek başına x86 ABI, VC8 STL, SDK ve proje makrolarını yeniden kurmaz. [Komut veritabanındaki](../tools/gen_ninja.py#L226) hedefe özgü tanımları koruyun. Aynı kaynağın farklı sunucu ve istemci derlemelerini tek satıra düşürmek kapsam kaybettirebilir. C kaynakları için zorla C++98 seçilmemeli.
- [Cppcheck](https://cppcheck.sourceforge.io/manual.html) ve Clang farklı araçlardır. Aynı komut satırının ikisine de uygulanabileceği varsayılmamalı. Eksik araç, desteklenmeyen kural, ayrıştırma sorunu, zaman aşımı ve başarılı kontrol ayrı raporlanmalı. Hiçbir dosya incelenmediğinde başarı bildirilmemeli.
- İstenen uyarı politikası yalnızca seçilen tanıların önemini değiştirir. Biçim dizgileri, başlatılmamış veriler, özel havuzlar ve asenkron yaşam süresi için eksiksiz kapsama sözü verilmemeli. VC8 ve harici araçlara farklı kabul koşulları konmalı. Derleyicinin iki örnek hatayı da mutlaka yakalaması gerçekçi bir kabul şartı değil.

## 4. Sahiplik ve kodlama kuralları

| Öneri | Projeye uyarlama |
| --- | --- |
| ScopedPtr ve ScopedArray | C++03 içinde kopyalama ve atamayı kapatmak uygulanabilir. Tek nesne ile dizi sahipliğini ayırın. Sahipliğin devri, boş değer, aynı adresle sıfırlama ve erken dönüş davranışlarını belgeleyin. |
| Özel havuzlar | [Mağaza nesneleri](../SilkroadOnline/Client/client/Data/CRefShopTabData.cpp#L19) özel ayırıcı kullanıyor. [Shard mesajları](../SilkroadOnline/Server/SR_ShardManager/MainProcessServer.cpp#L43) ReleaseMsg gerektiriyor. Aynı delete sarmalayıcısını bu iki gruba uygulamayın. |
| SafeSpan | Ödünç görünüm sahibinin ömrünü uzatmaz. Boyut alanı ek depolama gerektirir. NULL yalnızca sıfır uzunlukta geçerli olmalı. Dinamik indeks için genel derleme zamanı garantisi verilemez. NDEBUG etkin FAST profilinde sıradan assert tek başına yetmez. |
| Başlatma ve silme | Geçerli değer biliniyorsa doğrudan başlatın. Diğer durumda NULL kullanın. Sahipsiz görünüm silinmemeli. Silme sonrası bir değişkeni sıfırlamak diğer takma işaretçileri geçersiz kılmaz. Silme makrosu zorunluluğunu sadece mevcut ham sahiplik geçişleriyle sınırlayın. |
| Sabit yerleşim | [GameTriggerAction](../SilkroadOnline/Server/SR_GameServer/GameTriggerAction.h#L64) gibi boyutu doğrulanan yapılarda üye değişimi ABI kontrolü gerektirir. Önce yerel kapsamları ele alın. Yeni sarmalayıcıların boyut ve kod üretimini x86 üzerinde ölçün. |
| Metin ve dönüşler | Yeni kodda boyut kontrollü CRT kullanımı ile yerel nesne adresi veya referansı döndürmeme kuralları uygun. Boyutun bayt mı karakter mi olduğunu ve hata dönüşünün nasıl işlendiğini belirtin. |

## 5. Uygulama kararı ve kabul sırası

1. Ana BinOut'a yazmayan, bağımsız bir deneme yapılandırması hazırlayın. Mevcut FAST ve Release ile aynı hedeflerin başlangıç sonuçlarını kaydedin.
2. /W4 sonuçlarını önce raporlayın. Dört seçeneğin VC8 sürümündeki gerçek etkisini ayrı doğrulayın. Bilinen beş C4172 kaydının davranışını korumadan genel hata zorunluluğuna geçmeyin.
3. IDE, komut satırı ve analiz araçları için hedef adı, kaynak yolu, derleme çeşidi ve araç sürümünü birlikte kaydedin. Önce küçük, geçerli bir modülde ayrıştırma uyumu ölçülmeli.
4. Sahiplik sınıflarını yerel nesnelerle sınırlı deneyin. Kopyalama yasağı, bir kez serbest bırakma, erken çıkış, dizi yıkımı ve görünüm sınırları için ayrı kabul sonuçları isteyin.
5. Mevcut çıktılar ve yapı yerleşimleri korunarak doğrulanan kontrolleri kademeli zorunlu kılın. C++03 üzerinde bu katmanlar Rust’ın ödünç alma denetimiyle aynı güvenceyi sağlamaz.

**Kapanış.** Bu değerlendirmede kasıtlı hatalı örnekler çalıştırılmadı. SafeMemory.h, .clang-tidy, tools/check_memory_safety.py ve MEMORY_SAFETY_RULES.md kurulmadı. Gerçekleştirilen ölçümler yerel seçenek uyumu, derleme komutu envanteri ve mevcut günlüklerin incelenmesidir.

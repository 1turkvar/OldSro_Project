# VC8 sahiplik ve kalite kuralları

Bu proje Win32, VC++ 2005 SP1 ve C++03 kullanır. [Sahiplik başlığı](Common/SafeMemory.h) yalnızca kullanıldığı kapsamı korur. Derleme profili mevcut işaretçileri otomatik olarak sarmalamaz.

## Profil seçimi

Komutlar depo kökünden Windows komut isteminde çalışır. Normal Python, Ninja ve VC8 kurulumu [kurulum belgesinde](docs/INSTALL.md) açıklanır.

| Komut | Sonuç |
| --- | --- |
| `build.cmd SAFETY=1 gateway` | Ayrı `build\safety` altında /Od /RTC1 /GS /W4 ile derler. |
| `build.cmd SAFETY=strict gateway` | `build\safety-strict` altında ayrıca /we4172 /we4700 /we4715 /we4789 kullanır. |
| `tools\check_memory_safety.cmd --vc8-only` | İki profilin komutlarını, nesne boyutlarını, sahipliği ve kopyalama yasağını kontrol eder. Harici araç çalıştırmaz. |
| `tools\check_memory_safety.cmd` | VC8 testlerini ve Clang-Tidy ile küçük örneği çalıştırır. |
| `tools\check_memory_safety.cmd --build gateway --strict --source Common/Framework/ClientNetBase.cpp` | Seçilen hedefi derler. Verilen kaynağın tüm proje derleme çeşitlerini kalite kontrolünden geçirir. |
| `tools\check_memory_safety.cmd --all` | Kapsamdaki tüm C++ dosyalarının komut çeşitlerini sırayla inceler. Büyük projede uzun sürer. |

- `--build` ve `--source` tekrarlanabilir. Hedef seçimi derlemeyi, dosya seçimi statik kontrolü belirler. Dosya belirtmezseniz yalnızca test örneği denetlenir. `--strict` için en az bir derleme hedefi gerekir.
- İki profil de ayrı Ninja ve komut veritabanı üretir. FAST veya OUT ile birleştirmeyin. SAFETY profillerinde otomatik BinOut eşitlemesi kapalıdır. Normal `build.cmd clean` bütün build klasörünü temizler. Bağımsız profil için yalnızca ilgili profilin clean komutunu kullanın.
- NDEBUG ve mevcut /MT, /EHa tercihleri korunur. /RTC1 sadece çalıştırılan yolları denetler. SRO_MEMORY_CHECKS ile SafeSpan sınır denetimi NDEBUG altında da etkin kalır. Standart Release ve FAST davranışını değiştirmek için genel proje bayrağı eklemeyin.
- Clang-Tidy 18.1.8 ile denendi. PATH, `--tidy` veya `build\quality-tools\clang_tidy\data\bin\clang-tidy.exe` kullanılır. Yerel araç kurulumu için `python -m pip install --only-binary=:all: --no-deps --target build\quality-tools clang-tidy==18.1.8` kullanılabilir.
- [.clang-tidy](.clang-tidy) C++03 kod kalitesi denetimleri seçer. Yinelenen include hata sayılır. SDK içindeki iki eski intrinsic bildirimi için yalnızca analiz komutunda isim uyarlaması yapılır. Analiz VC8 kod üretimini veya ABI doğrulamasını ikame etmez.
- Cppcheck PATH veya `--cppcheck` ile bulunursa yapılandırma denetimi çalışır. `--require-cppcheck` yokluğunu da hata sayar. `--timeout` her dış analiz çağrısının saniye sınırını belirler. Başarısız ayrıştırma, sıfır geçerli kaynak veya süre aşımı başarı sayılmaz.
- [Denetleyici](tools/check_memory_safety.py) gerçek hedef tanımlarını bellekte okuyarak çalışır. C ve ThirdParty ana birimleri dışarıda kalır. Çıktılar `build\safety-reports` altında vc8.json, fixture.json veya quality.json ve çalışmaya özgü günlüklerdir. Başarılı profil denetimi tüm bellek hatalarının yokluğunu kanıtlamaz.

## Geliştiriciler ve ajanlar için sözleşme

1. Normal tekil `new T` nesnesinin sahibi `ScopedPtr<T>`, `new T[n]` dizisinin sahibi `ScopedArray<T>` olsun. Sahipleri kopyalamayın. Henüz değer almayan ham işaretçiyi NULL ile başlatın. Geçerli değer varsa doğrudan başlatın.
2. `get()` ödünç verir. `release()` sahipliği devreder ve eski sahibi boşaltır. Kabulü başarısız olabilecek teslimlerde önce alıcının hata sözleşmesini okuyun. `reset()` önceki nesneyi doğru silme işlemiyle bırakır. Aynı adresi iki farklı sahip nesnesine vermeyin.
3. Havuz, COM, mesaj, dosya ve işletim sistemi kaynaklarını kendi iade işlevleriyle bırakın. MemCacheAlloc nesnesine sıradan delete uygulamayın. Eski elle silme kodunda sahip işaretçiyi hemen NULL yapın. Diğer ödünç işaretçilerin ömrü otomatik olarak uzamaz.
4. `SafeSpan<T>` yalnızca görünümdür. Uzunluk eleman sayısıdır. Sahibi bırakmadan veya diziyi yeniden ayırmadan önce görünümü kullanmayı bitirin. Okuma için `SafeSpan<const T>` kullanın. Dış girdilerde her profilde `try_get()` sonucunu denetleyin. Kontrol açıkken sınır dışı `operator[]` ve her profilde NULL ile pozitif boyut işlemi programı durdurur. `ScopedArray::operator[]` uzunluk saklamaz.
5. Yerel değişken veya geçici nesnenin adresini, referansını veya görünümünü döndürmeyin. Asenkron işte gerekli değeri kopyalayın veya açıkça sahiplik devredin. Nesne ömrü ve oturum kimliğini ayrı doğrulayın.
6. Yeni kodda strcpy, strcat ve sprintf kullanmayın. Kaynak ve hedef türüne uygun strcpy_s, strcat_s, sprintf_s veya proje yardımcısı kullanın. Kapasitenin birimini ve hata dönüşünü kontrol edin. Biçim dizgesi sabit olsun. Güvenli CRT aşırı yüklemeleri ham işaretçi kapasitesini tahmin edemez.
7. C_ASSERT ile doğrulanan sınıf, ağ paketi, havuz ve ikili arayüz yerleşimlerine sarmalayıcı eklemeden önce boyut ve alan sırasını doğrulayın. Yeni kullanımlarda yerel sahipliği tercih edin. Başlıklarda yıkım noktasında tam tür tanımını görünür kılın.

## Regresyon

```bat
call toolchain\env.cmd
python -I tools\tests\test_memory_profile.py
tools\check_memory_safety.cmd --vc8-only
tools\check_memory_safety.cmd
```

[Test programı](tools/tests/safe_memory.cpp) ağ, oyun veya veritabanı başlatmaz. [Profil testleri](tools/tests/test_memory_profile.py) yayın çağrısını taklit eder ve gerçek BinOut'a yazmaz.

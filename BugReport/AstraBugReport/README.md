# Astra · OldSro C++ incelemesi

**13 Aralık 2026 · Çalışma ağacı · Git tabanı `1639fdb`**

İlk düzeltme sırası rastgele eşya üretimi, kale sahibinin çözümlenmesi ve faturalama metninin yazılmasıdır. İlkinde grup ilerleyişi ve kapasite, ikincisinde eksik lonca, üçüncüsünde uzunluk alanı için ayrılan yer sorunlu. Aşağıdaki 15 bulgunun her birinde mevcut gövde, önerilen değişiklik ve kabul testi var. Son üç inceleme adayı için çalışma zamanı kanıtı gerekiyor.

## Kapsam ve kanıt

| Çıktı | İçerik |
|---|---|
| [Modül özeti](Moduller.csv) | 4.040 dosya, 875.643 satır. Dizin ve doğrudan üst düzey dosya bazında toplamlar. |
| [Sınıflar ve yapılar](Siniflar.csv) | 3.735 tanım adayı, dosya, satır aralığı, tür, ad ve taban sınıflar. |
| [Fonksiyonlar](Fonksiyonlar.csv) | 34.235 tanım adayı, dosya, satır aralığı, gövde uzunluğu ve karar sözcüğü sayısı. |
| [Mevcut BUG etiketleri](Etiketler.csv) | 906 yorum eşleşmesi, 593 farklı etiket metni. Aynı etiket birkaç noktada bulunabiliyor. Bazı etiketler serbest metin içeriyor. |
| [Bakım öncelikleri](Bakim.csv) | 200 satır ve üzerindeki 102 fonksiyon adayı, uzunluğa göre sıralı. |
| [Ayrıntılı inceleme](Bulgular.md) | 15 kaynak bulgusu, 3 inceleme adayı ve bakım önerileri. |

Tarama `Common`, `ShareCode`, `JMX_CommonServers`, `JMX_Library`, `JMX_ServerFramework` ve `SilkroadOnline` altında ripgrep tarafından listelenen 2.237 başlık, 1.786 CPP, 16 INL ve bir INC dosyasını kapsar. ShareCode altında bu uzantılarla kaynak bulunmadı. Arşivler, yama metinleri, dış kütüphane dizini, araç betikleri ve ikili dosyalar kapsam dışında. Çalışma ağacı kaydedilmemiş değişiklikler içerebilir.

Tree-sitter 0.27.0 ve C++ grameri 0.23.4 ile ön işlemci çalıştırılmadan tanım düğümleri sayıldı. İleri bildirimler sınıf toplamına girmez. Aynı adlı aşırı yüklemeler, koşullu derleme dalları ve iç içe tanımlar ayrı satır olabilir. Konum anahtarı dosya ve başlangıç satırıdır. CSV dosyaları UTF-8, ayraç noktalı virgül. KararNoktası sütunu kaynak metninde if, case, while, for ve catch geçişlerini sayar. Yorumlar bu yaklaşık ölçüyü etkileyebilir.

**Sınır.** 1.050 dosyada en az bir ayrıştırma uyarısı var. 439 fonksiyon ve 405 sınıf/yapı düğümü kendi içinde uyarı taşıyor. Makrolar ve MSVC uzantıları nedeniyle adlar ve sınırlar eksik ya da hatalı olabilir. Uyarı sütununda 1 bulunan satırlar kaynakla kontrol edilmeli. Envanter otomatik, ayrıntılı gövde ve çağrı incelemesi seçicidir. Sayımlar açık hata sayısı veya derleme sonucu olarak kullanılamaz.

**Etiket doğrulaması.** Örneğin [GS-2091 çevresindeki kod](../../SilkroadOnline/Server/SR_GameServer/SiegeFortressCommon.cpp#L1151) eski açıklamadan hemen sonra tek tırnakları çiftliyor. Bu nedenle bu etiketi eski gerekçeyle açık bulgular arasına eklemedim. [Önceki envanter](../README.md) farklı bir tarihe ve kapsama dayanıyor.

## Öncelik ve sınama

| Sıra | Bulgular | Önce yapılacak kontrol |
|---|---|---|
| Yüksek | A01–A04 | Eşya sayısının sınırı, seçilebilir kayıt kalmaması, eksik lonca ve yarım yazılan alan |
| Orta | A05–A12 | Veri dağılımı, kayıt sahipliği, kaynak ömrü ve kullanıcı denetimleri |
| Düşük | A13–A15 | Yinelenen yapılandırma, sayaç kapatma ve eski grafik yolu |

**Uygulanan kontroller.** Kaynak ve çağıranlar incelendi. CSV toplamları, etiket metinleri ve bağlantılar yerel olarak kontrol edildi. Python ile üç aritmetik karşılaştırma yapıldı. 257 sıralı indeks 8 bite indirgendiğinde 256 ayrı değer kaldı. Faturalama kırpma hesabı 100, 4090 ve 4094 başlangıçlarında 4097 son konumu verdi. Kaydırıcıda 0–100 aralığı ve 10 adımla 0, 20, 24, 50 girişlerinde dönüşüm öncesi formülün tamsayı sonuçları 5, 25, 29, 55 oldu. Bunlar kaynak ifadelerinin bağımsız hesaplarıdır. C++ çalışma zamanı, sunucu verisi ve canlı oyun doğrulaması bekliyor.

**Önerilen sıra.** Önce A01, A02 ve A05 için ortak bir grup seçimi testi kurun. Sonra A03 ve A04 için başarısız işlemde çıktının bütünlüğünü sınayın. Her düzeltme sonrasında ilgili x86 hedefi VC++ 2005 SP1 ile derleyin. Doğrulamada verinin kaynağını, beklenen sonucu ve gözlemi kaydedin.

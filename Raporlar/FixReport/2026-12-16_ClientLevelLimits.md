# Client · Kaynaktan düzenlenebilir seviye limitleri

16 Aralık 2026 · x86 VC++ 2005 SP1 · Canlı oyun testi bekliyor

[Çözüm yaması](ClientLevelLimits.patch) · [İstemci sınıfı](../SilkroadOnline/Client/client/Core/CClientLevelLimits.h#L19) · [Profil testi](../tools/tests/ClientLevelLimits.cpp) · [Koddan değiştirme testi](../tools/tests/ClientLimitOverrides.ps1)

## Düzenleme

CClientLevelLimits.h içindeki ApplySourceLimits fonksiyonu 22 alanı toplar. Değiştirmek istediğiniz satırda FromProfile yerine sayı yazın, ardından client hedefini yeniden derleyin. Örneğin yalnız beceri öğrenme görünümünü 50 ile sınırlandırmak için ilgili satırı şöyle değiştirin.

~~~cpp
SetLocal(p, LevelLimits::Skill, 50);
~~~

Teslim edilen kaynakta tüm satırlar FromProfile kullanır. Böylece yayınlanmış LevelLimits.dat geçerlidir. Dosya yoksa ortak varsayılanlar kullanılır. Dört ana tavanın varsayılanı 110. Yerel sayısal değerler dosya bulunsa da ilgili alanın önüne geçer. Geçersiz dosya veya geçersiz sayı birleşimi girişten önce reddedilir. Skill ≤ Mastery ≤ Player ve Pet ≤ Player koşullarını birlikte sağlayın. Aralıklar her satırın yanındadır.

Sunucunun ilerleme, ödül ve izin kuralları SR_Config tarafından yönetilmeye devam eder. Yerel ayar yalnız istemci kodunun o değeri kullandığı ekran ve kontrolleri değiştirir. Örneğin Player parti ilanı aralığını, Skill beceri görünümünü ve yükseltme düğmesini etkiler. Yalnız sunucunun değerlendirdiği eşikler istemcide izlenebilir. EXP ve pet EXP sunucu profiline bağlıdır. Koddan bir limiti artırmak sunucuda yeni hak vermez. Yerel değişiklikler 0x7001 girişindeki profil özetini veya 0x34A6 paket biçimini değiştirmez.

## İzleme ve doğrulama

Log/sro_client_*.log dosyalarında [LevelLimits] etiketiyle 22 değer, ortak varsayılan ve profil değeri görülebilir. Farklı yerel değerler source override olarak işaretlenir. 0x34A6 kaydında match, mismatch veya unknown görünür. PvP ve ücretsiz dirilme değerleri profil yüklenmeden önce sabitlenmek yerine kontrol sırasında okunur.

- 16 istemci kaynak dosyası, tek başlık ve iki test dosyası yamaya alındı. Taban 08d4d2e. CGInterface.cpp içindeki ilgisiz değişiklikler dışarıda tutuldu. git apply --cached --check geçti. Derlenen EXE çalışma ağacındaki diğer istemci değişikliklerini de içerir.
- VC8 çevrimdışı testinde dosyasız 110 ve sentetik 60 profili, her profil için 22 log değeri, eksik medya satırı, referans farkı, sunucu tavanı ve 0/12 baytlık giriş uzantısı doğrulandı.
- ClientLimitOverrides.ps1 ayrı dizinde sınıfın kopyasını Skill=50 ile derledi. 110 ve 60 profillerinde yerel 50 okundu, 51 gereksinimi reddedildi. Giriş özeti ve EXP tavanı değişmedi. Asıl kaynak ve BinOut profilleri bu testte kullanılmadı.
- Release komutu önce toolchain/env.cmd, ardından toolchain/ninja/ninja.exe -f build/build.ninja client. İlk geçişte NetProcessInInterface.cpp C4996 ve libvorbis C4244 uyarıları görüldü. Son yerel ayar değişiklikleri için Release yeniden derlendi.

## Canlı kabul

İstemci açılışında profil kaynağını ve 22 satırı, girişte sunucu tavanını, beceri ekranını, parti ilanını ve PvP ile dirilme eşiklerini kontrol edin. Oyun çalıştırılmadı.

## Release ve BinOut · 16 Aralık 2026 13:57:55

Son Release bağlantısı başarılı, Ninja kuru kontrolü güncel. İki hedef dosya özel erişimle açılabildi. Eski EXE ve PDB build/ClientLimitsBackup-20261216135755 dizinine yedeklendi. Yalnız bu iki dosya değiştirildi. PE x86 doğrulandı. EXE içindeki RSDS kimliği PDB ile eşleşti, GUID fff832f9-e8ae-4f30-b390-000442474ef7, age 6.

| Dosya | build/bin SHA-256 | BinOut/Client_Bin SHA-256 | Sonuç |
|---|---|---|---|
| sro_client.exe | 6620D48D35CEE9A926D2AE9EB5F47B6BEC90B29B03D041E5BD5003674BCC1B53 | 6620D48D35CEE9A926D2AE9EB5F47B6BEC90B29B03D041E5BD5003674BCC1B53 | Eşleşti |
| sro_client.pdb | 35C47740261CA8B982146DE9E2976C563FC63ABE4F4CE082509441DAC81AF0CE | 35C47740261CA8B982146DE9E2976C563FC63ABE4F4CE082509441DAC81AF0CE | Eşleşti |

İstemci ve sunucu LevelLimits.dat dosyaları değişmedi. İkisinin de SHA-256 özeti D2E0950DF4F0CF6ED4029223537F5373C1BBD6C94C21E64AD97EA15934BD0C2E. Dosya sürümü 3, dört ana tavan 60, Çin 180 ve Avrupa 120. Bu değerler dosyadan okundu. Çalışan sunucudaki değerler canlı testte kontrol edilmeli.

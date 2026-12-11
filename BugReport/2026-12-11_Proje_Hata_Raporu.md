# OldSro_Project hata raporu · 11 Aralık 2026

`main` dalındaki `22b9294` ve inceleme sırasında çalışma ağacındaki değişiklikler esas alındı. İnceleme, son istemci ve oyun sunucusu değişikliklerine, C++ ve Rust CertificationServer hedeflerine ve dağıtım akışına odaklandı. Önceki katalogdaki tarihsel kayıtlar, güncel kaynakta bu inceleme kapsamında tekrar doğrulanmadıkça sayıya alınmadı.

**Sonuç.** 8 bulgu var. İkisi geçici betik testiyle yeniden üretildi, altısı kaynak üzerinden doğrulandı. Bir bulgu mevcut `GS-2313` kaydıdır.

| Öncelik | Bulgu | Etki | Kanıt |
|---|---|---|---|
| Yüksek | [Dağıtım hatasında başarı bildirimi](#dagitim-kopyasi) | Eski ikililer yerinde kalabiliyor | Geçici betik testi |
| Yüksek | [Eski Rust CertificationServer çıktısı dağıtılıyor](#eski-cert) | Önceki yapıdan kalan ikili pakete giriyor | Geçici betik testi |
| Yüksek | [C++ CertificationServer dağıtıma girmiyor](#yerel-cert) | Yeni sunucu ve gerekli kaynak DLL'i pakette eksik | Kaynak |
| Yüksek | [Battle Arena başlangıcında boş nesne kullanımı](#arena) | Oyun sunucusunun çökme yolu açık | Kaynak, mevcut `GS-2313` |
| Orta | [DirectSound kurtarma döngüsü hata sırasında sonlanmıyor](#ses-dongusu) | Ses çalma çağrısı takılabiliyor | Kaynak |
| Orta | [Ses kurtarma yolunda hata dönüşleri göz ardı ediliyor](#ses-donusleri) | Yeniden doldurma başarısızken oynatma deneniyor | Kaynak |
| Orta | [Billing dinleyicisi açılmadan hizmet hazır bildiriliyor](#billing) | Billing kapalıyken certification çalışır görünüyor | Kaynak |
| Orta | [CI, main dalındaki push olaylarında tetiklenmiyor](#ci-main) | Otomatik derleme ve test çalışmıyor | Git ve iş akışı |

<a id="dagitim-kopyasi"></a>
## Dağıtım hatasında başarı bildirimi

`build_binout.bat`, `copy /Y` dönüşünü kontrol etmeden `[OK]` yazıyor. Kaynak eksik olduğunda `[EKSIK]` yazıp devam ediyor. Betik en sonda koşulsuz olarak `exit /b 0` ile bitiyor. Geçici bir kopyada hedef `sro_client.exe` kilitliyken Windows kopyalamayı reddetti. Betik `[OK] sro_client.exe` ve `Tamamlandi!` yazdı, `0` döndü ve eski hedef dosya yerinde kaldı. Aynı çalıştırmada diğer zorunlu ikililerin eksikliği de çıkış kodunu değiştirmedi.

Zorunlu ikililerin eksikliği veya kopyalama hatası sıfır dışı çıkış koduna dönüşmeli. `[OK]` yalnızca başarılı kopyadan sonra yazılmalı. [Sunucu kopyaları](../build_binout.bat#L67) · [İstemci kopyaları](../build_binout.bat#L82) · [Çıkış kodu](../build_binout.bat#L108)

<a id="eski-cert"></a>
## Eski Rust CertificationServer çıktısı dağıtılıyor

Betik `CERT_BUILT` değerini ayarlıyor. Kopyalama kararı sadece `tools/CertificationServer/target/release/CertificationServer.exe` dosyasının varlığına bağlı. Geçici testte PATH üzerinden Cargo'ya erişim kaldırıldı ve önceki bir derlemeyi temsil eden dosya bırakıldı. Betik Cargo adımının atlandığını bildirdi, eski dosyayı `BinOut/Server_Bin` içine kopyaladı ve başarıyla sonlandı.

Kopyalama, bu çalıştırmada başarıyla üretilen Cargo çıktısına bağlanmalı. Cargo yokken bir önceki ikilinin yanlışlıkla dağıtılmadığı doğrulanmalı. [Cargo adımı](../build_binout.bat#L45) · [Kopyalama kararı](../build_binout.bat#L75)

<a id="yerel-cert"></a>
## C++ CertificationServer dağıtıma girmiyor

`cert` hedefi C++ `CertificationServer.exe` ile `ServerFrameworkRes.dll` üretir ve `servers` bu hedefi çağırır. Buna karşın `sync_binout()` ve CI'ın `Servers` dosya listesi iki çıktıyı da atlıyor. `build_binout.bat` aynı EXE adı altında yalnızca Rust yolundaki dosyayı kopyalıyor. C++ sürümünü gerektiren temiz kurulumda paket bu iki dosyayı sağlamıyor. Framework, kaynak DLL'i yüklenemezse açılış hatası döndürüyor.

C++ ve Rust çıktıları, aynı dosya adının birbirini ezmeyeceği ayrı paket veya dizinlere alınmalı. C++ paketinde EXE ile DLL birlikte doğrulanmalı. [C++ hedefi](../targets.py#L283) · [BinOut listesi](../tools/gen_ninja.py#L258) · [CI dosya listesi](../.github/workflows/build.yml#L133) · [DLL yükleme](../JMX_ServerFramework/ServerFramework/ServerApp.cpp#L842)

<a id="arena"></a>
## Battle Arena başlangıcında boş nesne kullanımı

`FindArena()` bir kayıt bulunamadığında `NULL` döndürüyor. `BeginPlay()` bu dönüşü doğrulamadan `Set58()` çağırıyor. `Set58()` nesne alanına yazdığı için çağrıdan sonraki `if (pArena)` koruması geç kalıyor. `GS-2313` güncel çalışma kodunda hâlâ mevcut. Arena oluşturmadaki çalışma ağacı değişikliği dünya ve katman sırasını düzeltiyor ancak bu kontrolü eklemiyor.

Null kontrolü nesne çağrısından önce yapılmalı. Geçerli arena için başlangıç akışının korunduğu ayrı doğrulanmalı. [BeginPlay](../SilkroadOnline/Server/SR_GameServer/BattleArenaInfoFlag.cpp#L857) · [Set58](../SilkroadOnline/Server/SR_GameServer/BattleArenaInfo.cpp#L214) · [GS-2313](../docs/original-bugs/GS-2313.md)

<a id="ses-dongusu"></a>
## DirectSound kurtarma döngüsü hata sırasında sonlanmıyor

`CPrimSound::RestoreBuffer()`, `DSERR_BUFFERLOST` için 10 ms bekleyerek yeniden deniyor. Dıştaki `while (hr)` her sıfır dışı dönüşü yeniden deniyor. Başka bir hata sürekli döndüğünde çağrı beklemesiz döngüde kalabilir. `DSERR_BUFFERLOST` kalıcı olduğunda da süre sınırı bulunmuyor.

Kalıcı hatalar ile tekrar denenebilir durum ayrılmalı ve yeniden deneme sınırlandırılmalı. Canlı etki, ses aygıtı kaybı ve geri dönüşünde doğrulanmalı. [RestoreBuffer](../SilkroadOnline/Client/client/Audio/CPrimSound.cpp#L666) · [DirectSound hata sabiti](../ThirdParty/DirectX/DX90/Include/dsound.h#L1980)

<a id="ses-donusleri"></a>
## Ses kurtarma yolunda hata dönüşleri göz ardı ediliyor

`CPrimSound::Play()`, `RestoreBuffer()` ve `FillBufferWithSound()` sonuçlarını `< 0` ile kontrol ediyor. Bu yardımcılar başarısızlıkta `0` döndürüyor. Dolayısıyla kurtarma veya tampon doldurma başarısız olduğunda akış `ResetChannel()` ve oynatma denemesine devam edebiliyor. Aynı `FillBufferWithSound()` çağrısı oluşturma yolunda `!` ile doğru kontrol ediliyor.

Oynatma yolu, yardımcıların `0/1` dönüş sözleşmesini kullanmalı. Tampon kurtarma ve doldurma hatalarında oynatma çağrısına geçilmediği kontrol edilmeli. [Oynatma yolu](../SilkroadOnline/Client/client/Audio/CPrimSound.cpp#L212) · [Oluşturma yolu](../SilkroadOnline/Client/client/Audio/CPrimSound.cpp#L524) · [Doldurma dönüşleri](../SilkroadOnline/Client/client/Audio/CPrimSound.cpp#L585)

<a id="billing"></a>
## Billing dinleyicisi açılmadan hizmet hazır bildiriliyor

C++ `CCertificationServer`, `BillingServer_Start()` çağrısından önce sunucu durumunu `5` yapıyor. Dönüş değerini loglayıp koşulsuz `true` dönüyor. Yapılandırılmış billing portu bağlanamazsa certification açılışı başarılı görünüyor fakat billing dinleyicisi yok. Ayrıca `_beginthreadex()` sonucu denetlenmediği için iş parçacığı oluşmadığında billing tarafı da başarılı açılış yazabiliyor.

Yapılandırılmış billing için başarısızlık çağırana veya ayrı bir servis durumuna yansıtılmalı. Port ayarlanmadan billing'i kapalı çalıştırma davranışı korunmalı. [Certification açılışı](../JMX_CommonServers/CertificationServer/CertificationServer.cpp#L168) · [Billing dinleyicisi](../JMX_CommonServers/CertificationServer/BillingServer.cpp#L334)

<a id="ci-main"></a>
## CI, main dalındaki push olaylarında tetiklenmiyor

Yerel dal ve upstream `main` ve `origin/main` olarak doğrulandı. Build iş akışındaki push filtresi `branches: [master]` olduğu için `main` push'ları bu iş akışını tetiklemiyor. `workflow_dispatch` girişi mevcut.

Dal filtresi yayın politikasına göre ayarlanmalı. İş akışındaki yayın işi aynı tetikleyiciyi kullandığından, `main` üzerindeki otomatik test ve otomatik yayın koşulları birlikte gözden geçirilmeli. [Tetikleyici](../.github/workflows/build.yml#L34) · [Yayın işi](../.github/workflows/build.yml#L306)

## Derleme ve canlı doğrulama

- `build.cmd FAST=1 client gameserver` derlemeye başlamadan durdu. `python` PATH üzerinde bulunamadı.
- `cargo test --release --locked --offline --manifest-path tools/CertificationServer/Cargo.toml` başarılı. 40 test geçti, 2 özgün ikili karşılaştırma testi atlandı. Bu sonuç Rust modülünü kapsıyor.
- `build_binout.bat` kopyası geçici dosyalar ve taklit derleme adımıyla çalıştırıldı. Gerçek `BinOut` ikilileri bu testte kullanılmadı.
- Çalışma ağacındaki Battle Arena dünya/katman kaydı, Siege dünya tanıma ve hareket durdurma bildirimi değişiklikleri canlı oyunda doğrulanmayı bekliyor. DirectSound kurtarma ve C++ CertificationServer açılışı canlı test edilmedi.

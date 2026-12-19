# OldSro için Rust geçiş planı

19 Aralık 2026 · Git tabanı `6c7d691` · [Karar tablosu](migration_infographic.html) · [Kaynak envanteri](inventory.json) · [Ölçüm kaydı](migration_telemetry.json)

**Karar önerisi** — İlk teslim, iki klasördeki LevelLimits.dat dosyalarını karşılaştıran salt okunur bir Windows x64 aracı olsun. İkinci teslimde Global Item Linking verisini çevrimdışı çözen bir kütüphane geliştirilsin. İlk iki teslimde oyun süreçlerine DLL yüklenmesin. SMC tek yayıncı, GameServer tek oyun otoritesi olarak kalsın. Mevcut Rust CertificationServer ayrı bir değerlendirme hattında sınansın.

İlk pilotun getirisi, uyumsuz bir dağıtımı oyuncu girişinden önce yakalamak ve iki dilin aynı kararı verdiğini küçük bir veri kümesinde kanıtlamak. Mevcut C++ eşitlemesi zaten çalışıyor. Yeni denetleyici aynı dosyaları ikinci kez yazmayacak. Pilot otomasyon veya hata teşhisinde ek değer sağlamazsa C++ aracını koruyup Rust çalışmasını daha yüksek hacimli dosya denetimine kaydırın.

## 1. Mevcut durum ve doğrulanmış bulgular

İki farklı sayım yaptım. Git tabanı çalışma ağacını tanımlamaya yardımcı oluyor. Sayım sırasında grafik ve başka yerel değişiklikler vardı. Sonuçlar temiz bir commit arşivine ait değil.

| Ölçüm | Sonuç | Yorum |
|---|---:|---|
| Beceri tarayıcısı, yalnız SilkroadOnline | 3.388 dosya, 572.078 kod satırı | 164.198 yorum satırı. Aracın yorum/kod oranı %28,7. |
| En büyük dosya, iç içelik, ortalama işlev | 11.383 satır, 10 seviye, 320 satır | Düzenli ifade tahmini. C++ sözdizimi ağacı kullanılmadı. |
| İşaretçi ve durum kalıbı | 125.440 eşleşme | Tarayıcı sıradan üye erişimini de sayıyor. Bu değer hata adedi değildir. |
| Genişletilmiş Git sayımı | 4.170 dosya, 910.004 fiziksel satır | Boş satırlar, yorumlar, başlıklar ve testler dahil. Çalışan ikilinin boyutunu göstermez. |
| Yerleşim kontrolleri | 7.579 eşleşme | FIELD_OFFSET veya sizeof kullanan C_ASSERT kalıpları. Bir kısmı aynı satırda tekrarlanabilir. |

İkinci sayımda Git'in izlediği mevcut .c, .cpp, .h, .hpp, .inl ve .rs dosyalarını SilkroadOnline, JMX_CommonServers, JMX_Library, JMX_ServerFramework, Common, tools ve SRO_Engine_Tools altında saydım. ThirdParty, BinOut, SDK, SQL, Python ve PowerShell satırları hariç. [Envanterde](inventory.json) memory alanı memcpy, memmove, malloc, MemCacheAlloc, MemCacheFree ve delete sözcüklerini sayıyor. İki tablonun kapsamı farklı, toplamları birleştirilmemeli.

| Alt ağaç | Dosya | Fiziksel satır | Yerleşim kalıbı |
|---|---:|---:|---:|
| Client/client | 2.321 | 418.917 | 2.062 |
| SR_GameServer | 767 | 265.503 | 1.533 |
| JMX_CommonServers | 410 | 64.429 | 948 |
| JMX_Library | 240 | 46.981 | 634 |
| SR_ShardManager | 107 | 36.188 | 314 |
| ServerCommon | 52 | 27.354 | 1.317 |
| Client/Landscape | 68 | 12.768 | 409 |
| Client/Launcher | 72 | 11.347 | 209 |
| tools/CertificationServer | 16 | 3.852 | 0 |

**Mevcut Rust yatırımı.** [Cargo.toml](../../../tools/CertificationServer/Cargo.toml) Rust 2021, Tokio ve Tiberius kullanıyor. [targets.py](../../../targets.py#L291) içindeki cert hedefi C++ üretiyor. [Dağıtım kodu](../../../tools/gen_ninja.py#L299) aynı CertificationServer.exe adını Cert_Bin'e kopyalıyor. Dosya adı, hangi uygulamanın çalıştığını kanıtlamıyor. Yerel rustc ve cargo 1.100.1, kurulu hedef x86_64-pc-windows-msvc. Projenin VC8 x86 araç zinciri ayrı. [main.rs](../../../tools/CertificationServer/src/main.rs#L56) konsol tuşları, [logging.rs](../../../tools/CertificationServer/src/logging.rs#L129) konsol renkleri için iki unsafe blok içeriyor. [Gerçek ikili testleri](../../../tools/CertificationServer/tests/original_binaries.rs) varsayılan test çalıştırmasında atlanıyor. [Çökme raporlaması](../../../tools/CertificationServer/src/crash_report.rs#L36) testte kapalı tutulmalı. Mevcut Rust sunucusunu bu incelemede başlatmadım.

**Kaynakta görülen iki hata adayı**

| Kanıt | Etki ve doğrulama yöntemi |
|---|---|
| [SM-021](../../../SilkroadOnline/Server/ServerCommon/RefDataShop.cpp#L902) | Fiyat satırı new ile ayrılıyor. Anahtar yoksa erken dönüşte, mevcutsa ValidateCost sonrasında serbest bırakma görünmüyor. [ValidateCost](../../../SilkroadOnline/Server/ServerCommon/RefDataShop.cpp#L281) değerleri kopyalıyor. Referans verisini tekrar yükleyerek tahsis dengesini ölçün. Ömür yerelse yığın nesnesi yeterli. |
| [GS-202](../../../SilkroadOnline/Server/SR_GameServer/AsyncQuery.cpp#L631) | COS_OP_2 dalı, [yerel SQL tamponu](../../../SilkroadOnline/Server/SR_GameServer/AsyncQuery.cpp#L510) doldurulmadan [assign](../../../SilkroadOnline/Server/SR_GameServer/AsyncQuery.cpp#L725) satırına ilerleyebiliyor. Bu iş türünün canlı çağrıldığı doğrulanmadı. İzole testte desteklenmeyen işi kuyruğa girmeden reddetmeyi sınayın. |

Her iki bulgu statik incelemeye dayanıyor. C++ tarafında ayrı düzeltme ve testle ele alınabilir. Rust geçişini bekletmek veya hatalı çıktıyı uyumluluk kuralı yapmak gerekmez.

## 2. Hedef mimari ve adaylar

İlk aşamada bağımsız x64 komut satırı aracı, mevcut x86 ikililerle yalnızca dosya ve test verisi paylaşır. Her yeni Rust kökünde `#![forbid(unsafe_code)]`, modül başına yaklaşık 400 satır üst hedefi ve Cargo.lock kullanın. Bağımlılıklar ayrıca incelenmeli. Bu yönerge üçüncü taraf kodunun tamamına güvence vermez.

```text
SMC Publish → Server_Bin ve Client_Bin → salt okunur limit-check → dağıtım raporu
                                               ↓
                                         profile-core
Anonim test kayıtları → replay → itemlink-codec / rules / ddj-header
C++ referans çıktısı ───────────→ karşılaştırma → fark dosyası
tools/CertificationServer → ayrı test klasörü ve yalıtılmış servis ağı
```

| Sıra | Bugünkü kaynak ve işlev | Önerilen Rust karşılığı | Avantaj | Ana risk ve korunacak parça |
|---|---|---|---|---|
| 1 | [LevelProfileFile::Read](../../../SilkroadOnline/Server/ServerCommon/LevelProfileFile.h#L24), [Profile](../../../SilkroadOnline/Server/ServerCommon/LevelLimits.h#L34) | profile-core, limit-check | Sürüm farkını dağıtımdan önce açıklar. Küçük ve tekrarlanabilir. | Eksik dosya varsayılanını koru. Yayın, kilit, geri alma ve SQL onayı [SMC'de](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Config/LevelDistribution.h) kalsın. |
| 2 | [GlobalItemLink::Encode ve Decode](../../../SilkroadOnline/Server/SR_GameServer/GlobalItemLink.h#L13) | itemlink-codec | Uzunluk ve ikili veri sınırlarını tek yerde test eder. | İstemci metin kodlaması, geçersiz gövde ve uzunluk farkı. Sahiplik, önbellek, parşömen tüketimi ve yayın C++'ta. |
| 3 | [UIProfileFile::Read](../../../SilkroadOnline/UIProfileFile.h#L24), [server_cfg.py](../../../tools/server_cfg.py#L18) | config-audit | Paket öncesi profil, blok ve yinelenen anahtar kontrolü. | Yorum, kod sayfası ve satır sonları. İlk sürüm yazmaz. Python aracını değiştirmek zorunlu değil. |
| 4 | [DDJStream::Read](../../../SilkroadOnline/Client/client/Core/DDJStream.h#L37) | ddj-header, media-audit | Bozuk boyut ve kısa okumayı toplu taramada ayırır. | IFileManager, PK2 erişimi, D3D9 aygıtı ve GPU yaşam döngüsü korunur. Yalnız önceden çıkarılmış baytları oku. |
| 5 | [VipBuff::Tier](../../../SilkroadOnline/VipBuff.h#L12), [GreenBook zamanlayıcısı](../../../SilkroadOnline/Server/SR_ShardManager/MainProcess.cpp#L560), [SendPlayTime](../../../SilkroadOnline/Server/SR_ShardManager/ClientManagerWorld1.cpp#L137) | rules, replay | Eşikler ve gün değişimi sentetik saatle sınanır. | Sıra, zaman dilimi ve oturum kalıcılığı. Saat kaynağını girdi yap. SQL ve zamanlayıcı eski süreçte kalır. |
| 6 | [TacticsBudget::Hold ve Release](../../../SilkroadOnline/Server/SR_GameServer/TacticsBudget.h) | tactics-model | Son yuva yarışı, iptal ve çoklu çağrıyı yeniden oynatır. | İş adresi süreç dışına çıkamaz. Yalnız anonim sıra numarası kullan. Gerçek rezervasyon ve spawn GameServer'da. |
| Paralel | [Rust Cert](../../../tools/CertificationServer/src/lib.rs), [C++ Cert](../../../JMX_CommonServers/CertificationServer/CertificationServer.cpp) | Mevcut paketi değerlendirme | Süreç sınırı hazır. Yeniden yazım maliyeti düşük olabilir. | Kesinti etkisi yüksek. Servis sırası, oturum, faturalama ve DB davranışı doğrulanmadan ikame yok. |
| Sonraki | [F10 ve Item Chest](../../../SilkroadOnline/Server/SR_GameServer/GPackageItem.cpp#L1239), [fiyat maskesi](../../../SilkroadOnline/Server/ServerCommon/RefDataShop.cpp#L281) | pricing-model | Bakiye dağılımı ve negatif senaryolar bağımsız hesaplanabilir. | Çifte tahsilat ve teslim. Yalnız hesap karşılaştırması. SQL işlemi, kayıt sahibi ve teslim tek mevcut yolda kalır. |
| Ertele | Client UI, Macro, harita, D3D9, [dünya oluşturma](../../../SilkroadOnline/Server/SR_GameServer/GameWorld.cpp#L326), [asenkron işler](../../../SilkroadOnline/Server/SR_GameServer/AsyncQuery.h#L88), JMX ağ ve bellek havuzları | İlk planda taşıma yok | C++ optimizasyonları ve çalışan protokol korunur. | vtable, DWORD adresleri, FIELD_OFFSET, aygıt sıfırlama, zamanlama ve bellek sahipliği birbirine bağlı. |

**Sınır kararı.** Harici süreç her karede, her pakette veya her AI adımında çağrılmayacak. Toplu dosya denetimi ve çevrimdışı tekrar oynatma yeterli. İleride gerçek zamanlı entegrasyon gerekiyorsa önce toplu aktarım maliyeti ölçülmeli. Aynı sürece DLL için x86 hedef, ayrı bağlayıcı deneyi ve açık bir C arayüzü gerekir. Bu deney, güvenli Rust hedefinin dışında ayrı karardır. VC8 STL nesnesi, sınıf, allocator, C++ exception veya Rust panic sınırdan geçirilmez. Belleği ayıran taraf bırakır. x64 istemci dönüşümü ayrı değişiklik hattında yürütülür.

## 3. İlk API ve davranış sözleşmesi

[Gerçek C++ çağrısı](../../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Config/SR_Config.cpp#L183), SMC'nin etkin profili okuduğu koşulun ilgili parçası

```cpp
LevelLimits::Read(directory,active)
```

Önerilen aracın çağrı biçimi, henüz uygulanmadı

```text
limit-check compare --server BinOut/Server_Bin/LevelLimits.dat --client BinOut/Client_Bin/LevelLimits.dat
```

Önerilen Rust çağrı örneği

```rust
let server = read_profile(server_path)?;
let client = read_profile(client_path)?;
let differences = compare_profiles(&server, &client);
```

Girdi iki ayrı yol, çıktı kararlı sırada alan adı, eski ve yeni değer, sürüm ve doğrulama sonucu. Çıkış kodu önerisi 0 uyum, 1 fark, 2 bozuk biçim, 3 erişim hatası. Okuma durumu ile profil değerini ayrı tutun. Dosya yoksa mevcut Read varsayılanı kullanıyor. Erişim reddi veya bozuk dosya sessizce varsayılmamalı. Varsayılan dosyasız iki tarafı geçerli sayın. Tek tarafta varsayılan değerlerle fiziksel dosya bulunmasını ayrıca raporlayın.

**Dosya ile giriş paketi farklıdır.** [Image](../../../SilkroadOnline/Server/ServerCommon/LevelProfileFile.h#L18) ve iki yerel dosyada 104 bayt doğrulandı. Biçim, revizyon, referans, 22 değer ve özet olmak üzere 26 adet 32 bit alan var. Küçük uçlu tamsayıları açıkça okuyun. Rust struct belleğini dosyaya eşlemeyin. Aralıklar ve alan ilişkileri Profile::Valid ile, 32 bit taşmalı çarpma davranışı Digest ile aynı kalmalı. Mevcut özet yalnızca uyumluluk kontrolüdür.

[Karakter seçimi](../../../SilkroadOnline/Client/client/Scenes/CPSCharacterSelect.cpp#L1853) ve [hızlı giriş](../../../SilkroadOnline/Client/client/Environment/CPSQuickStart.cpp#L301) aynı WriteJoinProfile işlevini çağırıyor. [ShardManager](../../../SilkroadOnline/Server/SR_ShardManager/MainProcessUser.cpp#L160) özel profilde 12 ek bayt, varsayılanda 0 ek bayt bekliyor. Özel profil kararı yalnız revizyona bağlı değil. Yerel ekran geçersiz kılmalarını sunucu profiline karıştırmayın. İlk araç Media seviye verisini veya karakterin gerçekten giriş yaptığını doğrulamaz.

## 4. Doğrulama ve kabul

| Alan | Test verisi | Kabul koşulu |
|---|---|---|
| Profil | Her iki dosya eksik, 0/103/104/105 bayt, yanlış biçim, geçersiz aralık, aynı sürümde farklı değer, rev3 ve rev4, bozuk özet, varsayılan ve özel profil | C++ ile aynı etkin değer, ret sınıfı ve giriş alanları. İlk gerçek regresyon 180 → 240 Çin mastery değişikliği. |
| Item Linking | Boş gövde, sıfır baytları, 253/254/255 uzunlukları, kopuk blok, en büyük gövde ve bir fazlası, 3 ve 4 bağlantı | [Sınırlar](../../../SilkroadOnline/ItemLinkCommon.h#L39) katmanlara göre sınanır. Kodlanan baytlar, kabul/ret ve çözülmüş içerik birebir aynı. Boş gövde Decode için geçersiz. |
| DDJ | Eksik başlık, bildirilen boyut ve kapasite farkı, kısa okuma, normal veri | [ddj_stream](../../../tools/tests/ddj_stream.cpp) ile aynı sonuç. Cihaz ve gerçek arşiv testi ayrı. |
| Kurallar | VIP 0/1, 99/100, 299/300, 999/1000, 4999/5000 ve sıra 10/11. GreenBook 65.535/65.536, 79.200 ve 82.800 çevresi, gece yarısı, yeniden giriş ve kapalı mod | Tamsayı sonuçlarında sapma sıfır. Sınırın iki tarafı ve tam eşik ayrı kontrol. |
| İşler ve ödeme | Bir boş yer ve iki istek, iptal, yinelenen yanıt, karakter değişimi. Yetersiz Silk, alternatif bakiye, dolu çanta, tekli ve toplu | [PR 68–71 testleri](../../../tools/tests/OpenVSRO68_71.ps1) temel alınır. Rust karşılaştırıcısı SQL'e yazmaz ve teslim tetiklemez. |
| Cert | [Loopback](../../../tools/CertificationServer/tests/loopback.rs), kopma, yeniden bağlantı, servis kayıt sırası, sahte faturalama, izole test DB | Eski ve yeni süreç ayrı portlarda aynı sentetik akışı alır. Zaman ve bağlantı kimlikleri normalize edilir. Veritabanı etkileri ve hata sınıfları eşleşir. Gerçek sunucularla çift yazım yasak. |

Her modülde birim ve belge testleri, entegrasyon ve proptest çalıştırın. Önce gerçek vakalar, sonra modül başına 10.000 sabit tohumlu sentetik girdi. Bir kez üretilen aynı veri dosyasını iki uygulamaya verin. Tamsayı ve protokol için tolerans sıfır. İleride kayan nokta taşınırsa birim, tolerans ve yuvarlama kararını ayrı deneyle belirleyin. Bozuk girdilerde C++ tanımsız davranışını kopyalamayın. Onaylı farkları gerekçesiyle kaydedin.

Hedef yeni çekirdeklerde en az %95 dal kapsamı, sıfır Clippy uyarısı ve sıfır açıklanmamış fark. Satır kapsamını dal kapsamı yerine kullanmayın. Araç desteklemiyorsa eksik ölçümü açık bırakın. Her başarısız girdi küçük bir regresyon örneğine dönüştürülsün. Beş deneme veya 15 dakika sonunda çözülmeyen farkta aşamayı durdurun. Gerçek hesap, mesaj, ödeme veya bağlantı bilgisi test kaydına girmemeli.

## 5. Performans ve PGO

[VC8 referans programı](baseline.cpp) ve [ham sonuç](baseline.txt) · Her tur 100.000 Profile::Valid ve Digest işlemi, ardından 10.000 GlobalItemLink kodlama, çözme ve bayt karşılaştırması. İlk tur ısınma. Sonraki on turun ortancası **60,489 ms**, aralığı 60,337–60,641 ms. En yüksek süreç çalışma kümesi **5.398.528 bayt**. Son birikimli kontrol değeri `DC22ADE2`. Bu sayıya süreç başlangıcı, dosya okuma, oyun, SQL veya ağ dahil değil. İki işin toplamından tek işin süresi çıkarılamaz.

```bat
call toolchain\env.cmd
cl /nologo /O2 /MT /EHsc /I. /Fobuild\rust-baseline.obj /Febuild\rust-baseline.exe Raporlar\AnalizRaporu\Rust\baseline.cpp psapi.lib
build\rust-baseline.exe
```

| Aşama | Ölçüm ve karar |
|---|---|
| legacy_baseline | C++ x86 toplu süre ölçüldü. Pilot başlamadan profil ve kodlayıcıyı ayrı ölçün. CLI için disk ve süreç açılışını içeren ikinci ölçüm ekleyin. |
| safe_rust | Aynı girdi ve kontrol değeriyle Release ölçün. Aynı makinede grupları dönüşümlü koşturun. x64 ve x86 arasındaki farkı yalnız dile atfetmeyin. |
| soa_simd | Profil başına 104 baytta öncelik vermeyin. Ancak yoğun toplu tarama ölçümde darboğazsa veri yerleşimini deneyin. Çıktı eşitliği ve bakım maliyetine göre tutun. |
| pgo_lto | Ölçüm gerekçesi varsa temsili eğitim verisiyle profil üretin, llvm-profdata ile birleştirin, ayrı veriyle LTO ve PGO sonuçlarını karşılaştırın. A/B ve regresyonları yeniden çalıştırın. Kazanç yoksa sade sürüm kalsın. |

Hizmet denemesinde p50/p95/p99, CPU, en yüksek bellek, kuyruk uzunluğu ve hata oranını ölçün. Önerilen durdurma eşiği aynı yükte tekrarlanabilir %5 üzeri p95 gerilemesi veya tek bir yanlış ödeme, teslim ya da oturum kararı. Küçük CLI için hızdan önce doğruluk ve teşhis değerini değerlendirin. Rust karşılaştırması, hızlanma ve canlı yük ölçümü henüz yok.

## 6. Uygulama sırası ve geri dönüş

| Adım | Teslim ve sorumlu alan | Bitiş ve geri dönüş |
|---|---|---|
| 0 · Bu çalışma | Kaynak envanteri, mimari karar, C++ ölçümü ve riskler | Plan tamamlandı. Ürün kodu ve BinOut değişmedi. |
| 1 · Referans verisi | Araç ekibi temiz Git tabanını ve derleyici sürümlerini sabitler. Mevcut [profil](../../../tools/tests/LevelLimits.cpp), [istemci](../../../tools/tests/ClientLevelLimits.cpp) ve [dağıtım](../../../tools/tests/LevelDistribution.cpp) testlerinden sentetik dosyalar çıkarır. | Rev3 reddi, rev4 kabulü ve varsayılan giriş otomatik tekrarlanır. Üretim DB bağlantısı gerekmez. |
| 2 · İlk pilot | Ayrı tools/rust çalışma alanında profile-core ve limit-check. Ninja'da isteğe bağlı ayrı hedef, çıktı build/rust altında. | 10.000 örnek eşleşir. Önce yalnız rapor üretir. Hatalı uyarıda hedefi kaldırmak yeterli. C++ derlemesine Cargo zorunluluğu gelmez. |
| 3 · Dağıtım denetimi | SMC yayınından sonra paketleme adımında profil kontrolü. Bilinen temiz ve uyumsuz paketler ile deneme. | İki ardışık test dağıtımında yanlış ret yoksa paketlemeyi durdurma yetkisi verin. Sorunda rapor moduna dönün. Canlı giriş denetimi hep açık kalır. |
| 4 · Kodlayıcı ve varlıklar | ItemLink kıyaslama aracı, sonra DDJ ve UI dosya kontrolü. Her biri ayrı değişiklik. | Sınır verileri ve ölçüm karşılaştırması geçmeden sürece bağlamayın. Çıktıları silmek geri dönüş için yeterli. |
| 5 · Kurallar | VIP, GreenBook, ardından rezervasyon ve fiyat hesaplarını geçmiş olaylarla çevrimdışı çalıştırın. | Aykırı kararları sınıflandırın. Fazladan SQL, mesaj veya teslim yok. Gereksiz çift kod bakımına yol açıyorsa yalnız test verisini saklayın. |
| 6 · Cert kararı | Ayrı deneme klasörü ve test veritabanı. C++ ve Rust yapılandırma eşlemesi, kilitli Cargo bağımlılıkları, konsol unsafe blokları, günlük ve çökme raporu politikası incelenir. | Yük ve geri dönüş provası geçerse planlı bakımda tek yetkili süreç değiştirilebilir. Eski EXE, PDB, DLL ve yapılandırma seti saklanır. Hata halinde Rust sürecini kapatıp eski setle açın. |
| 7 · Yeniden değerlendirme | Gerçek bakım maliyeti ve performansa göre sıradaki modülü seçin. | İstemci veya tüm GameServer için peşin yeniden yazım kararı yok. x64 çalışması, oyun protokolü değişikliği ve Rust dönüşümünü tek sürüme koymayın. |

**İlk karar noktaları.** Kullanıcılara dağıtılan en eski Windows sürümü, build makinesinde x64 Rust bağlayıcısının kullanılabilirliği, ayrılmış Cert test ağı ve hangi ödeme örneklerinin anonimleştirilebileceği henüz doğrulanmadı. Bunlar ilgili devreye alma aşamasından önce netleşmeli. İlk okuma aracı için gerçek ödeme veya canlı oyuncu gerekmez.

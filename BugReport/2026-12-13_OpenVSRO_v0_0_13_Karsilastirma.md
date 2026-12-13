# OpenVSRO v0.0.13 ve OldSro_Project karşılaştırması

**İnceleme tarihi** 13 Aralık 2026, Türkiye saati.

OpenVSRO v0.0.13 ağırlıklı olarak GameServer, ShardManager ve ortak sunucu kütüphanelerini güncelliyor. OldSro’da doğrudan doğrulanan iki küçük düzeltme adayı başlatıcının devre dışı kaydırma oku ve AgentServer’ın çoklu oturum gönderim döngüsü. En geniş etkili aday, kısa arşiv okumalarının istemci ve NavMesh yükleyicilerine güvenli biçimde iletilmesi. OldSro’nun takas, Gori ve Greenbook değişiklikleri kendi akışlarıyla birlikte korunmalı.

## İncelenen sürümler ve paketler

| Kaynak | Sürüm |
| --- | --- |
| OpenVSRO önceki etiket | `v0.0.12` · `438cdc709afe55e323c835a49fc3a654b6e18c54` |
| OpenVSRO yeni etiket | `v0.0.13` · `2a0c19ed913bd0b3bad81407376251a4d9641213` |
| OldSro | `31c03c4fca3c55202a3dce669fe646831bbccadb` ve mevcut çalışma ağacı |

Kaynak `build/upstream/OpenVSRO-v0.0.13/` altında ilgili etikette. Beş resmi ZIP `build/upstream/OpenVSRO-v0.0.13-assets/` altında. SHA-256 değerlerinin tamamı GitHub Release API kayıtlarıyla eşleşti. ZIP içerikleri arşiv üzerinden okundu. Üst dizindeki, karşılığı ilgili `BinOut` klasöründe bulunan 14 EXE/DLL’nin SHA-256 özeti yerel karşılıklarından farklı. Bu ölçüm dosya kimliğini doğrular. Çalışma zamanı ve protokol uyumluluğu ayrı test gerektirir. [Sürüm](https://github.com/OpenVSRO/OpenVSRO/releases/tag/v0.0.13) · [Resmi paket özetleri](https://api.github.com/repos/OpenVSRO/OpenVSRO/releases/tags/v0.0.13).

| Resmi ZIP | Bayt | SHA-256 |
| --- | ---: | --- |
| CertificationServer | 2.081.469 | `efc0a61d81883954e1340a9b0bdaab218d4c3397f5eb1dbe1bbac81b688b0291` |
| Client | 4.812.467 | `78c6816cf52392597079ee92f3405084d3ca9b08a754ae598658614e8aa93e00` |
| GameServer | 2.197.418 | `16b37af61335691ead8292cb0f0740c5c91b88737a7ac3ed9148a8bdca3ef627` |
| Servers | 3.214.896 | `ab68d1516d9e02d2d278a86df808bea3373aac16ddf2935cda2d279189b83213` |
| SMC | 5.309.483 | `15f5a7ad8dce34ab79bace2cd3c0de97f21ae8e0440c6dd978b72bf888aa161e` |

## Değişiklik dağılımı

Etiketler arasında **288 commit**, **444 dosya** (440 değişiklik, 4 ekleme), **7.706 eklenen** ve **6.125 silinen** satır var. Aşağıdaki tablo aynı göreli yoldaki dosya içeriğinin karşılaştırmasıdır. Git blob kimlikleri kullanıldı ve çalışma ağacındaki CRLF satır sonları eşleşme kontrolünde dikkate alındı. `HEAD` ile çalışma ağacının sınıf toplamları aynı. İki etiketten de farklı dosyalar yerel değişiklik veya bağımsız düzeltme içerebilir. Bu grupta özellik durumu işlev bazında belirlenir. [Etiket farkı](https://github.com/OpenVSRO/OpenVSRO/compare/v0.0.12...v0.0.13).

| Alan | Yol sayısı | v0.0.12 ile aynı | v0.0.13 ile aynı | İkisinden de farklı | Aynı yol yok |
| --- | ---: | ---: | ---: | ---: | ---: |
| GameServer | 189 | 27 | 0 | 159 | 3 |
| ShardManager | 56 | 15 | 0 | 41 | 0 |
| ServerCommon | 29 | 10 | 0 | 19 | 0 |
| ServerFramework | 26 | 7 | 0 | 18 | 1 |
| BSLib / BSNet / NavMesh_new | 66 | 65 | 0 | 0 | 1 |
| Client / Launcher | 3 | 1 | 0 | 0 | 2 |
| Diğer | 75 | 33 | 1 | 39 | 2 |
| **Toplam** | **444** | **158** | **1** | **276** | **9** |

Tek aynı v0.0.13 dosyası `Common/Framework/PeerTable.cpp`. Yeni etiketteki düzeltme OldSro’da mevcut. Aynı yolu olmayan iki istemci dosyası yerelde `client/Core/` altında. OldSro geçmişi `3c31571` v0.0.12 aktarımını, `577ceaa` PR #26–#30 aktarımını ve `724c4b9` PR #32 istemci aktarımını içeriyor. [Yerel PeerTable](../Common/Framework/PeerTable.cpp#L60).

## Öncelikli bulgular

### 1. Launcher ve AgentServer

- **Launcher.** `CImgScrollBar::Draw` devre dışı durum için hâlâ `3` numaralı kareyi seçiyor. Upstream üç kareli dokuda geçerli olan `0` numaralı kareyi kullanıyor. Aynı commit’in `CPeerTable::Remove` düzeltmesi OldSro’da mevcut. Uyarlama adayı kaydırma çubuğu çizimindeki iki değer. [Yerel ImgScrollBar](../SilkroadOnline/Client/Launcher/ImgScrollBar.cpp#L120) · [Upstream `4296a8f2`](https://github.com/OpenVSRO/OpenVSRO/commit/4296a8f2).
- **AgentServer.** `CAgentMainProcess::OnMsg_220A` yerelde liste işaretçisini başarılı gönderimin ardından ilerletiyor. Boş oturum girdisinde `continue` bu ilerlemeyi atlıyor ve sıradaki geçerli alıcılar gönderiyi kaçırabiliyor. Upstream ilerlemeyi döngü güncellemesine alıyor. Boş giriş öncesi ve sonrasındaki geçerli oturumların birer gönderi aldığının doğrulanması yeterli bir hedefli regresyon testi olur. [Yerel AgentServer](../JMX_CommonServers/AgentServer/AgentMainProcess.cpp#L961) · [Upstream `988ba787`](https://github.com/OpenVSRO/OpenVSRO/commit/988ba787).

### 2. Arşiv okuma, istemci ve NavMesh

- **Arşiv.** OldSro `CPrim::CheckFileSignature` başlık sınırında `Refill` çağrısından sonra okunabilir bayt sayısını tekrar doğrulamıyor. `IModData::DeserializePayload` tek tek alanları okuyor ve son baytları okumadan önce bütün yükü doğrulamıyor. v0.0.13 sırasıyla 12 ve 28 bayt için `EnsureBuffered` kullanıyor. Yerel `CJArchiveFm` hâlâ v0.0.12 ile eş. `CJArchiveFm` hazırlığı ve taşınmış iki `Core/` çağırıcısı birlikte uyarlanmalı. [Yerel CPrim](../SilkroadOnline/Client/client/Core/CPrim.cpp#L144) · [Yerel IModData](../SilkroadOnline/Client/client/Core/IModData.cpp#L68) · [Upstream `e12ac894`](https://github.com/OpenVSRO/OpenVSRO/commit/e12ac894).
- **NavMesh.** Değişen 16 yolun tamamı yerelde v0.0.12 ile eş. Yeni sürüm kısa okumaları yükleyiciye hata olarak iletiyor, başarısız zindan yüklemelerini temizliyor, harita satırlarını ve etkinlik alanlarını kayıt öncesi doğruluyor. İkinci aşamada dikey yol, ortak üçgen ve doğrudaş kenar hesapları ayrıca kontrol edilmeli. Önerilen testler geçerli/kesik arşiv, normal dünya ve Donwhang mağarası, bölge açma ve etkinlik alanı kaydı. [Kısa okuma `31fceda8`](https://github.com/OpenVSRO/OpenVSRO/commit/31fceda8) · [Zindan `7482aff4`](https://github.com/OpenVSRO/OpenVSRO/commit/7482aff4) · [Harita `a68f5045`](https://github.com/OpenVSRO/OpenVSRO/commit/a68f5045) · [Geometri `6a001a15`](https://github.com/OpenVSRO/OpenVSRO/commit/6a001a15).

### 3. Oturum, dosya aktarımı ve işletim

- **BSNet / Framework.** Değişen 21 BSNet dosyası yerelde v0.0.12 ile eş. Yeni sürüm oturum yuvasının kapanış tamamlanmadan yeniden kullanılmasını engelliyor, gönderim sahipliğini ve yarım dosya aktarımını ele alıyor. Framework bekleyen mesajları bağlantı kapanışında bırakıyor ve relay opcode’unu koruyor. Framework dosyalarında yerel farklar bulunduğundan patch’ler birlikte okunmalı. Testler normal çıkış, kopma/yeniden bağlanma, aktarım yarıda kesildiğinde devam ve iki eşzamanlı oturumu kapsamalı. [Oturum `5d0f03af`](https://github.com/OpenVSRO/OpenVSRO/commit/5d0f03af) · [Aktarım `d4b9db3b`](https://github.com/OpenVSRO/OpenVSRO/commit/d4b9db3b) · [Bekleyen mesajlar `5925d34a`](https://github.com/OpenVSRO/OpenVSRO/commit/5925d34a).
- **DownloadServer / Gateway / MachineManager / SMC.** Kabul edilen indirme oturumlarının sayımı, reddedilen bağlantı olayının tüketilmesi, giriş kaynağı bulunmadığında hata işleme, yeniden başlatma yolunun doğrulanması ve SMC eklenti penceresi oluşturma hatasının iletilmesi ayrı bakım adayları. Her biri ilgili hizmet üzerinde kontrollü test edilebilir. [DownloadServer `4dd633eb`](https://github.com/OpenVSRO/OpenVSRO/commit/4dd633eb) · [Gateway `584f3ce2`](https://github.com/OpenVSRO/OpenVSRO/commit/584f3ce2) · [MachineManager `f0ae9e12`](https://github.com/OpenVSRO/OpenVSRO/commit/f0ae9e12) · [SMC `b9331c4a`](https://github.com/OpenVSRO/OpenVSRO/commit/b9331c4a).

### 4. GameServer / ShardManager ve yerel özellikler

- **Exchange ve Flea Market.** Upstream eşya/depo eşleşmesini sıkılaştırıyor, başarısız taşımaları geri alıyor ve altını bütün taşımalar tamamlanınca değiştiriyor. Takas kapanışında ilgisiz oturumları koruyor. OldSro çalışma ağacındaki `GS-371` / `GS-373` aynı hata sınıflarını `DealIt` ve `CloseTradeSession` üzerinden ele alıyor. İki uygulamanın SQL işi, geri alma ve kilit temizliği yolları ayrı inceleme gerektirir. OldSro’nun Flea Market ortak çağrısı ve mevcut Gori değişiklikleri karşılaştırmada korunacak bağlamdır. [Yerel Exchange raporu](../FixReport/2026-12-12_Exchange_GS371_GS373_Duzeltmesi.md) · [Upstream taşıma `30c79424`](https://github.com/OpenVSRO/OpenVSRO/commit/30c79424) · [Upstream kilitler `ccd75a3a`](https://github.com/OpenVSRO/OpenVSRO/commit/ccd75a3a).
- **Gori ve pet.** `a78db932` parti alıcılarını kontrol ediyor ve gacha loguna gerçek ödülü aktarıyor. OldSro’nun Gori düzeltmesi kupon kimliğini, ödül verisini, SQL yazım sırasını ve istemci envanter güncellemesini kapsıyor. Gacha ödül logu bağımsız aday. Ortak `GObjNPCNPC.cpp` ve `GObjCOS_Pet.cpp` dosyalarındaki yerel değişiklikler nedeniyle işlev bazında uyarlama gerekli. [Yerel Gori raporu](../FixReport/2026-12-12_Gori_Magic_Pop_Kupon_Takasi_Duzeltmesi.md) · [Upstream `a78db932`](https://github.com/OpenVSRO/OpenVSRO/commit/a78db932).
- **Görev, arena, Silk.** Görev teslimi ve geri alma, görev tekrarı, arena dünya/kat sırası ve Silk işlerinin oturumla eşleştirilmesi yeni sürümün başlıca sunucu bakım alanları. Arena dünya/kat işlemleri OldSro’da `577ceaa` ile daha önce ele alındığı için her çağrı noktası karşılaştırılmalı. Görev ve Silk düzenlemeleri kendi regresyon setleriyle test edilmeli. [Görev teslimi `41559d9b`](https://github.com/OpenVSRO/OpenVSRO/commit/41559d9b) · [Arena `6720a190`](https://github.com/OpenVSRO/OpenVSRO/commit/6720a190) · [Silk `e9c05f17`](https://github.com/OpenVSRO/OpenVSRO/commit/e9c05f17).
- **Greenbook ve Macro.** OldSro ShardManager `GreenBook` anahtarı ve istemci 32 bit süre sayacı yerel geliştirmedir. v0.0.13 etiket farkında Greenbook veya Macro’ya özel bir düzeltme belirlenmedi. Sunucu ve istemci modülleri güncellenirken giriş, süre güncelleme ve kullanıcıya özgü ayarların geri yüklenmesi birlikte sınanmalı. [Yerel ShardManager](../SilkroadOnline/Server/SR_ShardManager/MainProcess.cpp#L679) · [Yerel istemci](../SilkroadOnline/Client/client/Network/CNetProcessThird.cpp#L1451) · [Etiket farkı](https://github.com/OpenVSRO/OpenVSRO/compare/v0.0.12...v0.0.13).

## Paket ve kurulum farkları

OldSro’nun `build.cmd` dosyası x86 VC++ 2005 SP1 kullanıyor. Upstream ek olarak `DIFF=1` ile VC++ 14.43 istemci karşılaştırma çıktısı üretiyor. Bu yol ayrı bir derleme kipidir. Resmi paket notları sunucularda `SilkDataHashKey` ve `CertifyUserKey` yapılandırması ister. Notlar ayrıca resmi paketlerde çökme raporlamasının varsayılan olarak açık olduğunu ve minidump’ların karakter/hesap verisi içerebildiğini belirtir. OldSro kaynağında da çökme raporu başlatma kodu mevcut. Aktif `BinOut` ayarlarının durumu bu karşılaştırmada kontrol edilmedi. [Yerel build.cmd](../build.cmd#L18) · [Upstream `DIFF=1`](https://github.com/OpenVSRO/OpenVSRO/commit/7e736d7b) · [Sürüm ve yapılandırma notları](https://github.com/OpenVSRO/OpenVSRO/releases/tag/v0.0.13).

**Uyarlama sırası** İlk olarak Launcher ve AgentServer’daki iki dar kapsamlı hata. Sonra arşiv okuma zinciri ve NavMesh. Ardından BSNet/Framework oturum ve aktarım değişiklikleri. GameServer, ShardManager, Gateway ve SMC değişiklikleri yerel farkları olan işlevler üzerinden küçük gruplar hâlinde ele alınmalı.

**Doğrulama durumu** Etiketler, kaynak farkı, beş ZIP özeti ve 14 yerel ikili karşılaştırıldı. İnceleme sırasında ikililer çalıştırılmadı, kaynak kod derlenmedi ve `BinOut` güncellenmedi.

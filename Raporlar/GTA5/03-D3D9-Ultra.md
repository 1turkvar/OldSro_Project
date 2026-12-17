# D3D9 Ultra grafik profili

17 Aralık 2026 · x86 VC++ 2005 SP1 · Radeon RX 6650 XT

**Ayarlar → Graphic 1 veya Graphic 2 → Graphic Quality → Ultra → Apply.** Ultra listenin sonunda yer alır. İki oyun içi ayar penceresi desteklenir. Launcher değişmedi. Önceki profil otomatik olarak değiştirilmedi.

## Kalite ve maliyet

Ultra, High seviyelerinin tamamını kullanır. Kazanç, ayrıntılı gölgelerde ve su yansımalarında daha sık örnekleme, daha yüksek çözünürlüklü bloom ve FXAA'dan gelir. İnce kenarlarda yumuşama ve daha dar bir parlama görülebilir. D3D9On12 aynı kalite profilini kullanabilir.

| Hedef | D3D9 High | Ultra |
|---|---|---|
| Su renk ve derinlik | 512 × 512 | 1024 × 1024 |
| 10 karakter gölgesi | 128 × 128 | 256 × 256 |
| Bloom, iki ara doku | Her eksende 1/4, en çok 640 × 360 | Her eksende 1/2, en çok 1920 × 1080 |
| FXAA | Graphics.ini değerine bağlı | PS 3.0 destekli shader yolunda açık |
| Zemin filtresi | Donanım sınırına kadar 16× AF | Aynı |
| Efektler ve görüş | High | Aynı |

1920 × 1080 için tahmini ek hedef belleği **9,34 MiB**. Su için (1024² − 512²) × 6 bayt = 4,50 MiB, gölge için 10 × (256² − 128²) × 4 = 1,875 MiB, bloom için 2 × (960 × 540 − 480 × 270) × 4 ≈ 2,97 MiB. Hesap sürücü hizalamalarını ve geçici tahsisleri dışarıda bırakır. Bu değer ölçülen VRAM tüketimi değildir. 4K girişte bloom hedefleri 1920 × 1080 ile sınırlıdır.

Su yükseltmesi başarısız olursa çalışan hedef çifti korunur, çift yoksa 512 denenir. Gölge tahsisi başarısız olursa 128 denenir, o da başarısız olursa dairesel gölgeye dönülür. Bellek tükenmesi canlı olarak sınanmadı. Eski profil numaraları 0–4 ve 44 baytlık SDisplayConfig düzeni korunur. Ultra 5 olarak saklanır. Tekil kalite satırını değiştirmek Custom'a geçirir. FPS sınırı, VSync, instancing ve su önbelleğinin zamanlaması değişmedi. GPU doluluğu sahneye, CPU süresine ve kare sınırına bağlıdır.

## Doğrulama

- build.cmd FAST=1 client başarıyla tamamlandı. libvorbis başlığındaki C4244 uyarısı devam ediyor. BinOut/Client_Bin EXE ve PDB dosyalarının SHA256 değerleri derleme çıktısıyla eşleşti.
- tools/tests/world_post.cmd ve --on12 seçeneğiyle derlenen test Windows grafik oturumunda her iki yolda geçti. 320 × 180 sahnede bloom 80 × 45 ve 160 × 90, Ultra yansıma 1024 × 1024. 10 gölge hedefi 128 → 256 → 128. Piksel, durum geri yükleme, Reset, 4K boyut hesabı ve PS 2.0 kontrolleri geçti. Test 4K FPS ölçmedi.
- Ayrı FXAA=0 dosyasıyla High → Ultra → High geçişinde 0 → 1 → 0 doğrulandı. Gerçek ClientOptions okuma ve yazma koduyla geçici dosyada her iki profil için Ultra ve Custom geri okundu.
- Kaynaklar [profil](../../SilkroadOnline/Client/client/Core/SDisplayConfig.cpp), [uygulama](../../SilkroadOnline/Client/client/Core/CGame.cpp), [dünya](../../SilkroadOnline/Client/Landscape/MapEngine/SWorld.cpp), [efektler](../../SilkroadOnline/Client/Landscape/MapEngine/WorldPost.inl), [GPU testi](../../tools/tests/world_post.cpp).

## Canlı karşılaştırma

Giriş limanı, kalabalık şehir ve efektli savaşta aynı kamera, çözünürlük, VSync ve kare sınırını kullanın. Her profilde 15 saniye ısınma sonrasında 60 saniyelik üç kayıt alın. Ctrl+F11 panelinde GPU ve CPU kare süreleri, Present, draw call, FPS ve su boyutunu karşılaştırın. GPU kullanım yüzdesini ayrıca ekran kartı izleyicisinden alın. 60 FPS için kare bütçesi 16,67 ms. CPU süresi baskınsa ek GPU işi FPS artışı sağlamayabilir. High'a dönüşte gölge ve su boyutlarını, pencere geçişinden sonra görüntüyü ve yeniden açılışta seçimi doğrulayın. Canlı FPS ve kullanım yüzdesi henüz ölçülmedi.

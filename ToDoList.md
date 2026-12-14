# OldSro_Project hata takip listesi

**Son güncelleme** 13 Aralık 2026

**Açık** Kaynakta görülen ve düzeltmesi bekleyen hata. **İncelenecek** OldSro’da karşılığı henüz doğrulanmamış bildirim. **Çözüldü** Kod düzeltmesi kayıtlı. Canlı doğrulama durumu ayrıca yazıldı.

## Açık hatalar

| Öncelik | Bileşen | Hata ve beklenen düzeltme | Durum |
| --- | --- | --- | --- |
| Yüksek | Old Exchange | Eşyanın teklif yuvasına eklenmesi canlı oyunda doğrulandı. Tam takas sonrası eşya sahipliğinin SQL’de doğrulanması bekliyor. [Deneme kaydı](FixReport/2026-12-13_Old_Exchange_Esya_Ekleme.md) | SQL doğrulaması açık |
| Yüksek | BSNet | `BSNET-002` — Kısa mesaj okuması bazı işleyicilerde süreç kapanmasına yol açabiliyor. Alanlar okunmadan önce sınır denetimi yapılmalı. [Kaynak](JMX_Library/BSNet/Msg.h#L119) | Açık |
| Yüksek | AgentServer | `AS-001` — Tamamlanan iletinin dağıtımdan önce haritadan çıktığı ve dağıtım sonunda bırakıldığı görüldü. [Kaynak](JMX_ServerFramework/ServerFramework/ServerProcessMain.cpp#L736) | Canlı doğrulama bekliyor |
| Orta | ShardManager · Karakter lobisi | Karakter işlemlerinde istek biçimi tam doğrulanmıyor. Geçersiz eylem normal protokol reddine yönlendirilmeli. [Kaynak](SilkroadOnline/Server/SR_ShardManager/MainProcessUser.cpp#L428) | Açık |
| Orta | GameServer · Mastery | `GS-1390` — Tek seviye sınırı ve SP kesintisi çevrimdışı sınandı. B02 sonrası yeniden girişte SQL seviyesini ve SP’yi karşılaştırın. [Kaynak](SilkroadOnline/Server/SR_GameServer/ZoeZoeRnd.cpp#L7775) | Canlı doğrulama bekliyor |
| Orta | GameServer · Magic Stone | `GS-771`, `GS-772` — Asimilasyon yanlış sihirli parametreyi seçebiliyor. Seçim indeksi güncel eşya sınırlarına göre doğrulanmalı. [Kaynak](SilkroadOnline/Server/SR_GameServer/Enchant_EnchantAvatarItem.cpp#L506) | Açık |

## Çözülen hatalar

| Bileşen | Hata | Durum ve çözüm tarihi | Doğrulama |
| --- | --- | --- | --- |
| GlobalManager · P1 | Astra [C01](FixReport/2026-12-13_Astra_C01_C18.md#C01) · Relay giriş mesajının çift bırakılması | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| GlobalManager · P1 | Astra [C02](FixReport/2026-12-13_Astra_C01_C18.md#C02) · Ceza bitiminde silinen iterator | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| GatewayServer · P1 | Astra [C03](FixReport/2026-12-13_Astra_C01_C18.md#C03) · Bilinmeyen shard sayacı | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| GlobalManager · P1 | Astra [C04](FixReport/2026-12-13_Astra_C01_C18.md#C04) · Sıfır kapasite ile doluluk hesabı | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| GameServer · P1 | Astra [C05](FixReport/2026-12-13_Astra_C01_C18.md#C05) · Eksik partiyle dünya girişi | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| GameServer · P1 | Astra [C06](FixReport/2026-12-13_Astra_C01_C18.md#C06) · Point ve Flag arena referansları | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| Client · P1 | Astra [C07](FixReport/2026-12-13_Astra_C01_C18.md#C07) · Mağaza tablo bağlantıları | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| Client · P2 | Astra [C08](FixReport/2026-12-13_Astra_C01_C18.md#C08) · Kişisel ve lonca deposu miktarı | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| GlobalManager · P2 | Astra [C09](FixReport/2026-12-13_Astra_C01_C18.md#C09) · Silk sorgusunda sık yeniden deneme | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| ShardManager · P2 | Astra [C10](FixReport/2026-12-13_Astra_C01_C18.md#C10) · Shard yanıtının yerel referansı | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| GameServer · P2 | Astra [C11](FixReport/2026-12-13_Astra_C01_C18.md#C11) · Trigger eyleminin parametre sahipliği | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| ShardManager · P2 | Astra [C12](FixReport/2026-12-13_Astra_C01_C18.md#C12) · Akademi buff kaydının yanlış tabloya iadesi | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| SR_UserData · P2 | Astra [C13](FixReport/2026-12-13_Astra_C01_C18.md#C13) · Referans yükleyicisinin erken dönüşleri | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| ShardManager · P3 | Astra [C14](FixReport/2026-12-13_Astra_C01_C18.md#C14) · Olay günlüğünde eski açıklama | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| GameServer · P3 | Astra [C15](FixReport/2026-12-13_Astra_C01_C18.md#C15) · Yakın hedef çiziminde ilk nesnenin tekrarı | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| SR_UserData · P3 | Astra [C16](FixReport/2026-12-13_Astra_C01_C18.md#C16) · Pet durum metni ve 64 bit deneyim | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| SR_UserData · P3 | Astra [C17](FixReport/2026-12-13_Astra_C01_C18.md#C17) · Irk bazında seçenek grupları | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| Client · P3 | Astra [C18](FixReport/2026-12-13_Astra_C01_C18.md#C18) · Destek formunda uyarı sonrası onay | **Çözüldü · 2026-12-13** | Çevrimdışı kontrol geçti. Canlı test bekliyor. |
| İstemci · Kaynak | Astra `B01` · Model yüklenemeyince assert ile kapanma | **Çözüldü · 2026-12-13** | Dosya, dizin, arşiv ve aşama logu. Harp ana modeline dönüş. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_B01_B12.md) |
| GameServer · Mastery | Astra `B02` · Kuyruk reddinde seviye ve SP ayrışması | **Çözüldü · 2026-12-13** | Başarı yanıtında tek uygulama. Ret, tekrar ve gecikme kontrolü. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_B01_B12.md) |
| İstemci · Mastery | Astra `B03` · Artış ve iadede eksik yerel kayıt | **Çözüldü · 2026-12-13** | İki işleyicide eksik ve mevcut kayıt sınandı. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_B01_B12.md) |
| AgentServer | Astra `B04` · AS-006 · İletiyi iki kez bırakma | **Çözüldü · 2026-12-13** | Gönderim ve rota yokluğu sınandı. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_B01_B12.md) |
| ServerCommon | Astra `B05` · SM-082 · Bilinmeyen eşya etiketi | **Çözüldü · 2026-12-13** | Hatalı satırın tamamı reddediliyor. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_B01_B12.md) |
| İstemci · Gori | Astra `B06` · Eski yanıtın yeni seçimi sıfırlaması | **Çözüldü · 2026-12-13** | Bekleyen istek kapanışta korunuyor. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_B01_B12.md) |
| GameServer · Gori | Astra `B07` · Belirsiz SQL sonucu ve tekrarlı teslimat | **Çözüldü · 2026-12-13** | Aynı işte tek uygulama, belirsiz sonuçta yeniden giriş. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_B01_B12.md) |
| SMC | Astra `B08` · SMC-002 · Yarım iletinin ve pencereye devrin yönetimi | **Çözüldü · 2026-12-13** | Yeniden başlatma ve tamamlanma sınandı. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_B01_B12.md) |
| GameServer · Navigasyon | Astra `B09` · GS-1033 · Hatalı veya yinelenen harita kaydı | **Çözüldü · 2026-12-13** | Geçici sahip ve boyut denetimleri. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_B01_B12.md) |
| GlobalManager | Astra `B10` · GM-026 · Sorgu hatasında geçici liste ve satırlar | **Çözüldü · 2026-12-13** | Başarılı devir ve erken çıkış sınandı. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_B01_B12.md) |
| ServerFramework | Astra `B11` · FWAPP-016 · Servis kaldırma hatasında açık tanıtıcılar | **Çözüldü · 2026-12-13** | Başarı ve hata için iki kapanış doğrulandı. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_B01_B12.md) |
| MachineManager | Astra `B12` · Sayaç eklemede yanlış sonuç ve tekrarlı kayıt | **Çözüldü · 2026-12-13** | Geçersiz indeks, ekleme hatası ve tekrar sınandı. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_B01_B12.md) |
| GlobalManager | Astra `A04` (`GM-019`) — Faturalama metni için uzunluk alanı hesaba katılmıyordu | **Çözüldü · 2026-12-13** | 54 sınır testi geçti. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_A04_A06_A15.md) |
| GameServer | Astra `A06` (`GS-810`) — Reddedilen üretim girdileri bellekte kalıyordu | **Çözüldü · 2026-12-13** | Ret, kabul ve ekleme hatası geçti. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_A04_A06_A15.md) |
| GameServer | Astra `A07` (`GS-2712, GS-3413, GS-2314`) — Üç koşul iki kez başlatılıyor ve parametreler sızıyordu | **Çözüldü · 2026-12-13** | 100 yükleme ve çift temizleme geçti. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_A04_A06_A15.md) |
| ShardManager | Astra `A08` (`SM-160`) — Kale yayınında hazırlanan ileti yerine gelen ileti gönderiliyordu | **Çözüldü · 2026-12-13** | 4 türde başarı ve ayırma hatası geçti. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_A04_A06_A15.md) |
| MachineManager | Astra `A09` (`MM-002`) — Başlatılan modülün işlem ve iş parçacığı tanıtıcıları açık kalıyordu | **Çözüldü · 2026-12-13** | 20 tekrarda iki tanıtıcı da kapandı geçti. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_A04_A06_A15.md) |
| ServerFramework | Astra `A10` (`FWUTIL-005`) — İzleme iş parçacığının kapanışında tanıtıcılar temizlenmiyordu | **Çözüldü · 2026-12-13** | 100 başlatma ve çift durdurma geçti. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_A04_A06_A15.md) |
| SMC | Astra `A11` (`SMCSH-001`) — Sekme yerleşiminde GDI kaynakları birikiyordu | **Çözüldü · 2026-12-13** | 100 tampon boyutu değişikliği geçti. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_A04_A06_A15.md) |
| İstemci | Astra `A12` (`CL-1302`) — İki kaydırıcı adım değerine yuvarlamıyordu | **Çözüldü · 2026-12-13** | 408 kontrol geçti. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_A04_A06_A15.md) |
| ServerFramework | Astra `A13` (`FWDATA-003`) — Yinelenen grup kimliğinde IP kümesi sızıyordu | **Çözüldü · 2026-12-13** | Üç satırdan iki küme geçti. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_A04_A06_A15.md) |
| MachineManager | Astra `A14` (`MM-001`) — PDH sorgusu yanlış tanıtıcıyla kapatılıyordu | **Çözüldü · 2026-12-13** | 100 sorgu çevrimi geçti. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_A04_A06_A15.md) |
| İstemci | Astra `A15` (`CL-0930`) — DirectDraw başvurusu serbest bırakılmıyordu | **Çözüldü · 2026-12-13** | COM taklidiyle çift kapanış geçti. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Astra_A04_A06_A15.md) |
| GameServer · Kale | Astra `A03` (`GS-2810`) — Kale sahibi lonca kaydı eksikken bildirim yazımında çökme | **Çözüldü · 2026-12-13** | GameServer derlendi. 48 çevrimdışı senaryoda 96 kale satırı doğrulandı. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_A03_GS2810_Kale_Lonca_Kaydi.md) |
| GameServer · Rastgele drop | Astra `A01` kapasite aşımı, `A02` (`GS-3130`) aday tükenmesi ve süresiz seçim, `A05` büyük grup indeks çakışması | **Çözüldü · 2026-12-13** | GameServer derlendi. 26 çevrimdışı C++ senaryosu ve 768 indeks kontrolü geçti. Canlı test bekliyor. [FixReport](FixReport/2026-12-13_Drop_A01_A02_A05.md) |
| GameServer · Open Market | `GS-330`–`GS-333` — Eksik istek sahibi ve kayıt, erken kayıt devri, yarım kalan ilan verme, geri çekme ve tahsilat | **Çözüldü · 2026-12-12** | GameServer derlendi. 12 çevrimdışı C++ ve 12 yerel SQL Server senaryosu geçti. Canlı test bekliyor. [FixReport](FixReport/2026-12-12_Open_Market_GS330_GS333_Duzeltmesi.md) |
| GameServer · Exchange | `GS-371`, `GS-373` — Bellek içi kısmi aktarım, SQL’de kısmi eşya/altın kaydı ve taraf dışı kapatma isteğinde takas kaydının silinmesi | **Çözüldü · 2026-12-12** | GameServer derlendi. 18 çevrimdışı C++ ve 9 yerel SQL Server senaryosu geçti. Canlı takas ve yeniden giriş doğrulaması bekliyor. [FixReport](FixReport/2026-12-12_Exchange_GS371_GS373_Duzeltmesi.md) |
| AgentServer / ShardManager | IWA karakter lobisi bağlantı kesme açığı | **Çözüldü · 2026-12-12** | 37 çevrimdışı kontrol geçti. AgentServer ve ShardManager `BinOut` kopyaları doğrulandı. Canlı test bekliyor. [FixReport](FixReport/2026-12-12_IWA_Cikis_Oturumu_Duzeltmesi.md) |
| AgentServer / ShardManager / GameServer | Yetkisiz canavar ve NPC çağırma | **Çözüldü · 2026-12-12** | Üç x86 hedefi derlendi. 30 çevrimdışı kontrol geçti. Canlı test bekliyor. [FixReport](FixReport/2026-12-12_Canavar_Cagirma_Yetki_Duzeltmesi.md) |
| GameServer | Avatar MagOpt NPC yetkisi, kategori ataması ve mevcut seçenek denetimi eksikliği | **Çözüldü · 2026-12-12** | 11 çevrimdışı kontrol geçti. Berserk düzeltmesiyle aynı EXE `BinOut`’a aktarıldı. Canlı test bekliyor. [FixReport](FixReport/2026-12-12_Avatar_MagOpt_Duzeltmesi.md) |
| GameServer | Berserk üzerinden dokunulmazlık ve görünmezlik | **Çözüldü · 2026-12-11** | 2026-12-12’de mesaj boyutu denetimi eklendi. 267 çevrimdışı kontrol geçti ve EXE `BinOut`’a aktarıldı. Canlı test bekliyor. [İlk yama](FixReport/SR_GameServer_Berserk_Invisible_Fix.md) · [Son doğrulama](FixReport/2026-12-12_Berserk_Dokunulmazlik_Dogrulamasi.md) |
| GameServer | Kale tanıtım metninde SQL enjeksiyonu | **Çözüldü · 2026-12-11** | Tanıtım alanı için kaynak düzeltmesi ve derleme raporu mevcut. [FixReport](FixReport/SR_GameServer_SiegeFortress_SQL_Injection_Fix.md) |
| GameServer | Exchange ile beceri ve animasyon iptali | **Çözüldü · 2026-12-11** | Ticaret işlemi başarı kontrolünden sonra karakter eylemleri durduruluyor. [FixReport](FixReport/SR_GameServer_Exchange_Skill_Cancel_Fix.md) |
| GlobalManager / ShardManager / GameServer / İstemci | Greenbook sayaç taşması, ödül eşiği ve süre kaydı | **Çözüldü · 2026-12-12** | Çıkış ve yeniden giriş canlıda doğrulandı. Aktif karakterle doğal gece yarısı sıfırlaması bekliyor. [FixReport](FixReport/2026-12-12_Greenbook_Sayac_ve_Reset.md) |
| GameServer / İstemci | Grab Pet toplama isteğinin kilitli kalması | **Çözüldü · 2026-12-12** | Derleme ve kontrollü davranış testleri kayıtlı. [FixReport](FixReport/2026-12-12_Grab_Pet_Toplama_Duzeltmesi.md) |
| İstemci | Kapanışta bölge doku önbelleği kaynaklı `0xC0000005` | **Çözüldü · 2026-12-12** | Giriş ekranından kapanış doğrulandı. Oyun dünyasından kapanış bekliyor. [FixReport](FixReport/2026-12-12_Client_Kapanis_Doku_Onbellegi.md) |
| GameServer | Eksik dalga üreticisi `CodeName` kaydında çökme | **Çözüldü · 2026-12-11** | `98790a8` korumayı ekledi. Eksik referans verisi ayrıca incelenebilir. [Hata raporu](BugReport/GameServer/TriggeredWaveSpawner_CodeName_Report.md) |
| FarmManager | Açılışta karşılıksız modül sürüm yanıtı uyarısı | **Çözüldü · 2026-12-10** | `07c4a27` yanıt işleyicisini ekledi. Derleme tamamlandı. [Çalışma kaydı](BugReport/TodoList.md) |
| İstemci | Samarkand pot şişelerinde siyah blok ve titreme | **Çözüldü · 2026-12-10** | `a758145` materyal durumunu düzeltti. Görsel doğrulama bekliyor. [Çalışma kaydı](BugReport/TodoList.md) |
| İstemci | Yüksek grafik ayarında su yansıması bozukluğu | **Çözüldü · 2026-12-10** | `a758145` yansıma ve kesme düzlemini düzeltti. Görsel doğrulama bekliyor. [Çalışma kaydı](BugReport/TodoList.md) |

11 Aralık tarihli üç GameServer düzeltmesinde FixReport tarihi kullanıldı. Üçünün ortak Git kaydı `2026ed3`, 12 Aralık 2026 tarihli.

## OldSro karşılığı incelenecek bildirimler

- Stall, Exchange ve Consignment eşya çoğaltma bildirimleri. Mevcut işlem tutarlılığı bulgularıyla aynı kök neden henüz doğrulanmadı.
- Ölü pet ile giriş, kale savaşında eksik pet sahibi ve ölü nesne hedefleme sorunları.
- Forgotten World yetkisi ve parti lideri değişince instance üyeliğinin bozulması.
- Alchemy socket kullanım sınırları ve aktif avatarın lonca kasasında taşınması.
- Snow Shield bekleme süresi ve beceri ailesi tutarlılığı.
- NPC ödeme türü ve geri satın alma fiyatı tutarlılığı.

[vSRO 1.188 araştırma raporu](BugReport/2026-12-12_vSRO188_Internet_Hata_Envanteri.md) · [Modül bazlı hata envanteri](BugReport/README.md)

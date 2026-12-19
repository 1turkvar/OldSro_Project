# BR80 OldGuild işlem pencereleri

17 Aralık 2026 · [Kaynak ve test kodlarının tamamı](BR80_OldGuildDialogs.patch) · [Önceki sekme çalışması](2026-12-17_BR80_OldGuildPages.md)

## Sonuç

OldGuild açıkken GP, yetki, pozisyon, üyeyi çıkarma ve takma ad işlemleri için modern lonca ana penceresini açma zorunluluğu kaldırıldı. Klasik mektup sekmesinde okuma, yanıtlama ve yazma ayrı klasik pencerelere bağlandı. SR_Config ayarı ve sunucu paket biçimleri değişmedi. OldGuild kapalıyken mevcut NIF giriş yolu kullanılıyor.

### Kaynak karşılaştırması

BR80 çözümünde `0x644530` CIFGuildPointUp, `0x63E3D0` CIFGuildGrantPower, `0x63EAF0` CIFGuildGrantPowerSlot, `0x65BE30` CIFLetterRead ve `0x65C890` CIFLetterWrite sınıf izlerini içeriyor. `0x644B70` içinde ifguildpositiongrant.txt adı var. Bunlar yalnız BR80 referans adresleri. Yeni kod yerel istemcinin sınıflarını ve kaynak kimliklerini kullanıyor. Görünümün oyun içindeki piksel hizası henüz doğrulanmadı.

| İşlem | Uygulama ve korunmuş davranış |
|---|---|
| GP | Mevcut 360 × 240 CIFGuildPointUp, klasik çerçeve 23 altında açılıyor. 609 giriş alanı, 604 onay ve 605 iptal korunuyor. Sayısal ayrıştırma, güncel SP ve puan kapasitesi, tek kullanımlık onay ve SendRequest7258 aynı işleyicide. |
| Yetki | ifguildgrantpower ve ifguildgrantpowerslot düzenleriyle beş satır ve satır başına beş hak. Sıralama ve kaydırma taslağı üye kimliğinden ayırmıyor. Lider olmayan kullanıcı salt okunur. İptal taslağı atıyor. Onayda lonca, kullanıcı, liderlik, üye kimlikleri ve başlangıç hakları yeniden kontrol ediliyor. Değişen hakları CNIFGuildGrantPow::SendChangedRights gönderiyor. Klasik yetki düzeni kurulamazsa mevcut NIF yetki ekranına dönülüyor. |
| Üye işlemleri | Pozisyon için CIFGuildPositionGrant ve 706–711 seçimleri korunuyor. Takma ad ve çıkarma mevcut CIFMessageBox ile açılıyor. LAYOUT_SIMPLE kutusu 0x8077 komutunda m_dwPayloadWndId gönderiyor. Klasik çıkarma kutusu x86 işleyicinin beklediği kutu adresini bu alana yerleştiriyor. Hedef ve yetki tekrar doğrulanıyor. |
| Okuma | ifletterread içinde gönderen 20, salt okunur metin 21, yanıtla/sil/kapat 11–13. İstek, ekrandaki sıra yerine sunucunun kayıt indeksini kullanıyor. Yanıt 0xB308 için oyuncu, indeks, kayıt değeri, tarih ve gönderen kontrol ediliyor. Geç gelen geçerli metin kaydı güncelleyebiliyor. Yalnız isteği açan okuyucu hâlâ açıksa ekrana yazılıyor. Silme onayı da kutu ve mektup kimliğiyle eşleştiriliyor. |
| Yazma | ifletterwrite içinde alıcı 20, çok satırlı metin 21, gönder/iptal 11–12. Alıcı ve metin sınırları mevcut 12 ve 1000 bayt. Yanıtta gönderen sabit. Lonca ve ittifak için seçili kimlikler, isimler, mod ve erişim gönderimden önce tekrar karşılaştırılıyor. Mevcut CNIFLetter::OnSendClicked alıcı kontrolünü, gönderme süresi kısıtını ve tekli/toplu paketleri yönetiyor. |

### Kod ve yaşam süresi

- [CIFCommunity.cpp](../../SilkroadOnline/Client/client/Windows/CIFCommunity.cpp) ve [OldGuildPages.inl](../../SilkroadOnline/Client/client/Windows/OldGuildPages.inl) girişleri [OldGuildDialogs.inl](../../SilkroadOnline/Client/client/Windows/OldGuildDialogs.inl) içindeki klasik pencerelere yönlendiriyor. CIFCommunity boyutu değişmedi. Yeni pencerenin durumunu kendisi, bekleyen mektup kimliklerini mevcut klasik panel saklıyor.
- [CNIFGuildWnd.cpp](../../SilkroadOnline/Client/client/Windows/CNIFGuildWnd.cpp) ve [CNIFLetter.cpp](../../SilkroadOnline/Client/client/Windows/CNIFLetter.cpp) mevcut denetleyicileri koruyor. Ana çerçeve gizlenince açık klasik alt pencere kapatılıyor. Yeni pencereler MemCacheAlloc ve MemCacheFree kullanıyor. Normal kapanışta silme, mesaj işleme sonrasına erteleniyor.
- [NetProcessInInterface.cpp](../../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp) mektup yanıtını kayıt güncellemesinden önce yönlendiriyor. Protokolde okuma yanıtı yalnız sonuç, indeks ve metin taşıyor. Aynı indeks için sunucu tarafından verilmiş ayrı bir istek kimliği yok. Aynı mektubu hızla kapatıp yeniden açma ayrıca canlıda denenmeli.

## Derleme ve çevrimdışı test

VC++ 2005 SP1 x86 FAST, son derleme 17/17 başarılı. Ninja tekrar denetiminde bekleyen iş yok. Ara bağlantıda LNK1104 alındı. Yeniden bağlantı başarılı oldu. Son günlük `build/guild-dialogs-final.log` içinde NetProcessInInterface.cpp satır 1353 için önceden bulunan C4996 uyarısı var. Çalışma ağacındaki bağımsız istemci değişiklikleri de FAST çıktısına girebilir. Yama yalnız bu çalışmanın 13 dosyasını içeriyor.

    call toolchain\env.cmd
    toolchain\ninja\ninja.exe -f build\fast\build.ninja client

| Denetim | Gözlenen sonuç |
|---|---|
| [OldGuild.cpp](../../tools/tests/OldGuild.cpp) | 139 kontrol geçti. GP taşması, kapasite, yinelenen onay, lonca değişimi, 25 yetki hücresi, bit sınırları, ters sıralama, alıcı değişikliği, yanlış kayıt ve kapatılmış okuyucu dahil. |
| [OldGuildDialogs.ps1](../../tools/tests/OldGuildDialogs.ps1) | Yedi düzen dosyasında 41 kontrolün sınıf ve kimliği, EXE içindeki dosya adları ve kaynakta işlem çağrıları doğrulandı. Önceki beş liste düzeni, 15 alan, iki başlık ve savaş sütunları geçti. |
| Media.pk2 | Çalışma kopyasından okunan ifguildpointup, ifguildpositiongrant, ifguildgrantpower, ifguildgrantpowerslot, ifletterread, ifletterwrite ve ifcheckbox dosyalarının SHA-256 değerleri Media_Orj ile 7/7 eşleşti. |
| [UIWindowProfile.ps1](../../tools/tests/UIWindowProfile.ps1) | 71 profil, 3 yeniden başlatma, 24 OldTooltip, aynı 139 lonca ve 13 alıcı kontrolü geçti. v1–v3 paket ve izole FAST SR_Config testleri de geçti. |
| Çözüm yaması | b178544 tabanında git apply --cached --check ve çalışma ağacında git apply --reverse --check geçti. |

## Release doğrulaması ve BinOut aktarımı

17 Aralık 2026 22:28:43 +03:00 kontrolünde VC++ 2005 SP1 x86 Release derlemesi başarılı. İlk geçiş 44/44, arada değişen sekiz kaynakla ikinci geçiş 9/9 tamamlandı. İki geçişin çıkış kodu 0. Günlükler `build/guild-dialogs-release.log` ve `build/guild-dialogs-release-final.log`. C4099, C4244 ve C4996 uyarıları görüldü.

    call toolchain\env.cmd
    toolchain\ninja\ninja.exe -f build\build.ninja client

Release EXE ile PDB CodeView GUID `fff832f9-e8ae-4f30-b390-000442474ef7` ve Age 12 eşleşti. OldGuildDialogs.ps1, `-Client build/bin/sro_client.exe` ve Media.pk2 kopyasından çıkarılan düzenlerle geçti. 139 mantık kontrolü, yedi diyalog dosyasındaki 41 kontrol, işlem bağlantıları ve önceki beş sekmenin kaynakları doğrulandı. OldGuild yaması kaynaklarla eşleşiyor.

Çıktı çalışma ağacındaki bağımsız grafik, efekt ve performans paneli değişikliklerini de içeriyor. İkinci bağlama sürerken bu alanlarda yeni düzenlemeler yapıldı. Son Ninja önizlemesi 12 kaynak ve bir bağlantı adımı gösterdi. Bunların arasında OldGuild kaynakları yok. Aşağıdaki özetler doğrulanan ikinci Release çıktısına ait.

**Aktarım tamamlandı.** İlk kontrollerde PID 1248 dosyayı kilitli tutuyordu. Sürece müdahale edilmedi. Kilit kalktıktan sonra 22:29:31 +03:00 itibarıyla iki dosya aktarıldı. Önceki dosyalar ve manifest.json `build/GuildDialogsBackup-20261217-222929107` altında. Yedeklerin özetleri işlem öncesi dosyalarla doğrulandı. Aktarım sonrasında SHA-256 eşleşmesi 2/2.

| Dosya | build/bin | BinOut/Client_Bin | Durum |
|---|---|---|---|
| sro_client.exe | 83B397D9E9B8BD08E7BCD18C3E0F2ACBF27EE615C8C9BCF92F008B8596B1EA4A | 83B397D9E9B8BD08E7BCD18C3E0F2ACBF27EE615C8C9BCF92F008B8596B1EA4A | Eşleşti |
| sro_client.pdb | F63E3E5063A5520A3C1FFBBC252C987FD4D9C3FAC8709EEB9FEBBE196ED36790 | F63E3E5063A5520A3C1FFBBC252C987FD4D9C3FAC8709EEB9FEBBE196ED36790 | Eşleşti |

## Canlı test bekliyor

Çevrimdışı kontroller gerçek Direct3D çizimini, klavye odağını veya canlı paket sayısını ölçmedi.

1. OldGuild 1 profili alındıktan sonra yeniden giriş yap. GP için sıfır, geçerli miktar, kapasite aşımı, iptal ve art arda onay durumlarını dene.
2. Lider ve normal üyeyle yetki satırlarını kaydır, sırala ve değişiklikleri iptal et. Yetki veya üyelik değişirken onayla. Pozisyon, çıkarma ve takma ad işlemlerinde doğru hedefi ve tek gönderimi kontrol et.
3. Mektubu aç, yanıt gelmeden kapat ve başka bir mektubu aç. Yanıtla, sil, tekli ve toplu gönderim, Tab, Enter, ESC ve gönderim bekleme süresini dene.
4. OldGuild 0 ve yeniden girişle modern lonca ve mektup ekranlarını doğrula.

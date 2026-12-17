# OldGuild klasik topluluk sekmeleri

17 Aralık 2026 · [Tam çözüm ve test yaması](BR80_OldGuildPages.patch) · [Önceki BR80 incelemesi](../AnalizRaporu/BR80_OldGuild.md)

## Kapsam

bb798ee tabanında 23 numaralı CIFCommunity çerçevesi ve beş sayfanın geçişleri zaten vardı. Listeler tek düğmeye basılan metinlerden oluşuyordu. İsim, seviye, tarih ve puan alanları yazı genişliğine göre kayabiliyordu. Bu değişiklik hazır sayfaların satırlarını, alt sekmelerini ve kaydırmasını tamamlıyor. OldGuild kapalıyken mevcut modern giriş yolu korunuyor. SR_Config anahtarı, GameServer ve paket biçimi değişmedi.

| Sekme | Kimlik | Uygulanan görünüm |
|---|---:|---|
| İlişkiler | 11 | İttifak ve düşman için iki ayrı klasik alt sekme ve dokuzar satır. ifallianceguildslot ve ifhostileguildslot ile işaret, ad ve seviye sütunları. Düşman kaydında seviye bilgisi olmadığından sütun boş kalır. |
| Savaş durumu | 12 | ifwarstate başlığı, altı rakip ve üç katkı satırı. Ad, sıra ve puan sütunları ifguildwar içindeki 60–62 başlıklarına hizalandı. |
| Arkadaş | 13 | iffriendslot ile 11 satır, çevrimiçi durumu, karakter verisi varsa ülke simgesi ve ad. |
| Engelleme | 15 | ifwhisperblockingslot ile 11 isim satırı. Oturum ve bilgisayar listeleri ayrı. Kayıt yalnız isim taşıdığı için durum ve ülke simgeleri gizli. |
| Mektup | 14 | ifletterslot ile 11 satır. Gönderen ve tarih ayrı, okunmamış mektup yıldızla, seçili toplu alıcı artıyla işaretlenir. |

BR80 yerel çözümünde 0x64B610 ve 0x669AE0 işlevlerinde 76 × 28 alt sekmeler ve gil_subj_tab_on/off dokuları doğrulandı. İlişkiler x=12 ve 88, savaş x=8, üçü de y=5. İki düzenin ortak üst zemini ifwarstate üzerinden yükleniyor. Normal ve seçili satırlarda com_bar01 ve com_bar01select parçaları kullanılıyor.

## Davranış ve sınırlar

[CIFCommunity.cpp](../../SilkroadOnline/Client/client/Windows/CIFCommunity.cpp) ve [OldGuildPages.inl](../../SilkroadOnline/Client/client/Windows/OldGuildPages.inl) içindeki dekoratif alanlar fare girdisini üst satıra bırakıyor. Seçim, sıralama, yetki, alıcı ve ağ işlemleri mevcut denetleyicilerde. Mektup okuma, yazma ve işlem onayları mevcut diyalogları kullanıyor. Bu değişiklik o diyalogları yeniden çizmez.

[OldGuildRules.h](../../SilkroadOnline/Client/client/Windows/OldGuildRules.h) görünür satır aralığını ve tekerlek yönünü ortak hesaplıyor. CGWndBase, WM_MOUSEWHEEL değerini HIWORD ile ilettiği için aşağı kaydırma 65416 olarak gelebiliyordu. 0xFF88 ve -120 artık aynı yönde. Savaş katkısı ve liste komutları birbirine karışmıyor.

## Doğrulama

- VC++ 2005 SP1 x86 FAST için `call toolchain\env.cmd` ardından `toolchain\ninja\ninja.exe -f build\fast\build.ninja client` çalıştı. 26/26 adım geçti. Günlük build/guild-tabs.log. Çalışma ağacındaki bağımsız istemci değişiklikleri de derlemeye girdi. Yama yalnız üç OldGuild kaynak dosyası ve iki testi içeriyor.
- [OldGuildPages.ps1](../../tools/tests/OldGuildPages.ps1) ile [OldGuild.cpp](../../tools/tests/OldGuild.cpp) içindeki 77 kontrol geçti. Yetki, onay tekrarı, kimlikler, ilk ve son satırlar, boş liste, liste küçülmesi, iki yönlü kaydırma ve komut sınırları sınandı. Ayrıca 15 statik kontrol, iki başlık, savaş sütunları ve FAST EXE içinde beş satır dosyasının adları doğrulandı.
- BinOut/Client_Bin/Media.pk2 kopyasından okunan 13 düzen ile 12 doku Media_Orj karşılıklarıyla SHA-256 düzeyinde eşleşti. Paket değiştirilmedi.
- [UIWindowProfile.ps1](../../tools/tests/UIWindowProfile.ps1) geçti. 71 profil, 3 yeniden başlatma, 24 OldTooltip, aynı 77 lonca ve 13 alıcı kontrolü yapıldı. Sürüm 1–3 paketleri, bağlantı yenileme ve izole FAST eklenti testi geçti.
- Yama için `git apply --cached --check` ve `git apply --reverse --check` geçti.

## Release ve BinOut doğrulaması

17 Aralık 2026, 21:34:41 +03:00. VC++ 2005 SP1 x86 Release derlemesi çıkış kodu 0 ile tamamlandı. Ninja tekrar kontrolünde bekleyen iş yok. Derleme günlüğü `build/guild-tabs-release.log` içinde C4099 (4), C4244 (4), C4309 (1) ve C4996 (25) uyarıları kaydedildi. Client çalışma ağacındaki bağımsız grafik ve OpenVSRO değişikliklerini de içeriyor.

    call toolchain\env.cmd
    toolchain\ninja\ninja.exe -f build\build.ninja client

OldGuildPages.ps1, Release EXE ve Media.pk2 kopyasından çıkarılan düzenlerle geçti. 77 mantık kontrolü, beş satır kaynağı, 15 statik kontrol, iki başlık ve savaş sütunları doğrulandı. EXE içinde ifwarstate, ifguildwar ve gil_subj_tab_on/off başvuruları da bulundu. CodeView GUID `fff832f9-e8ae-4f30-b390-000442474ef7` ve Age 10 PDB ile eşleşti.

EXE ve PDB kilitli değildi. Önceki sürümler `build/GuildTabsBackup-20261217-213433116` altında yedeklendi. Yedeklerin SHA-256 değerleri aktarım öncesi kayıtlarla eşleşti. Aktarım sonrasında kaynak ve hedef tekrar okundu. **2/2 SHA-256 eşleşti.**

| Dosya | build/bin SHA-256 | BinOut/Client_Bin SHA-256 |
|---|---|---|
| sro_client.exe | 3C065E4AE1CDA02339FD831A63E3F9836D1EEA53B32C73D394B53095948531B0 | 3C065E4AE1CDA02339FD831A63E3F9836D1EEA53B32C73D394B53095948531B0 |
| sro_client.pdb | 6192B0C3AA9794512A00636CD3E850C152431DD71AE4F6543E20D15D252BF114 | 6192B0C3AA9794512A00636CD3E850C152431DD71AE4F6543E20D15D252BF114 |

## Canlı test bekliyor

OldGuild 1 ile arayüz yeniden kurulduğunda U, arkadaş kısayolu ve mektup bildirimi üzerinden açılış kontrol edilmeli. Alt sekmeler, satır seçimi, uzun adlar, savaş katkısı kaydırması, arkadaş durumu, engelleme listeleri, okuma ve toplu mektup alıcıları sınanmalı. Tek tıklamada yalnız bir işlem oluştuğu ve ESC sonrası seçimin doğru güncellendiği izlenmeli. OldGuild 0 ile modern pencereye dönüş doğrulanmalı. Görsel hizalama ve gerçek sunucu işlemleri çevrimdışı test kapsamı dışında.

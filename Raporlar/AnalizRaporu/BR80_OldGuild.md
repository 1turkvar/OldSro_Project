# BR80 Old Guild ve mevcut istemci

16 Aralık 2026 · Kaynak ve paket incelemesi

**Klasik lonca görünümü uygulanabilir.** BR80'de lonca, topluluk penceresinin iki sekmesine ve savaş durumu görünümüne bağlı. Mevcut istemcide klasik ana çerçeve var. Klasik lonca paneli ve veri güncelleme bağlantıları eksik. SR_Config içindeki OldGuild bu incelemede salt okunur kaldı.

## BR80 kaynak kanıtı

[İndeks](../../decompile_Br80Client/SRO_Client/decompile-index.json) Ghidra 12.2 ile çözümlenen istemci için `90aafe827d6149a760c4da6e934ed3b4010115d4ae4ff0ef3d3cf21822ae46e3` SHA-256 değerini bildiriyor. Aşağıdaki adresler yalnız bu BR80 ikilisine aittir. İşlevlerin amaçları dizgiler, döngüler ve yerel düzen dosyaları karşılaştırılarak türetildi.

| Kaynak | Doğrulanan iz |
|---|---|
| [0x62F2C0](../../decompile_Br80Client/SRO_Client/functions/0x62f2c0.c) ve [0x62F6D0](../../decompile_Br80Client/SRO_Client/functions/0x62f6d0.c#L71) | CIFCommunity, resinfo/ifcommunity.txt, 10–15 kimlikleri. 0–5 seçimleri lonca bilgisi, ilişkiler, savaş durumu, arkadaş, engelleme ve mektup metinlerini seçiyor. |
| [0x638CB0](../../decompile_Br80Client/SRO_Client/functions/0x638cb0.c#L30) ve [0x63A4E0](../../decompile_Br80Client/SRO_Client/functions/0x63a4e0.c#L65) | CIFGuild sınıfı ve resinfo/ifguild.txt. Create, GuildInfo, NotifySubBox, MemberView, Command, SortBtn bölümleri. Duyuru açma ve kapama dokuları ile GP yardım metni. |
| [0x63A4E0 komutları](../../decompile_Br80Client/SRO_Client/functions/0x63a4e0.c#L254) ve [0x638960](../../decompile_Br80Client/SRO_Client/functions/0x638960.c#L27) | 0x65 ile başlayan altı kontrol ve 0x79 ile başlayan dört sıralama kontrolü. İki dizinin bırakılması da görülüyor. Bu bellek yerleşimi mevcut istemciye kopyalanmamalı. |
| [0x6426F0](../../decompile_Br80Client/SRO_Client/functions/0x6426f0.c#L21), [0x63E3D0](../../decompile_Br80Client/SRO_Client/functions/0x63e3d0.c#L30), [0x63EAF0](../../decompile_Br80Client/SRO_Client/functions/0x63eaf0.c#L28) | CIFGuildMemberSlot, CIFGuildGrantPower, CIFGuildGrantPowerSlot ayrı sınıflar. |
| [0x64B610](../../decompile_Br80Client/SRO_Client/functions/0x64b610.c#L68), [0x64A290](../../decompile_Br80Client/SRO_Client/functions/0x64a290.c#L27), [0x64F4F0](../../decompile_Br80Client/SRO_Client/functions/0x64f4f0.c#L27) | ifguildrelations.txt altında 9 ve 10 okunuyor. Yerel düzen bunları CIFAllianceGuild ve CIFHostileGuild olarak tanımlıyor. |

## Dağıtılan Media.pk2 kontrolü

BinOut/Client_Bin/Media.pk2 içeriği [MediaFile.cpp](../tools/FeaturesV2/MediaFile.cpp) ile ayrı çalışma kopyasından okundu. Kaynak ve kopyanın SHA-256 değeri `6FACCD8AA2744E6EC84B9DDB57ACA2F5F11AB2119FC999CC3E5A801AEF710B08`. Aşağıdaki 11 girişin her biri [Media_Orj](../BinOut/Tools/Pk2%20Tools/Media_Orj) karşılığıyla SHA-256 düzeyinde eşleşti.

- resinfo altında ginterface.txt, ifcommunity.txt, ifguild.txt, ifguildrelations.txt, ifguildmemberslot.txt, ifallianceguild.txt, ifhostileguild.txt ve ifguildwar.txt
- res_ui/guild.2dt
- interface/guild altında gil_windo02_on.ddj ve gil_windo02_off.ddj

Bu kontrol yerel paket ile yerel açılmış dosyalar arasındadır. BR80'in özgün Media.pk2 dosyasıyla birebir eşitlik ve bütün dokuların eksiksizliği doğrulanmadı.

| Yerel düzen | Kontroller |
|---|---|
| ginterface.txt | 23 CIFCommunity, 477 × 393 |
| ifcommunity.txt | 10 CIFGuild, 11 CIFGuildRelations, 12 CIFWarState, 13 CIFFriend, 14 CIFLetter, 15 koşullu CIFBlocking veya CIFWhisperBlocking. BR80 sekme sırasını kontrol kimliği sırasından çıkarmamak gerekir. |
| ifguild.txt | 101 katılma, 102 yetki, 103 çıkarma, 104 ayrılma, 105 ad verme, 106 pozisyon. 121–124 sıralama, 126 koşul, 140 duyuru, 150 yetki, 600 GP ve 700 pozisyon. Bunlar düzen metinleridir. Her düğmenin BR80 işleyicisi ayrı ayrı doğrulanmadı. |
| ifguildmemberslot.txt | 9 çevrimiçi durumu, 10 ırk, 11 ad, 12 seviye, 13 derece, 14 bağışlanan GP. |

## OldSro bağlantıları ve risk

1. [CIFCommunity::OnCreate](../SilkroadOnline/Client/client/Windows/CIFCommunity.cpp#L64) yalnız CIFMainFrame oluşturmasını çağırıyor. İstemci C++ kaynaklarında CIFGuild, CIFGuildMemberSlot, CIFGuildRelations, CIFAllianceGuild, CIFHostileGuild, CIFGuildGrantPower, CIFLetter ve CIFWarState adlarıyla tam sınıf eşleşmesi bulunmadı. Mevcut CIFGuildWar adının CIFWarState ile aynı işlevi karşıladığı doğrulanmadı.
2. [CGInterface](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L7654) res_ui/guild.2dt yükler. U komutu [ToggleGuildWindow](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L8372) üzerinden NIF_COMMUNITY 176 içindeki CNIFGuildWnd nesnesine gider. [GetCommunityTabWnd](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L1251) bu nesnenin iç yerleşimine bağlıdır. 23 ile 176 farklı sistemlerin kimlikleridir.
3. [Paket kayıtları](../SilkroadOnline/Client/client/Network/CNetProcessIn.cpp#L215) 0x34B3 → 0x3101 → 0x34B4 akışını gösterir. [OnGuildInfoEnd](../SilkroadOnline/Client/client/Network/NetProcessInObject.cpp#L499) biriken veriyi [ApplyGuildInfoBlock](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L830) içine verir. g_charDependentData güncellendikten sonra RefreshGuildInfo ve RebuildMemberList doğrudan CNIFGuildWnd bekler.
4. NetProcessInInterface.cpp içinde CNIFGuildWnd* geçen 13 satır var. Bunlar arasında ittifak, düşman lonca, savaş ve üye güncellemeleri bulunuyor. [InterfaceNetSender](../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp#L327), [zamanlayıcı](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L9795), sohbet, mektup alarmı ve alt menü de denetlenmeli. Mevcut NIF nesnesini klasik nesneye dönüştürmek geçersiz tür erişimine yol açabilir.

## Önerilen uygulama sırası

1. Klasik pencereyi önce yalnız görüntüleme için kur. Mevcut kayıt, veri modeli ve paketlerini koru. CNIFGuildWnd oluşturulmaya devam etsin. İki görünümü aynı anda açma. Klasik pencere kurulamazsa modern pencereyi kullanılabilir bırak.
2. Önce lonca bilgisi, üye listesi ve duyuruyu bağla. Sonra ilişkiler, savaş durumu, arkadaş, engelleme ve mektup sekmelerini tamamla. Mevcut topluluk işlevlerini eksik sekmeler yüzünden erişilemez bırakma.
3. Ağ sonuçları ve zamanlayıcıları ortak erişim işlevlerine taşı. Seçimi satır indisi yerine üye kimliğiyle koru. Üyelik veya yetki değiştiğinde bekleyen onayı tekrar doğrula. Tek tıklamada tek istek gönderildiğini ve geri dönüşün yalnız güncel pencereye yansıdığını sına.
4. [UIWindowProfile.h](../SilkroadOnline/UIWindowProfile.h) içinde Guild biti sürüm 2 için ayrılmıştır. Eski alıcı tüm geçersiz maskeyi reddeder. Yeni istemci ve sunucu uyumluluğunu koruyan sürümlü geçiş eklenmeden kilidi açma. Etkinleştirmeyi yeni arayüz kurulumu sırasında yap.

Canlı doğrulama bekleyen durumlar arasında loncasız karakter, üye, yetkili ve lider, üye listesinin sıralanması, GP, yetki değişimi, duyuru, ittifak, savaş, açık onay sırasında loncadan çıkış, U tuşu, alt menü ve yeniden giriş bulunuyor.

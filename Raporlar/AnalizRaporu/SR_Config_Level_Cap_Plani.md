# SR_Config seviye sınırları envanteri ve uygulama planı

16 Aralık 2026 · OldSro çalışma ağacı · HEAD `eea9b98` · Uygulama öncesi inceleme

**Öneri** — SR_Config içinde ayrı bir **Seviye sınırları** sayfası açın. Karakterin EXP tavanı, tek bir ustalığın tavanı, yeni becerinin gerektirdiği ustalık seviyesi ve ırk başına toplam ustalık puanı ayrı alanlar olmalı. İlk dağıtım mevcut kuralları korumalı. 120, verisi bulunan ilk genişleme senaryosu olarak test edilmeli. 140 veya 150 için doğrudan açma önerilmiyor.

[Kod taraması — CSV](SR_Config_Level_Cap_Envanter.csv) · [Salt okunur SQL kontrolleri](SR_Config_Level_Cap_Kontrol.sql) · [Mevcut SR_Config](../FixReport/2026-12-16_SR_Config.md)

## 1. Kapsam ve güven düzeyi

GameServer, ShardManager, ServerCommon, istemci, SMC eklentileri, AgentServer ve GlobalManager altında 3.563 C++ kaynak ve başlık dosyası tarandı. CSV’de 853 aday satır var. Bunlar 853 bağımsız limit anlamına gelmez. Dosya ve satır numaraları bu çalışma ağacına aittir. CSV’deki Group otomatik sınıflandırmadır. Match alanı sayısal karşılaştırma, sabit tanımı, genel karşılaştırma veya adlandırılmış kural eşleşmesini gösterir. Yorumlar ve ASCII dışı karakterler sadeleştirildi. Tekrarlanan okumalar, ekran değerleri ve yanlış eşleşmeler bulunabilir.

Aşağıdaki tablolar doğrudan kontrol edilen yolları listeler. Önerilen anahtarlar henüz uygulamada yoktur. Dinamik SQL, tüm görev betikleri, GameServer dışındaki özel araçlar ve paketlenmiş istemci Media içeriği için eksiksiz davranış doğrulaması yapılmadı. Eşya artı seviyesi, beceri sırası, UI kontrol numarası, NPC gücü ve karakter seviyesi ayrı kavramlardır.

## 2. Öncelikli ilerleme sınırları

Kısaltmalar için GS = SilkroadOnline/Server/SR_GameServer, SM = SilkroadOnline/Server/SR_ShardManager, CL = SilkroadOnline/Client/client, SMC = JMX_CommonServers/Tools/ServiceManager/Plugins. Kaynak satırları 16 Aralık çalışma ağacına göredir.

| Öncelik ve önerilen alan | Mevcut davranış ve kaynak | Uygulama kararı |
|---|---|---|
| P0 PlayerLevelCap | GS/GObjPC.cpp 1718, 5380, 5427. 110’da sonraki seviyeden bir EXP önce durur. Üstündeyken pozitif EXP sıfırlanır. | Her seviye adımında uygula. Fazla ödülü istemciye gönderme. Ölüm, SP ve kaydedilen MaxLevel akışlarını koru. |
| P0 Teknik EXP sınırı | GS/GObjPC.cpp 1720, 5389. 140 altında EXP değişim bloğu çalışır. GS/Formulae.cpp 1414 seviye−1 ile vektör okur ve satır bulunamazsa NULL döner. | Salt okunur teknik sınır. 140’ta EXP kaybı ve kazanç yolları ayrıca test edilmeden ayar açma. Boşluk, sıra ve pozitif EXP doğrulaması gerekli. |
| P0 MasteryLevelCap | GS/ZoeZoeRnd.cpp 7847–7910. Artış yalnız +1, tek dal karakter seviyesini aşamaz. 120 maliyet döngüsü sınırıdır. CL/Windows/CIFSkillBoard.cpp 51,243 ile CL/Controls/CIFSlotWithHelp.cpp 1431 ekranı 120’de durdurur. | Sunucuda ayrı açık tavan ekle. Eski profil karakter seviyesi kuralını korur. Yeni profilde tek dal ≤ min(karakter, MasteryLevelCap). Maliyet satırı yoksa SP veya DB değişmeden reddet. |
| P0 SkillLearnCap | GS/ZoeZoeRnd.cpp 5462–5524, 7748 her iki ReqCommon_MasteryLevel alanını, önceki becerileri, ırkı, SP, STR ve INT şartlarını denetler. CL/Core/SMasterySlotTable.cpp 11,53 yalnız ilk gereksinimi 110 ile filtreler. | Yalnız ilgili mastery kimliği dolu gereksinimleri değerlendir. İki gereksinimden biri tavanı aşarsa yeni öğrenmeyi reddet. Basic_Level becerinin kendi sırasıdır. Mevcut becerileri silme. |
| P0 ChineseMasteryTotal | GS/ZoeZoeRnd.cpp 7862 ve CL/Windows/CIFSkill.cpp 45,61 toplam 330. | Varsayılan 330. Otomatik 3× karakter formülü mevcut davranışı değiştirir. Ayrı sabit olarak tut. |
| P0 EuropeanMasteryTotal ve EuropeanFactor | GS/ZoeZoeRnd.cpp 7871–7881 ve CL/Windows/CIFSkill.cpp 44,57–58. Toplam min(240, karakter seviyesi × 2). | 110’da etkin sınır 220, 120’de 240. Ülke 2 dalını otomatik Çin veya Avrupa sayma. Arayüzde hem sabit hem etkin değeri göster. |
| P0 PetLevelCap | GS/GObjCOS_Pet.cpp 942,952,966,1012. min(sahip seviyesi,110), sonraki pet referansı ve EXP koşulu. CL/Network/NetProcessInObject.cpp 2016 sonrası 0x30C9 tür 3. | Varsayılan 110. Sadece bu EXP yolunu kullanan petler. Sahip üst sınırını koru. RefCharID zincirini her adımda doğrula. Diğer COS türlerine topluca uygulama. |
| P0 İstemci seviye hesabı | CL/Network/NetProcessInObject.cpp 230,1955 sabit 110 ve eşitlik karşılaştırması. CL/Core/CGlobalDataManager.cpp 3367 eksik satırda NULL. | Aktif PlayerLevelCap ile ≥ kontrolü, sonraki satır ve EXP doğrulaması, eksik veri halinde yeniden eşitleme. İkon değişikliği tek başına yetmez. |
| P0 SMC karakter düzenleme | SMC/SR_UserEdit/CharAttrWindow.cpp 23,269–274,313–319,376 mevcut üst sınır 140. SM/CharDataEditor.cpp 543–562 CurLevel ve MaxLevel alır. | SR_UserEdit, sunucu alıcısı ve normal EXP yollarında aynı kural. Eski tarihsel MaxLevel'ı otomatik düşürme. İstisna için ayrı izin ve kayıt gerekir. |
| P1 Meslek | GS/TrijobMgr.cpp 848–897 seviye 7 altında yükseltir. CL/Windows/CIFPrevJobInfo.cpp 32 ve SMC/SR_UserEdit/CharTrijobWindow.cpp 87 değeri 7. SM/CharDataEditor.cpp 621 ayrıca yazabilir. | JobLevelCap varsayılan 7. 8. seviyede üç JobExp değeri −1. Yeni referans olmadan 7 üstünü engelle. Ticaret yük derecesi ayrı kural. |
| P1 Lonca | SM/Guild.cpp 429 ve GS/Guild.cpp 3614–3618,3840 seviye 5. CL/Windows/CNIFGuildWnd.cpp 91–93 ve CNIFAllianceGuild.cpp 46 üye sınırlarını diziden alır. | GuildLevelCap varsayılan 5. Üye tavanları 15/20/25/35/50. 5 üstü için üyelik, GP, maliyet ve ekran dizilerini genişlet. Mevcut üyeleri çıkarma. |

**Önemli ayrım** — GS/GObjPC.cpp 4233, 120 üstü ustalıkta EXP/SP oranlarını 1’e döndürüyor. Bu bir yükseltme izni değildir. ServerCommon/RefRecords.h 551–559 ve GS/ZoeZoeRnd.cpp 7906 civarında seviye kaydının +0x10 alanı Exp_M ile eşleşir. SQL Cost_M sütununun 0 olması tek başına ustalıkların ücretsiz olduğunu göstermez.

## 3. Giriş, ödül ve içerik koşulları

Bu tablo için MH = GS/Object/GObjPC_MsgHandler.cpp. P1 ortak kurallar ikinci dağıtımda ele alınmalı. P2 değerleri kendi özelliklerinin altında kalmalı. CurLevel ve tarihsel MaxLevel birbirinin yerine kullanılmamalı.

| Kural | Mevcut eşik ve kaynak | Yönetim |
|---|---|---|
| Parti kurma ve davet | 5, MH 532,4917,4974 | P1 PartyMinLevel |
| Parti ilanları | CL/Windows/CIFPartyMatch.cpp 62,263,270,796 ve CIFPartyMatchRegister.cpp 50–69, 1–110. SM/PartyManager.cpp 690,1168,1196 ilan aralığı | P1 üst değer PlayerLevelCap'ten türetilmeli. min ≤ max ve eski ilanlar denetlenmeli. |
| Lonca kurma | Karakter 20, MH 324,5179 | P1 GuildCreateMinLevel |
| Lonca mesajları | Lonca seviyesi 3 ve 4, MH 6324 ve 6332 | P2 üye/genel posta koşullarını lonca tavanıyla doğrula. |
| Mesleğe giriş | Karakter 20, MH 786,4252,4263. Ücret hesabı da aynı sabiti çıkarıyor. | P1 JobJoinMinLevel ile ücret tabanını ayır. |
| Ticaret ve yük | GS/GPackageItem.cpp 971 eşik 20. GS/TrijobMgr.cpp 233–236 tarihsel seviye 20–140 aralığına sıkıştırılır. | P2 satış izni ve yük hesap aralığı ayrı. Mevcut beş TRADESCALE alanı yük miktarıdır. |
| Akademi | Kurucu ≥60 GS/GObjPC.cpp 4996, öğrenci ≤39, yardımcı 40–59 MH 611–613,6595–6597. SM/TrainingCamp.cpp 1386 ve CL/Windows/CIFApprenticeShipSlot.cpp 63–64, CIFMentorMatch.cpp 68 | P1 mezuniyet 40/60 ve kurucu 60. Üst eşikleri mezuniyet−1 olarak türet. MH 6717–6719 ve 6774–6775 karşılaştırmaları farklı, eşitlik ayrı test edilmeli. |
| Akademi şerefi | Katılma seviyesi ≤30, GS/TrainingCamp.cpp 2028,2037 ve SM/TrainingCamp.cpp 418. GS/GObjPC.cpp 5261 yeni en yüksek seviyede 40 kontrolü. | P2 katılım anındaki seviyeyi koru. |
| PK / PvP | GS/GObjPC.cpp 4030–4032 ve GObjPC_2.cpp 1142–1144,1375 iki taraf için 20. CL/Windows/CGInterface.cpp 5449 | P1 karşılıklı kontrolü koru. Pelerin ve diğer düşmanlık türlerine genelleme. |
| Ölüm ve dirilme | GS/GObjPC.cpp 577,5968,6067 ceza sınırı 10. MH 1260,3201 ve CL/Windows/CGInterface.cpp 6059 ücretsiz dirilme en fazla 10. | P1 iki ayrı kural. Dirilmede MaxLevel kullanılıyor. |
| Teleport | MH 1533–1535,4740–4742 ve GS/GObjPC.cpp 1960–1962,11630–11632,11937 tarihsel seviye 10 ve 20 | P1 ücret basamaklarını ortaklaştır. MH 1547 LINK_RESTRICT_LEVEL kapıya özel Data1/Data2 koşuludur. |
| Battle Arena / Flag World | GS/BattleArenaInfoFlag.cpp 2158, GS/TriggeredActor.cpp 1801 tarihsel seviye ≥20 | P1 ayrı katılım anahtarları. SM/BattleArena.cpp 1639 takım ayrımındaki 50 ayrı kural. |
| Association | MH 879,7129,7182 tarihsel seviye ≥105 | P1 PlayerLevelCap 105 altına düşerse yeni karakterlere erişilemez özellik uyarısı. |
| COS ve paralı asker | GS/GObjPC_COSManager.cpp 1331–1347 sahip 5, referans seviyesi ve lonca 3 kontrolleri. CL/Windows/CIFCOSCommand.cpp 63 saldırı eşiği 20 | P2 tür bazlı, pet EXP tavanından bağımsız. |
| NPC ve etkinlik | GS/AINest.cpp 238 koşullu 110 filtresi. GS/Quest/QEV_WINTER_EVENT_2009.cpp 1036 ve SummonScrollEvent.cpp 60 etkinlikte 110. GS/GObjPC_2.cpp 581 mezar kapısında 100. | P2 ayrı içerik tanımları. Etkinlik listeleri ve görev zincirleri doğrulanmadan genel tavanla değiştirme. |
| Grup, eşya ve görev verisi | CL/Gameplay/EquipGearByLevel.cpp 52 derece basamakları, ServerCommon/ReferenceData.cpp 623 kuşatma çağrı verisinde 140. CL/Windows/CGInterface.cpp 3373,7600 ve CL/Network/NetProcessInObject.cpp 231 rehber/görev eşikleri 40. | Salt okunur bağımlılık görünümü. Eşya gereksinimleri, görev koşulları ve görsel eşikler bağımsız kalsın. |
| Kayıt ve istatistik | GS/GObjPC.cpp 5283,5496,5513 değerleri 19,50,74 | Otomatik stat, kayıt hassasiyeti ve SP kayıt davranışını değiştirme. Bunlar karakter tavanı değildir. |

## 4. SQL ve dosya envanteri

16 Aralık 2026 tarihinde SRO_VT_SHARD salt okunur sorgu sonucu. Kişisel alanlar alınmadı. Etkin, SP maliyetli beceri satırları için filtre Service=1 ve ReqLearn_SP>0. Bu filtre oynanabilir her becerinin istemci medyasında mevcut olduğunu kanıtlamaz.

| Kontrol | Sonuç ve etkisi |
|---|---|
| _RefLevel | 1–140, 140 farklı satır, 140 pozitif Exp_C. EXP 110’da 4.044.607.839, 120’de 22.755.008.066, 140’ta 103.622.218.294. 64 bit korunmalı. |
| _RefSkill | 5.454 satır. İlk ustalık gereksinimi en fazla 120, ikinci 0. 110 üstünde 550 satır, 293 ayrı GroupID. Basic_Level en fazla 30. |
| _Char | En yüksek CurLevel 100, en yüksek MaxLevel 17. Bir satırda CurLevel > MaxLevel. Neden doğrulanmadı. Karakteri değiştirmeden incele, tarihsel seviyeye dayalı hakları kontrol et. |
| _CharSkillMastery | En yüksek tek dal 16, karakter başına en yüksek toplam 25. |
| _CharCOS / _CharTrijob / _Guild | En yüksek kayıt sırasıyla 17 / 1 / 1. COS tüm türleri içerir. Bu değerler yazılımsal üst sınır değildir. |
| Örnek 110 profili | 110 üstü karakter, tek dal ve COS kaydı 0. 550 referans beceri satırı 110 üstü gereksinim taşıyor. Öğrenilmiş beceri sayısı farklı bir ölçümdür. |
| _RefShardContentConfig | Etkin sekiz INT32 satır mevcut. Hepsi ticaretle ilgili. Mevcut SR_Config yalnızca bu sekiz alan ile server.cfg içindeki dört oranı destekliyor. |
| SMC referansı | BinOut/SMC_Bin/SR_GameRefData/LevelData.txt ile SQL Exp_C 140/140 eşleşti. RefLevel.txt 91–140 arasında 50 farklı değer taşıyor. SR_UserEdit/GameRefData.cpp 147 LevelData.txt okuyor. RefLevel.txt dosyasını topluca değiştirmeyin. |
| İstemci medyası | CL/Core/CGame.cpp 1643 textdata/leveldata.txt yükler. Paketlenmiş dosyanın SQL ile birebir eşitliği bilinmiyor. Yükseltmeden önce gerçek dağıtım medyasında kontrol edilmeli. |

## 5. Uygulama sırası

1. **Mevcut durumu sabitle.** Eski sürümde 109→110, 110’da taşan EXP, çoklu seviye, pet, SP ve ölüm sonuçlarını kaydet. Üstteki SQL tutarsızlığını ve aktif istemci medya sürümünü araştır. Rakamsal sınırları veri kalitesi sorunlarından ayır.
2. **Profil ve yetki.** Önerilen yeni profil tablosunda shard kimliği, sürüm, durum, operatör, zaman ve eski/yeni değerlerin geçmişini sakla. Tek profil için bir etkin sürüm olsun. Eski veritabanında tablo yoksa mevcut sabitlerle aç. Kısmi, bozuk veya uyumsuz profilin hiçbir öğesini uygulama. Son doğrulanmış sürümü koru. Aktif profil tablosuna doğrudan genel yazma yetkisi verme.
3. **SMC.** Mevcut SR_Config.cpp ve ConfigStore.h yanına ayrı seviye sayfası ekle. Grup 1 kontrolü ve Windows SQL yetkisi birlikte korunmalı. Mevcut, önerilen, etkin, veri tavanı, etkilenen satır sayısı ve yeniden başlatma durumunu göster. Birbiriyle ilişkili değerleri tek işlemde, sürüm çakışması ve tekrar gönderim kontrolüyle kaydet. Boş alanı veya sıfırı sınırsız sayma. Değişiklik önizlemesi olmadan kaydetme.
4. **Ortak sunucu denetimi.** ServerCommon içinde VC++ 2005 uyumlu, oturum boyunca değişmeyen profil tanımı kullan. SM ve GS referanslar hazır olunca aynı sürümü doğrulasın. Sürüm uyuşmazlığında yeni profili etkinleştirme. Deneyim, tek dal, toplam puan, öğrenme ve SMC düzenleme yollarında DB işinden önce denetle. Öğrenme, kullanım, geri alma ve pasif etkileri ayrı değerlendir. Eski becerileri kendiliğinden kaldırma.
5. **İstemci uyumu.** GS/GObjPC.cpp 4730–4731 mevcut 0x34A6 içinde tek BYTE gönderiyor. CL/Network/NetProcessInObject.cpp 584–586 yalnız kalan boyut tam 1 iken okuyor. Bu pakete ek bayt eklemek ikonu bozabilir. Mevcut biçimi koru. Diğer alanlar için her iki uçta çakışma taraması ve sürüm uzlaşması yapılmış ayrı mesaj önerilir. Henüz opcode seçilmedi. Uygulanacak ayarları beceri listesi oluşturulmadan önce al veya listeyi güvenle yeniden oluştur. Eski istemciye desteklemediği profili etkinleştirme.
6. **Dağıtım.** İlk sürümde canlı değer değişimi kapalı olsun. Yedek al, test shardında SM ve GS aynı profille aç, yeni istemci ve SR_Config ile etkin değerleri karşılaştır. Sorun halinde son çalışan profil ve eşleşen derlemelere dön. Bir oyuncu eski tavanın üstüne çıktıysa sıradan profil geri alma yerine kayıt incelemesi gerektir.
7. **İkinci aşama.** Parti, akademi, meslek, lonca ve diğer eşikleri bağımlılıklarıyla aç. İçerik seviyelerini önce salt okunur listele. Özel görevleri, bölge girişlerini, stat ve ödül formüllerini tek çarpanla ölçekleme.

## 6. Karar örnekleri ve kabul testleri

| Profil | Karakter / tek dal / öğrenme / pet | Çin / Avrupa toplamı | Karar |
|---|---|---|---|
| Eski davranış | 110 / karaktere bağlı / mevcut veri şartı ve 110 ekran filtresi / 110 | 330 / min(240, 2×seviye) | Varsayılan. Yeni zorlayıcı öğrenme filtresi kendiliğinden açılmamalı. |
| Ayrık sınır testi | 110 / 110 / 100 / 100 | 330 / min(240, 2×seviye) | 101 gereksinimli yeni beceri reddedilir. 101. karakter seviyesi hâlâ mümkün. |
| Genişleme adayı | 120 / 120 / 120 / 110 | 330 / min(240, 2×seviye) | İlk test önerisi. 360 Çin toplamı ayrı denge kararıdır. Petler için 120 zinciri doğrulanmadı. |
| 140 ve 150 | Etkinleştirme yok | Değişiklik yok | 140 için teknik EXP ve ustalık davranışları, 150 için ek referans satırları ve istemci içeriği gerekli. |

**Uygulama sonrası kabul listesi**

- Her alan için alt sınır, sınır−1, tam sınır, sınır+1, negatif ve taşan değerler. Avrupa toplamı 109/110/120 seviyelerinde 218/220/240, Çin toplamı 329→330 kabul, 330→331 ret.
- Tek ödülde birden çok seviye ve tavanı aşan EXP. Tavan satırında kalan EXP üst sınırı Exp_C−1. SP ayrı işlenmeli. Pet sahibinin altındayken, eşitken ve sonraki referans eksikken dene. Yeniden giriş ve yeniden çağırma kayıtları eşleşmeli.
- İki mastery gereksinimi, düşük Basic_Level fakat yüksek mastery, önceki beceri eksikliği, yükseltme ve iade. Ret halinde SP ve kayıt değişmemeli. SMC karakter düzenlemesi ile doğrudan sunucu isteği aynı sonucu vermeli.
- Yetkisiz oturum, eski profil sürümü, eşzamanlı iki operatör, ikinci kayıtta hata, tekrar kayıt ve geri alma. Önceki etkin profil bozulmamalı. Aynı değişiklik iki kez uygulanmamalı.
- 0x34A6 boş ve bir bayt yük, sürüm uyuşmazlığı, giriş/karakter değişimi, parti filtresi, seviye göstergesi, beceri düğmeleri ve iki sunucunun profil sürümü birlikte kontrol edilmeli.
- İlgili hedefler gameserver, shard, client, smc_srconfig ve smc_useredit. Uygulamada FAST ve Release derlemeleri, LocalDB testleri, ardından izole oyun testi yapılmalı.

**Durum** — Kaynak taraması, SQL toplu kontrolleri ve dosya karşılaştırması tamamlandı. Bu rapor bir tasarımdır. Ürün kodu, SQL verisi, yapılandırma ve BinOut değişmedi. Derleme ve canlı oyun testi yapılmadı.

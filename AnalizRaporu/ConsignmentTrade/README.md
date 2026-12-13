# Consignment Trade araştırması ve vSRO simülasyonu

13 Aralık 2026 · [SQL modeli](Simulation.sql) · [Geri alınan test](Test.sql) · [Salt okunur kaynak kontrolü](Reference.sql)

**Sonuç.** Rigid’de yatırım, kervan hareketi, yük kaybı ve sonradan ödül alma akışı var. İstenen iki kervanın aynı anda çıkması, tam kayıpta sıfır yatırım getirisi, rakip bonusu ve Gold/Job EXP bütçeleri bu çalışmanın oyun kurallarıdır. Rigid’in birebir ekonomi ayarları olarak doğrulanmadılar.

## 1. Rigid’de doğrulanan işlem zinciri

Kaynak kökü `C:\Users\semih\Desktop\GitHub\decompile_rigid`. Bağlantılar Ghidra sözde koduna gider. Adresler yalnızca bu arşive aittir.

| Adım | Kanıt | Ne gösteriyor |
|---|---|---|
| İstemci | [0x7da820:206–209](../../../decompile_rigid/SRO_Client/functions/0x7da820.c#L206), [0x692ee0:260](../../../decompile_rigid/SRO_Client/functions/0x692ee0.c#L260) | `UIIT_STT_CONFLICT_INVESTMENT_TRADE`, `UIIT_STT_CONFLICT_CALCULATE_INVESTMENT_TRADE` ve başarılı yatırım başarımı. Tam NPC menü kimliği, kutu seçimi ve istemci paketi bilinmiyor. AgentServer taramasında ayrı bir ödeme işleyicisi doğrulanmadı. |
| Başlangıç | ShardManager [0x9c3e20:63–149](../../../decompile_rigid/SR_ShardManager/functions/0x9c3e20.c#L63), [0x9c2300](../../../decompile_rigid/SR_ShardManager/functions/0x9c2300.c#L13), [0x9c4150:59](../../../decompile_rigid/SR_ShardManager/functions/0x9c4150.c#L59) | `_CheckIntergrityConsignmentTrade`, JobType başına son `_ConsignmentTrade_Progress`, yeni kayıt için sekiz argümanlı `_Insert_ConsignmentTrade`. 1 ve 2 iç dizinde 0 ve 1’e çevriliyor. vSRO taraf numaraları buradan alınmamalı. |
| Teslim | GameServer [0x5caa60:50](../../../decompile_rigid/SR_GameServer/functions/0x5caa60.c#L50), [0x5cab60:52–64](../../../decompile_rigid/SR_GameServer/functions/0x5cab60.c#L52) | `_TCJob_CheckPossibleConsignmentTrade` asenkron kontrolü ve `_TCJob_InvestConsignmentTrade` içinde 0x7533 ile 1/4/1/1/4/4 bayt yazımı. Bunun vSRO istemci opcode’u olduğu varsayılmadı. |
| Yatırım | ShardManager [0x625d80:41](../../../decompile_rigid/SR_ShardManager/functions/0x625d80.c#L41), [0x62c090:44](../../../decompile_rigid/SR_ShardManager/functions/0x62c090.c#L44), [0x625e80:22](../../../decompile_rigid/SR_ShardManager/functions/0x625e80.c#L22) | Beş argümanlı `_Invest_ConsignmentTrade`, Commit ve Rollback yolları. |
| Durum | ShardManager [0x9c2b50:56](../../../decompile_rigid/SR_ShardManager/functions/0x9c2b50.c#L56), [0x626090:45–62](../../../decompile_rigid/SR_ShardManager/functions/0x626090.c#L45) | `ChangeProcessState` ve dört ayrı güncelleme çağrısı. Durum, yük, rota ve ödül çarpanı ayrı saklanıyor. |
| Hareket | GameServer [0x80c5a0:22](../../../decompile_rigid/SR_GameServer/functions/0x80c5a0.c#L22), [0x80c940:26–114](../../../decompile_rigid/SR_GameServer/functions/0x80c940.c#L26), [0x67d0c0:24](../../../decompile_rigid/SR_GameServer/functions/0x67d0c0.c#L24), [0x646260:56](../../../decompile_rigid/SR_GameServer/functions/0x646260.c#L56) | Hazırlık bildirimi, CH/WC/CA/EU rota anahtarları, rotanın ilgili sunucuya bağlı olması, NPC grubunun ilerleme bildirimi ve son konum kontrolü. |
| Yağma | ShardManager [0x9c2470:28](../../../decompile_rigid/SR_ShardManager/functions/0x9c2470.c#L28), GameServer [0x80d600:55–90](../../../decompile_rigid/SR_GameServer/functions/0x80d600.c#L55) | `DropTradeItems` ve `DropItems` rota, grup ve karakter kontrolleri yapıyor. Düşen yük ile rakip tarafa sabit bonus ödenmesi ayrı davranışlar. |
| Hesaplaşma | GameServer [0x4f8fb0:40](../../../decompile_rigid/SR_GameServer/functions/0x4f8fb0.c#L40), [0x4f90f0:43](../../../decompile_rigid/SR_GameServer/functions/0x4f90f0.c#L43), [0x4f8930:27](../../../decompile_rigid/SR_GameServer/functions/0x4f8930.c#L27), [0x815830:232–244](../../../decompile_rigid/SR_GameServer/functions/0x815830.c#L232) | Önceki ödül kontrolü, iki girdi ve altı çıktı ile hesap, ödüllendirilen yatırımın temizlenmesi ve mesleğe özel ödül eşyası anahtarları. |
| Denetim | ShardManager [0x62a3d0:76–88](../../../decompile_rigid/SR_ShardManager/functions/0x62a3d0.c#L76), [0x627390:35](../../../decompile_rigid/SR_ShardManager/functions/0x627390.c#L35) | Ödüller ProgressID ve CharID ile aranabiliyor. Tamamlanma kaydı kaynakta `_CompeltedConsignmentTradeLOG` olarak yazılmış. |

## 2. Yerel SQL ile çapraz kontrol

**Kaynak ayrımı.** `SR_R_Shard1` eşleşen prosedürler içeren ayrı bir referans veritabanı. Rigid ile aynı sürüm olduğu kanıtlanmadı. [Reference.sql](Reference.sql) sorguları iki veritabanını yalnızca okur.

| Nesne | SR_R_Shard1 | SRO_VT_SHARD |
|---|---|---|
| `ITEM_TRADE_SPECIAL_BOX` | ID 33454, Service 1 | ID 38025, **Service 0** |
| NameStrID128 ve TypeID1–4 | SN_ITEM_TRADE_SPECIAL_BOX, 3/3/8/3 | Aynı |
| Adında ConsignmentTrade geçen nesneler | Yatırım, sefer, ödül ve log tabloları ile prosedürler var | Sorguda sonuç yok |

Kutu için isim ve tür eşleşmesi kuvvetli adaydır. Rigid’de tam olarak bu RefObjID’nin tüketildiği doğrulanmadı. vSRO’da etkinleştirmeden önce Media verisi, kutunun edinim yolu ve NPC kabul kontrolü doğrulanmalı. Hiçbir Service değeri değiştirilmedi.

- Referansta `NEW_TRADE_INVESTMENT_COUNT=10`. ShardManager [0x9c3e20:135–148](../../../decompile_rigid/SR_ShardManager/functions/0x9c3e20.c#L135) değeri yuvarlayıp 100 ile çarpıyor. Bu veriyle hesaplanan iç değer **1000**. Tam kalkış koşulu ve orijinal saatler bilinmiyor.
- `_Invest_ConsignmentTrade(CharID,JobType,ProgressID,RefObjID,Count)` yatırım satırını yazar, son meslek seferinin TotalCount ve RemainCount alanlarını artırır. İletilen ProgressID ile son seferin farklı olabilmesi nedeniyle modelde yalnızca kilitlenen EventID kullanıldı.
- `_GetReward_ConsignmentTrade` içinde **R = RemainCount × (InvestCount / TotalCount) × Magnification**. StoneCount = ROUND(R,0). Yuvarlanan miktar R’den büyükse StatementCount 0, aksi halde 1. Diğer dört çıktı ProgressID, InvestCount, TotalInvestCount ve RemainCount. Görülen SUM(Count) filtresi yalnızca CharID kullanıyor. Simülasyon her seferi ve tarafı ayrıca sınırlar.
- Referans ayarları Hunter için `ITEM_TRADE_BLUESTONE`, Thief için `ITEM_TRADE_BLACKSTONE`. Kalan yük azaldıkça taş miktarı azalabilir. Bu formülden otomatik Gold, Job EXP veya ölümde bütün ödemelerin sıfırlandığı sonucu çıkmaz.

## 3. Önerilen vSRO algoritması

[TrijobMgr.cpp](../../SilkroadOnline/Server/SR_GameServer/TrijobMgr.cpp#L43) ve [AsyncQuery_Trijob.cpp](../../SilkroadOnline/Server/SR_GameServer/AsyncQuery_Trijob.cpp) mevcut meslek ve veritabanı bağlantı noktaları. Projedeki Caravan havuzu tek başına Rigid NPC rota yönetimini sağlamıyor. Taranan istemci, GS ve ShardManager kaynaklarında aynı ConsignmentTrade yöneticisi bulunmadı.

1. **Etkinliği aç.** Her kalkış için benzersiz EventID, DueUTC, ortak Capacity ve kervan başına iki ödül bütçesi tanımla. H ve T simülasyon etiketleri. İki taraf ortak doluluk sayacına katkı verir, getirileri ayrı hesaplanır. Oyuncunun tarafı teslim anında sabitlenir.
2. **Kutuyu teslim al.** GS oturum, NPC, mesafe, meslek, envanter sahipliği, slot, eşya kimliği ve adedi doğrular. Modelde Player.Boxes yalnızca geçerli kutuları temsil eder. Invest işleminde etkinlik kilitlenir, RequestID kontrol edilir, kutu azalır, Deposit yazılır ve Total artar. Taşan miktar bölünmeden reddedilir. Aynı istek aynı içerikle tekrar gelirse etkisizdir.
3. **Kalkışı tetikle.** Invest içinden Tick çağrılır. Saat için ShardManager veya SQL Agent periyodik olarak TickDue çağırır. Saat gelince teslim kapanır. Toplam pozitifse ve saat geldiyse veya kapasite dolduysa tek işlemde iki Caravan satırı Q durumuna girer. Boş etkinlik kalkmaz. Bir taraf boşsa o kervan da çıkar, varışta yatırım ödemesi üretmez. Modelde rakip bonusu sabittir ve boş tarafın kervanı da bonus verebilir. Canlı ekonomi için bu seçeneği ayrıca değerlendirin.
4. **NPC’leri oluştur.** Q satırları kalıcı spawn talebini temsil eder. GS her Token için tek bir grup oluşturur, rotayı bağlar ve SpawnAck ile M durumuna geçirir. Yeniden bağlantıda önce aynı Token için dünyadaki grubu ara. Başarısız spawn için aynı kimlikle tekrar dene. SQL trigger içinde ağ çağrısı yapılmaz.
5. **Varışı doğrula.** GS son rota noktası, hedef şehir bölgesi, yaşayan kervan ve Token eşleşmesini doğrular. Finish A, yalnızca o tarafın yatırımcılarını toplar. Her bütçe için pay = bütçe × oyuncu kutusu / tarafın toplam kutusu. Önce tam kısımları öde, sonra artan birimleri en büyük kalanlara dağıt. Eşitlikte küçük CharID önceliklidir.
6. **Yıkımı doğrula.** GS hedef grubun yok edildiğini doğrular. Combat listesine yalnızca o çatışmaya katılan doğrulanmış karakterler girer. Finish D aynı tarafı ve yenilen yatırımcıları dışlar. Kalan rakiplere eşit ağırlıkla ayrı yağma bütçesi ödenir. Rakip yoksa 32 döner ve sonuç bekler. Çevresel ölüm ve sunucu kapanışı için canlı sistemde ayrıca iptal/iade kararı gerekir.
7. **Bir kez öde.** Finish kervan satırını kilitler. Payout anahtarı Token ve CharID’dir. Bakiye ve son durum aynı işlemde yazılır. Tekrar aynı sonuç etkisizdir, çelişen sonuç reddedilir. Modelde önce kabul edilen geçerli sonuç kazanır. Gerçek oyunda GS olay sırasını kesinleştirip tek sonuç göndermelidir.

| SQL dönüşü | Anlam |
|---|---|
| 0 | Başarı veya aynı başarılı isteğin tekrarı |
| 10 / 11 | Geçersiz miktar veya istek kimliği / kimlik farklı içerikle kullanılmış |
| 12 / 13 / 14 | Etkinlik kapalı, eksik veya kapasite yetersiz / oyuncu veya kutu yetersiz / taraf değişmiş |
| 20 | Spawn onayı için geçersiz kimlik veya durum |
| 30 / 31 / 32 | Geçersiz sonuç / geçersiz durum veya çelişki / uygun rakip yok |

## 4. Test ve kapsam

Bu klasörde yeni bir SQLCMD oturumunda çalıştırın. Test.sql, Simulation.sql dosyasını kendisi dahil eder.

```powershell
sqlcmd -S . -E -C -b -W -d tempdb -i Test.sql
```

| Senaryo | Beklenen ve gözlenen |
|---|---|
| 5 kutu, H tarafı 1+2, T tarafı 2 | Eşik dolunca iki Q kaydı. Tekrar Tick ikinci çift üretmedi. |
| H varışı, Gold 100 ve Job EXP 11 | 1 kutuya 33/4, 2 kutuya 67/7. Toplam kayıpsız. |
| T yıkımı, bonus 21/5 | T yatırımcısı 0/0. İki H katılımcısına 11/3 ve 10/2. İlk oyuncunun iki işlem toplamı 44/7. |
| İkinci etkinlik 1/9 doluluk | Saat geçince iki kayıt. H yatırımcısı yok, T yatırımcısı 90/10 aldı. Önceki yatırım taşınmadı. |
| Geçersiz yollar | Kutu eksikliği, kapasite aşımı, süresi geçmiş teslim, değiştirilmiş istek, erken bitiş, dost saldırısı ve çelişen sonuç reddedildi. Yinelenen teslim, onay ve bitiş çoğalma yaratmadı. |

Son çıktı `PASS - two events, four caravans, rollback OK`. Test aynı bağlantıda sıralı çalıştı. Gerçek paralel oturum yarışı, NPC hareketi ve oyun içi ödeme sınanmadı. Tüm test DDL ve DML işlemleri tempdb içinde geri alındı.

**Canlıya geçiş sınırı.** Bu paket kurulum betiği değildir. Saat görevi kurulmadı. Gerçek envanter ve meslek EXP’sine doğrudan SQL yazılmamalı. ShardManager kalıcı eşya tüketimini yatırım kaydıyla aynı işlemde tamamlamalı. GS çevrimiçi envanteri yalnızca aynı oturuma ait başarılı sonuçla yenilemeli. Çevrimdışı ödüllerde kalıcı ödeme kuyruğu ve alıcıda aynı Token/CharID anahtarıyla tekrar koruması gerekir. Rota kimlikleri, NPC referansları, meslek eşlemesi, saldırı uygunluğu ve seviye sınırları canlı testten önce ayrıca doğrulanmalı.

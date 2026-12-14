# Konsinye kervanı · grup hareketi

14 Aralık 2026. [Yönetici](../SR_GameServer/ConsignmentMgr.cpp), [dizilim](../SR_GameServer/ConsignmentFormation.h), [sunucu](../SR_GameServer/GObjMob.cpp), [istemci](../../Client/client/Entity/CICMonster.cpp).

## Rigid kaynak izi

Ghidra sözde kodu decompile_rigid/SR_GameServer/functions altında. Fonksiyon adları günlük metninden, satırlar yerel arşivden alındı.

| Dosya ve satır | Gözlem | Uygulama |
|---|---|---|
| 0x80c940.c 26–115 | Start_ConsignmentTradeMove, CH/WC/CA/EU rota seçimi ve bağlı rota kontrolü, 0xBD4B içinde üç 4 baytlık yazım | Mevcut CT.Route ve CT.Convoy kullanılır. Rigid paketi taşınmadı. |
| 0x67f600.c 47–109 | SpawnAllFlockMemebers rota yoksa hata veriyor. Grup kaydıyla eşleşen üyeler için taktik oluşturuluyor, ObjChar denetleniyor. | Tek sefer ve taraf altında üye listesi ve her üyenin dünya kimliği tutulur. |
| 0x67ecf0.c 41–66, 0x67efb0.c 109–119 | Sıradaki rota dizini sınanıyor, taktik yenileniyor. Yeniden doğuşta geçerli üye aranıyor. | Her üyenin ayrı hedefi var. Ölen üye kayıp sayılır. Savaş dışı silinen üye son kayıtlı noktada tekrar oluşturulur. |
| 0x646260.c 46–68, 0x67d0c0.c 24–34 | Son konum, karakter ve FlockID günlüğü. 0x354C ile patrol bilgisi gönderiliyor. | Taşıyıcılar birlikte noktaya ulaşınca tek SQL bildirimi gönderilir. |
| 0x80d600.c 55–94 | DropItems, rota sahipliğini, grubu, üyeyi ve ObjChar nesnesini denetliyor. | Üye kaybını sefer kaybından ayırdık. Mevcut Gold/Job EXP hesabı korundu. Yere yük bırakma veya kısmi ödeme eklenmedi. |

## vSRO kararları

- Beş taşıyıcı ve iki muhafız test düzenidir. Rigid üye sayısı veya görseldeki model kimlikleri doğrulanmadı. İki tarafta da üye 0 büyük binek, 1–4 öküz, 5–6 muhafız. Yük görünümü modelin parçası. Ayrı sandık eklenmedi. Sunucuda her üye kendi canı olan meslek NPC’sidir.
- Sunucu yalnızca yayın sırasında işaret baytının üst dört bitini lider için 12, diğer taşıyıcılar için 13, muhafız için 14 yapar. Alt dört bit, avatar baytı ve mesaj boyu korunur. Genel NPC şablonları değişmez. Taşıyıcıda bağımsız AI kapalıdır. Muhafızlarda mesleğin mevcut AI davranışı sürer. İki taraf ayrı şeritlerde ilerler.
- 3. seferde Hunter 4. noktadan sonra Actor 0 ile kaybolmuştu. CGObjMob::SetRegion bölgenin IsBattleField alanı sıfırsa yaşam durumunu 3 yapıyor. _RefRegion 24744 için 1, 25000 için 0. Bu kod ve sınır doğrulandı. Önceki seferin olay nedeni ayrı loglanmadığı için bu nedensellik çıkarımdır.
- Jangan güney kapısında son güvenli dış noktaya gelen taşıyıcılar kendi hedeflerinin 15 birim yakınına ulaşınca beşinci adım SQL varışı sayılır. Şehir içi hareket emri gönderilmez. Duraklatmada ölü üyeler geri gelmez. Tam GS yeniden başlatmasında üye kayıpları bellekten silinir.
- [TestFormation.ps1](TestFormation.ps1) gerçek grup kodunu [C++ testine](TestFormation.cpp) alır. Dünya, hareket ve SQL çağrıları taklit edilir. İki taraf, 14 ayrı üye, ilk yayın, grup aralıkları, lider kaybı, muhafız kaybı, teknik silinme, duraklatma, iki varış, çift bildirim ve tam yağma sınanır. Test.sql ayrı olarak tempdb kullanır.
- Canlı kontrol için iki yeni ikiliyi birlikte kullanın. /ct start ile kapı dışından izleyin. /ct stop ve /ct start ile tekrar hareketi deneyin. CT.Audit üzerinde ActionID 5 ardından 6 ve CT.Convoy üzerinde Outcome 1 beklenir. Tüm yük hayvanları öldürülürse ActionID 7 ve Outcome 2 beklenir. Boş sefer ödeme üretmez.

## Binek ve efekt denetimi

Rigid Client v 4.0 Media.pk2 içinde TRADE_COS_T_COW4–7 ve TRADE_COS_T_THIEF_COW1–4 aynı dört model ailesini kullanıyor. Aşağıdaki sıra veri dosyasındaki kayıt sırasıdır. 0x67f600.c grup üyelerini veriden alıyor. Rota başına model seçimi ve sayıları doğrulanmadı.

| Model | Rigid tüccar / kaçakçı | BinOut/Client_Bin/Media.pk2 |
|---|---|---|
| Behemoth | 35161 / 35748 | 22692 COS_T_BEHEMOTH |
| Gergedan | 35162 / 35749 | 23258 COS_T_RHINOCEROS_20 |
| Beyaz fil | 35163 / 35750 | 23250 COS_T_WHITEELEPHANT_20 |
| Öküz | 35164 / 35751 | 3915 COS_T_COW1 |

[LeaderModel](../../ConsignmentTrade.h) varsayılanı Behemoth. Rhino veya WhiteElephant seçilirse istemci yeniden derlenir. Üye kaybı diğer hayvanların rolünü değiştirmez. Bu dağılım yerel test seçimidir.

CICMonster::ReadSpawnData, hedefleme için meslek NPC kaydını korur. Görsel için model ve FindCharLodData hayvan kaydından alınır. İki arşivde COS_T_BEHEMOTH için 7 ve 0,14,-40, COS_T_COW1 için 3.5 ve 0,14,-3.6 ile hit_2_redblood var. CIDecoDamageEffect hasar ve görüntü seçeneklerine göre vuruş efektini seçer. Hasarsız vuruşta görünmez. Modelin doğuş efekti yoksa görünür alana girişte CICCos içindeki SYSTEM_PET_APPEAR bir kez oynatılır. Lider etiketinde mevcut işaret kullanılır. Rigid özel sürekli aura veya belirli bir saldırı efekti doğrulanmadı.

Canlı kontrol için iki yeni ikiliyle /ct start, görüş alanından çıkıp geri giriş, rakip taşıyıcıya hasar, lider kaybı ve /ct stop ardından /ct start denenir. Efekt ayrıntısı açıkken doğuş ve isabet kontrol edilir.

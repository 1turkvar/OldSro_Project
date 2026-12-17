# BR80 Old Cape sistemi ve OldSro uyarlama noktaları

**Öneri.** Klasik modda pelerin gerçek bir ekipman olsun. PvP takımı, GameServer’ın başarıyla tamamladığı eşya takma ve çıkarma işleminden türesin. İstemci pelerin modelini ekipman durumundan çizsin ve düşmanlık göstergesini sunucunun takım bildiriminden güncellesin. Mevcut `0x7516` renk seçici, modern modda kullanılmaya devam edebilir.

## BR80 ikililerinde doğrulananlar

| Modül | Adres | Gözlem |
| --- | --- | --- |
| İstemci | `0x007A2900` | `0xB034` → `0x007B0550`, `0x3038` → `0x007CFAE0`, `0x3039` → `0x007CFD20`. Bunlar eşya taşıma yanıtı ve ekipman görünüm güncellemeleridir. |
| GameServer | `0x00504AF0` | Envanter işlem tablosuna yönlendirir ve `0xB034` üretir. Hedef slot `8` için ayrı bir kontrol dalı içerir. |
| GameServer | `0x00519560`, `0x00519EB0` | Gövdeler kendi tanı metinlerinde sırasıyla `CGObjPC::AttachEquipItem` ve `CGObjPC::DetachEquipItem` adlarını kullanır. Eşya, slot ve envanter denetimleri var. |
| GameServer | `0x004DFD70` | Ekipman güncelleme yolunda `0x3039` ve `0x3038` oluşturur. |
| GameServer | `0x004620C0` → `0x00461DC0` | Pelerin adı yazılırken slot `8` üzerinden iki oyuncunun eşyası okunur. Yardımcı `no freebattle wear`, `VOUCHER_A` ve `VOUCHER_B` metinlerini içerir. Slot `8` ile klasik pelerinin ilişkisi bu çağrı zincirinden doğrulandı. |

[BR80 istemci paket tablosu](../../../decompile_sro_client/BR_80/SRO_Client/functions/0x7a2900.c#L257) · [Sunucu taşıma işleyicisi](../../../decompile_server_files/br_80/SR_GameServer/functions/0x504af0.c#L110) · [Takma](../../../decompile_server_files/br_80/SR_GameServer/functions/0x519560.c#L57) · [Çıkarma](../../../decompile_server_files/br_80/SR_GameServer/functions/0x519eb0.c#L48) · [Ekipman bildirimi](../../../decompile_server_files/br_80/SR_GameServer/functions/0x4dfd70.c#L84) · [Slot 8](../../../decompile_server_files/br_80/SR_GameServer/functions/0x4620c0.c#L157) · [Pelerin adı](../../../decompile_server_files/br_80/SR_GameServer/functions/0x461dc0.c#L37)

Dört BR80 arşivinde `.c` gövdelerinde doğrudan `0x7516` ve `0xB516` sabitleri eşleşmedi. Bu tarama dolaylı tablo, çözülemeyen kod ve genel paket iletimini kapsamaz. AgentServer ile SR_ShardManager için pelerine özel bir fonksiyon doğrulanamadı. BR80’in eksiksiz eşya paketi düzeni, özgün takma bekleme süresi, güvenli alan kuralları ve spawn alanlarının byte düzeyindeki yapısı açık. Önerilen `0xB516` kullanımı OldSro uyumluluğu içindir. Eşya ve görsel bildirimin BR80’deki asıl zincire ait olduğu kaynaklardan doğrulandı.

## SRO_ClientLib ne yapıyor?

- `MiscFuncs::MiscFuncs`, takma ve çıkarma işlevlerine sabit adresli detour kuruyor. `ProcessEquipUnequipItemRequest`, `GetCapeModeByRefId` ile kayıtlı eşya kimliğini arıyor. `IL_OnItemEquip`, eşleşen eşya için normal taşıma akışını kesip `EnterPvpMode(mode)` çağırıyor. `IL_OnItemUnequip`, `EnterPvpMode(0)` çağırıyor ve hedef envanter slotu olarak `13` saklıyor. OldSro’da `13` ilk envanter slotudur. Gerçek eşya taşımayı mevcut slot seçimi üzerinden yürütmek gerekir. [MiscFuncs.cpp](../../../../SRO_ClientLib/SRO_ClientLib/MiscFuncs.cpp#L36) · [MiscFuncs.h](../../../../SRO_ClientLib/SRO_ClientLib/MiscFuncs.h#L10) · [OldSro slot sınırı](../../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L1093)
- `ProtocolCore::OnNetMsgReceiving`, her `0xB516` için `SendCapeEquipUnequipPacket` çağırıyor. Bu dal sonuç, yerel GID ve bekleyen eşya işlemi eşleşmesini okumuyor. OldSro `SetFreeBattleTeam` bu yanıtı bölgeye yayınladığı için başka oyuncunun bildiriminde veya başarısız yanıtta da istemci taşıma isteği başlatabilir. Önerilen akışta `0xB516` yalnızca takım durumunu günceller, taşıma isteği kullanıcı girdisinden bir kez çıkar. `SendCapeClientPvp` sabit `04` yazar ve taranan `.cpp` dosyalarında çağrısı bulunmadı. [ProtocolCore.cpp](../../../../SRO_ClientLib/SRO_ClientLib/ProtocolCore.cpp#L26) · [MiscFuncs.cpp](../../../../SRO_ClientLib/SRO_ClientLib/MiscFuncs.cpp#L156) · [OldSro yayın yolu](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L10524)
- `SRO_ClientLib.cpp` içindeki on `AddPvpCapeRefItemId` çağrısı yorum satırında. Örnekler A–E sırasına `1–5` veriyor. OldSro istemci efektleri ve sunucu takım adları ile karşılaştırınca bu sıra A–D için eşleşmiyor. Detour adresleri `MiscFuncs` hedef derlemesine aittir. OldSro’da kaynak düzeyindeki eşya gönderici ve alıcı kullanılabilir. [Örnek kayıt](../../../../SRO_ClientLib/SRO_ClientLib/SRO_ClientLib.cpp#L28) · [OldSro takım adları](../../SilkroadOnline/Server/SR_GameServer/Transaction.cpp#L301) · [OldSro renk efektleri](../../SilkroadOnline/Client/client/Effects/EffectEnumTables.cpp#L331)

## Eşya ve takım eşlemesi

Çıkarılmış proje Media’sında on Çin pelerini `TypeID 3/1/7/5` taşır ve erkek/kadın `.bsr` model yolları bulunur. Aşağıdaki takım değerleri, Media’daki pelerin adı ile OldSro sunucu takım adı ve istemci renginin eşleştirilmesinden **türetilmiştir**. BR80 paket enum’u olarak kullanılmamalıdır. Aynı TypeID’nin bütün renklerde kullanılması nedeniyle renk eşlemesi yalnızca TypeID’den çıkarılamaz. Hedef shard referans tablosunda eşya kodu, cinsiyet ve model satırları ayrıca doğrulanmalı. [Media eşya kayıtları](../../BinOut/Tools/Pk2%20Tools/Media/server_dep/silkroad/textdata/itemdata_5000.txt#L1764) · [Media görünen adları](../../BinOut/Tools/Pk2%20Tools/Media/server_dep/silkroad/textdata/textdata_object.txt#L1522) · [Sunucu tür tanımı](../../SilkroadOnline/Server/SR_GameServer/GameWorldContextEX.cpp#L296)

| Eşya son eki | Erkek / kadın RefID | Pelerin | OldSro takım değeri |
| --- | --- | --- | ---: |
| A | `3726 / 3731` | Blue Dragon, mavi | `3` |
| B | `3727 / 3732` | White Tiger, beyaz | `4` |
| C | `3728 / 3733` | Jujak, kırmızı | `1` |
| D | `3729 / 3734` | Hyunmu, gri | `2` |
| E | `3730 / 3735` | Prodigy, sarı | `5` |

Tarihsel Legend X duyurusu eski eşya akışından Action menüsündeki renk seçimine geçişi anlatıyor. SeaSRO’nun eski rehber aktarımı dört rengin kendi takımıyla müttefik olduğunu, Prodigy’nin kendi rengiyle de rakip olduğunu belirtiyor. SRO Codex aynı eşya kodunun yeni sistemde kozmetik olarak kullanılabildiğini kaydediyor. Bu yüzden Media’da eşyanın bulunması tek başına PvP etkinleştirdiğini kanıtlamaz. [Legend X duyuru arşivi](https://www.elitepvpers.com/forum/silkroad-online/624192-news-ksro-legend-10-update.html) · [Free PvP eşya rehberi](https://cap110.seasro.com/guide/free-pvp/free-pvp-item-reference) · [Blue Dragon eşya kaydı](https://srocodex.com/item/blue-dragon-cape-male)

## GameServer’da değiştirilecek fonksiyonlar

| Dosya ve fonksiyon | Uygulama |
| --- | --- |
| [GItemEquip.cpp](../../SilkroadOnline/Server/SR_GameServer/GItemEquip.cpp#L542) · `CGItemEquip::CheckEquipSlot`, `CGItem::GetEquipSlot` | `GetEquipSlot` zaten TypeID3 `7` için `8` döndürüyor. Pelerini `IsFreeBattleEquip` ile ayırt et ve slot `8`, seviye, cinsiyet ve eşya uygunluğu denetimlerini koru. Rengi yetkili referans eşya tablosundan çöz. |
| [GObjPC_StorageManipulator.cpp](../../SilkroadOnline/Server/SR_GameServer/GObjPC_StorageManipulator.cpp#L1097) · `CGObjPC::StorageOp_MoveItem`, `AttachJobEquipItem`, `DetachJobEquipItem` | Bugün slot `8` geçişi iş ekipmanı yollarına gidiyor. Pelerin için tür temelli dal ekle. Çıkarmada kaynak eşya, takmada hedefe taşınan eşya belirleyici olsun. İş kıyafeti, dolu envanter, yer değiştirme ve bekleyen hareketin bitişi aynı taşıma sözleşmesini kullansın. |
| [GObjPC_MsgHandler.cpp](../../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L2612) · `CGObjPC::StorageOperation`, `ApplyEquipChanges` ve [GObjPC.cpp](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L6778) · `OnEquipMoved`, `CGObjChar::ApplyJobEquipMove` | Slot `8` için mevcut dünya uygunluğu kontrolünü kullan. Takım hesabını başarılı ve kesinleşmiş eşya güncellemesinden sonra, normal ve gecikmeli yolların ortak tamamlanma noktasında yap. Başarısız işlemlerde önceki ekipman ve takım durumu korunsun. Pelerin çıkınca `0`, aynı renk tekrar hesaplanınca yayın gereksiz. |
| [GObjPC_MsgHandler.cpp](../../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L6990) · `CGObjPC::OnFreeBattleTeamReq` ve [GObjPC.cpp](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L10524) · `SetFreeBattleTeam` | Klasik modda renk düğmesi üzerinden ayrı takım seçimini kapat. Mevcut canlılık, hareket ve oyun alanı denetimlerini pelerin takma geçişinde değerlendir. Sunucu takım değişiminde `0xB516` üzerinden yetkili değeri yayınlasın. Yeniden girişte ilk oyuncu verisinden önce slot `8` durumuyla takım değerini uzlaştır. |
| [GObjPC.cpp](../../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp#L7444) · `CGObjPC::CanDamageByAbnormal` ve [DataDrivenGameWorld.cpp](../../SilkroadOnline/Server/SR_GameServer/DataDrivenGameWorld.cpp#L725) · `CDataDrivenGameWorld::CanWearItem` | Mevcut takım `5` ve parti koşullarını referans al. Pelerin türü için dünya izinleri zaten ayrı değerlendiriliyor. Normal saldırı, anormal durum, COS ve etkinlik geçişlerinin aynı takım durumundan beslendiğini test et. |

## İstemcide değiştirilecek fonksiyonlar

| Dosya ve fonksiyon | Uygulama |
| --- | --- |
| [CIFEquipment.cpp](../../SilkroadOnline/Client/client/Windows/CIFEquipment.cpp#L452) · `CIFEquipment::DefaultReject`, `UpdateEquipSlot` ve [CICUser.cpp](../../SilkroadOnline/Client/client/Entity/CICUser.cpp#L1458) · `GetEquipSlotFromTypeId` | Slot `8` sürükleme ve görüntüleme yolunu pelerin eşyasıyla doğrula. TypeID3 `7` zaten `8`e eşleniyor. İş kıyafeti davranışını tür kontrolüyle koru. |
| [CGInterface.cpp](../../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L4826) · `CGInterface::SendItemMovePacket` ve [NetProcessInInner.cpp](../../SilkroadOnline/Client/client/Network/NetProcessInInner.cpp#L2530) · `CNetProcessIn::OnItemMoveResult`, `ApplyItemMove` | `0x7034` taşımasını mevcut `SItemOperation` yazıcısıyla gönder. Yerel ekipmanı `0xB034` onayıyla güncelle. Yanıttan ikinci bir `0x7034` üretme. |
| [NetProcessInObject.cpp](../../SilkroadOnline/Client/client/Network/NetProcessInObject.cpp#L1318) · `CNetProcessIn::OnItemEquipped`, `OnItemUnequipped` ve [CICUser.cpp](../../SilkroadOnline/Client/client/Entity/CICUser.cpp#L1432) · `CICUser::SetEquipVisual`, `RefreshModel`, `ReadSpawnData` | Yerel ve uzak oyuncuda gerçek model slot `8` ve eşyanın `.bsr` kaynağı üzerinden çizilsin. İlk spawn ve bölgeye yeniden girişte görünüm ekipmandan kurulsun. Gerekirse klasik pelerin, job modeli sınıflandırmasından açıkça ayrıştırılsın. |
| [CNetProcessSecond.cpp](../../SilkroadOnline/Client/client/Network/CNetProcessSecond.cpp#L1150) · `ApplyOwnPvpCape`, `ApplyUserPvpCape`, `OnFreePvpCapeAnswer` ve [CICUser.cpp](../../SilkroadOnline/Client/client/Entity/CICUser.cpp#L1382) · `UpdateNameEffects` | Takım, ad rengi ve düşmanlık durumunu sunucu verisinden uygula. Klasik modda modern kafa işareti ve renk seçici yan etkilerini kapat. `CICPlayer` ve `CICUser` spawn yollarında da aynı görünüm kuralını uygula. |
| [CICPlayer.cpp](../../SilkroadOnline/Client/client/Entity/CICPlayer.cpp#L1306) · `CICPlayer::ToggleFreePvpMode`, [CGInterface.cpp](../../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L5841) · `HOTKEY_FREE_PVP` dalı ve [CNIFFreeBattlePvpSlot.cpp](../../SilkroadOnline/Client/client/Windows/CNIFFreeBattlePvpSlot.cpp#L186) · `OnCapeClicked`, `OnCancelClicked` | Klasik modda Action ve kısayol modern renk isteği başlatmasın. Görsel eylem gerekiyorsa ekipman penceresine yönlendir. Modern mod `SendFreePvpCape` akışını kullanmaya devam etsin. |

## Uygulama sırası ve kabul testleri

1. Hedef shard eşya kayıtlarını ve mağaza eşleşmelerini karşılaştır. Klasik mod için tek referans-kodu–takım eşlemesi oluştur. Beş rengin kadın ve erkek modellerini doğrula.
2. GameServer’da takma ve çıkarmayı tamamla. Reddedilen işlem, dolu çanta, aynı anda iki istek, iş kıyafeti ve güvenli alan senaryolarında `slot 8 ↔ takım` tutarlılığını kontrol et. `0x7034/B034`, `0x3038/3039` ve seçilen takım bildiriminin sırasını iki test istemcisiyle kaydet.
3. İstemcide yerel ve uzak ekipman modelini, bölge değişiminden sonra spawn’ı ve yeniden giriş durumunu doğrula. Ölüm, canlanma, binek, COS, kale, CTF ve arena sınırlarını test et. Aynı renk müttefik, farklı renk rakip ve sarı–sarı rakip senaryolarını parti kuralıyla birlikte çalıştır. PvP ölümünde PK cezası ve diriliş davranışını ayrıca gözlemle.
4. Uygulama sonrası `build.cmd FAST=1 client` ve `build.cmd FAST=1 gameserver` çalıştır. Bu rapor aşamasında kod, Media ve DB değiştirilmedi. Derleme, paket yakalama ve canlı oyun testi yapılmadı.

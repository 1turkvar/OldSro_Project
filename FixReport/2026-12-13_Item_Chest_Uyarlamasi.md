# Item Chest uyarlaması

**Kapsam** Hesap bazlı eşya sandığı, teslim geçmişi, teslim isteği ve uygun F10 satın alımlarının sandığa yönlendirilmesi. [Paket incelemesi](../BugReport/2026-12-13_Feautures_v2_Incelemesi.md).

## Kullanım

- `Ctrl+J` Item Chest penceresini açar. **Sandık** bekleyen eşyaları, **Teslim geçmişi** alınanları gösterir.
- Sandıktaki bir eşyaya tıklamak teslimi o karakter için sıraya alır. GameServer normal yeniden girişte envanter belleğe yüklenmeden önce teslimi işler. Çanta doluysa eşya sandıkta kalır ve sonraki girişte denenir.
- Penceredeki **F10: Çanta / Sandık** düğmesi mevcut oturumdaki satın alma hedefini seçer. Varsayılan hedef çantadır. Sandık alımında mevcut mağaza fiyatı, erişim ve satış koşulları GameServer'da doğrulanır. Bu ilk sürüm, stok veya dönem kısıtlaması olmayan ve kiralama, özel taşıma veya adet sınırı taşımayan istiflenebilir eşyalarla sınırlı. Diğer paketler için **F10: Çanta** kullanılır.
- RollBook ve diğer etkinlik dağıtıcıları sonraki adım. `ItemChest.Deposit` sunucu tarafında kaynağı doğrulanmış ödül kayıtlarını da kabul eder.

## İşlem güvenliği

Satın alma için istemci bir GUID iletir. GameServer paket içeriğini ve bedelini kendi referanslarından oluşturur. SQL, hesap başına kilit altında önce sipariş ve sandık satırlarını yazar, sonra `SRO_VT_ACCOUNT.dbo._ConsumeSilkByGameServer` yordamını aynı işlemde çağırır. Hata halinde sipariş, sandık girdileri ve kısmi Silk kesintisi geri alınır. Aynı hesap ve sipariş kimliği, aynı parametrelerle ikinci bir ücret veya eşya üretmez. İlk sonucu doğrulanamayan istemciye yeniden denemeden sandığı kontrol etmesi bildirilir. [Mağaza doğrulaması](../SilkroadOnline/Server/SR_GameServer/GPackageItem.cpp) · [SQL işlemleri](../SilkroadOnline/Server/ItemChest/Install.sql).

Teslim, `_STRG_ALLOC_ITEM_NoTX` ile gerçek eşya ve seri kimliği alır. `_Items`, boş `_Inventory` yuvası ve sandık teslim kaydı tek işlemde güncellenir. Kimlik tahsisi veya yuva yazımı başarısız olursa eşya sandıkta bekler. Giriş işlemi hesap, karakter ve teslim kimliğini kullanır. Çevrimiçi oyunda sandık isteği yalnızca teslim kaydını sıraya alır. [Sunucu bağlantısı](../SilkroadOnline/Server/SR_GameServer/ItemChest.cpp) · [Envanter yükleme](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_CharDataLoader.cpp).

## SQL doğrulaması

İzole shard ve hesap fixture veritabanlarında ödeme, aynı siparişin tekrarı, değiştirilmiş siparişin reddi, ikinci para birimi reddedildiğinde iki veritabanında geri alma, yanlış hesap/karakter, dolu çanta, eşya kimliği tahsis hatası, tek teslim ve ücretsiz ödül geçti. Yerel `SRO_VT_SHARD` üzerinde iki tablo ve üç yordam kuruldu. Kurulum kontrolünde sipariş ve eşya sayısı sıfırdı. [Test senaryoları](../SilkroadOnline/Server/ItemChest/Test.sql) · [Test çalıştırıcısı](../SilkroadOnline/Server/ItemChest/Test.ps1).

## 14 Aralık 2026 doğrulaması

- VC++ x86 FAST hedefleri `call toolchain\env.cmd && toolchain\ninja\ninja.exe -f build\fast\build.ninja -j4 build\fast\bin\sro_client.exe build\fast\bin\SR_GameServer.exe` ile tamamlandı. Son artımlı derleme çıkış kodu 0. İstemci günceldi, GameServer yeniden bağlandı. Çalışma ağacındaki diğer değişiklikler de derlemeye dahildir.
- BinOut ve derleme klasöründeki iki EXE ile iki PDB için SHA-256 eşleşti. İstemci zaten eşleşiyordu. Sunucu yedeği `build/upstream/features-v2-review/chest-20261214-001255/backup` altında.
- Client SHA-256 `5D5622654317252207B0F2415D2790294654723697C93DA0103CFDC98FEB85CB`
- GameServer SHA-256 `38ECA65C30A92253C368DE7915E6FE147313474E327571B8F8534A54B25765AE`
- `SilkroadOnline/Server/ItemChest/Test.ps1` çıkış kodu 0. Ek kontrollerde 60 bekleyen kayıt kabul edildi, kapasiteyi aşan sipariş ve azami istifi aşan adet bakiyeyi değiştirmedi. Teslim edilmiş kayıt yeniden sıraya girmedi. Ödeme ve kimlik tahsisi için izole test yordamları kullanıldı.
- Canlı F10 satın alımı ve yeniden girişte envanter teslimi denenmedi. Gerçek Silk harcanmadı. Oyunda Ctrl+J ile Sandık seçilip uygun bir F10 ürünü alındığında tek kesinti ve tek sipariş doğrulanmalı. Eşya seçilip yeniden giriş yapıldığında envanter ve geçmiş karşılaştırılmalı. İkinci girişte aynı eşya tekrar oluşmamalı.

## Minimap düğmesi — 14 Aralık 2026

[Alarm yöneticisi](../SilkroadOnline/Client/client/Windows/CAlramGuideMgrWnd.cpp) Item Chest için bağımsız bir düğme oluşturur. Macro açıksa önce Macro, ardından sandık yerleşir. Macro kapalıyken sandık kalır. Düğmeye sol tıklamak ve Ctrl+J aynı pencereyi açıp kapatır. Simge 40 × 40 tıklama alanının ortasında 32 × 32 olarak çizilir.

Paketin `icon\etc\itemmall_0.ddj` dosyası ile Media_TRSRO kopyasının SHA-256 değeri `FF207504FD65E5242BCC79ABDFDF21376BC8D91CE73E102711499AB94042FDA8`. Dosyanın tamamı aktif Media.pk2 içinde 229328282 konumunda bulundu. Arşiv değiştirilmedi. Bu kontrol arşiv dizininden yüklemeyi veya oyun içi çizimi doğrulamaz.

FAST Ninja istemci hedefi 8/8 tamamlandı. EXE içinde simge yolu ve araç ipucu doğrulandı. BinOut EXE ve PDB özetleri derlemeyle eşleşti. Güncel istemci SHA-256 5015CAE349C2A3F6A20D471C1291E2C6EB7A28689048A6CD5280D3CDFF26923F. Canlı görüntü ve tıklama testi bekliyor.

Son sürüm için [14 Aralık 2026 uyarlaması](2026-12-14_Features_v2.md) geçerlidir.

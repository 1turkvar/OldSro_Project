# Silk ödemesi ve eşya teslimi

14 Aralık 2026 · [SQL incelemesi](../DB_Report/README.md) · İlk öncelik · SQL kuruldu, FAST GameServer BinOut'a aktarıldı. Canlı oyuncu satın alması denenmedi.

## Kaynak ve kök neden

İlk rapordaki iki eski prosedür dört değerle sekiz parametreli ödeme çağrısı yapıyordu. Normal oyun akışını izleyince ek bir yol bulundu.

1. [GObjPC_MsgHandler.cpp](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp) içinde StorageUpdate_Post, 0x18 işlemini AQ_StorageUpdaterForPacakageItem sınıfına yönlendiriyor. Ek GUID taşıyan Item Chest akışı ayrı.
2. [GPackageItem.cpp](../SilkroadOnline/Server/SR_GameServer/GPackageItem.cpp) içinde CGShop::BuyItem eşyaları geçici yuvalara yerleştiriyor. PayPrice sunucu fiyatını Silk, hediye ve puan olarak bölüyor.
3. Eski _STRG_ADD_PACKAGEITEM_CORE içinde L531 COMMIT, L535 _UPDATE_COST çağrısıydı. Stoksuz işlemde ödeme öncesinde eşya kalıcı hale gelebiliyordu. Stoklu dış işlemde iç hata yolu adlandırılmış geri almaya ve telafi yazımlarına dayanıyordu. ACCOUNT prosedürü önce bir bakiyeyi yazıp diğerinde yetersizlik döndürebiliyordu.

## Uygulanan kod

[GameServer değişikliklerinin tamamı](2026-12-14_Silk_Odeme_Teslim.patch) · [ACCOUNT prosedürü](../SilkroadOnline/Server/SilkPayment/Account.sql) · [SHARD prosedürleri](../SilkroadOnline/Server/SilkPayment/Shard.sql)

- dbo._ConsumeSilkByGameServer sekiz parametreyi ve bakiye dönüşlerini korur. UPDLOCK ve HOLDLOCK altında tekil hesap ve üç bakiye kontrol edilir. Tek UPDATE ile satış günlüğü aynı işlemde yazılır. Çağıran işlem açmışsa onu onaylamaz. Böylece ItemChest.Deposit kendi geri alma hakkını korur.
- dbo._SilkPurchase hesap ve karakter ilişkisini, envanter boyutunu, paket bileşenlerini, stok ve beklenen yuvaları denetler. Ödeme, günlük, seri, havuz, eşya, envanter ve _SilkPurchaseReceipt aynı işlemde yazılır. Başarı satırları COMMIT sonrasında döner. İş kuralı reddinde geri alma yapılır. SQL istisnası geri alınıp tekrar iletilir.
- Eski EXP ve EQUIP_NORMAL imzalarına sonda isteğe bağlı RequestID eklendi. İki giriş, paket çekirdeği ve stoklu giriş yeni prosedüre bağlandı. Paket çekirdeğindeki diğer işlem türleri korunuyor. Eski tek eşya yolunda paket numarası bulunmadığı için 0 kullanıldı. ShardID ve IP, mevcut _UPDATE_COST uygulamasındaki gibi 0. Tanımsız bir paket numarası eşya ID'sinden türetilmedi.
- [AsyncQuery_Storage.cpp](../SilkroadOnline/Server/SR_GameServer/AsyncQuery_Storage.cpp) içinde iş oluşturulurken UUID bir kez üretilir. SQL metni yeniden çalışırsa aynı UUID ile ikinci teslim reddedilir. Beklenen her yuva ve referans kimliği, iki ve sekiz onaltılık basamakla gönderilir. Dönüşte kimlik, seri, referans, yuva, JID, karakter ve sahip nesne kontrol edilir. [GPackageItem.h](../SilkroadOnline/Server/SR_GameServer/GPackageItem.h) ve GPackageItem.cpp içinde FinishSilkStock ile mağaza stok bildirimi SQL sonucu sonrasına taşındı.

Ödeme sözleşmesinin etkin çağrısı aşağıda. Başarısızlıkta Reject dalı işlemi geri alır.

```sql
EXEC @pay=SRO_VT_ACCOUNT.dbo._ConsumeSilkByGameServer
    @JID,@a OUTPUT,@g OUTPUT,@p OUTPUT,0,@CharID,@PackageID,0;
IF ISNULL(@pay,0)<>1
BEGIN
    SET @err=CASE WHEN @pay<0 THEN @pay ELSE -3003 END;
    GOTO Reject;
END;
```

## Test sonuçları

[Test.ps1](../SilkroadOnline/Server/SilkPayment/Test.ps1) ve [Cases.sql](../SilkroadOnline/Server/SilkPayment/Cases.sql) iki geçici veritabanında sentetik satırlar ve yerel SQL'den alınan yardımcı prosedür tanımları kullanır. Test kataloglarını kendi oluşturup kaldırır. Cases.sql tek başına çalıştırılmamalı.

```powershell
pwsh -NoProfile -File SilkroadOnline/Server/SilkPayment/Test.ps1
```

| Koşul | Gözlenen |
|---|---|
| Tekrar kurulum ve mevcut girişler | İkinci kurulum geçti. Stoksuz, stoklu, EXP ve EQUIP_NORMAL yolları denendi. |
| Kısmi ödeme riski | Yetersiz hediye veya puanda kalıcı kısmi kesinti yok. Sıfır, negatif ve yanlış sahip reddedildi. |
| Paket, eşya ve stok | Yığın, ekipman, büyü özellikli eşya ve simya taşı teslimi geçti. Stok yoksa -200. |
| İkinci kalemin referansı yanlış | Bakiye, satış, stok, fiş, eşya, havuz, seri ve envanter değişmedi. |
| Tekrar ve dolu yuva | Aynı UUID ile farklı boş yuvaya tekrar -6003, dolu yuva -1002. |
| Satış günlüğünde zorlanan SQL 547 | Bakiye, stok ve fiş geri alındı. Açık işlem kalmadı. |
| Dış işlem | Ödeme çağrısı dış işlemi kapatmadı. Çağıranın ROLLBACK işlemi bakiyeyi geri getirdi. |
| İki bağlantı, iki istek, tek satışlık bakiye | Bir satış günlüğü, bir eşya, sıfır bakiye. |
| Sonuç biçimi | Tek eşya için bir eşya ve üç bakiye satırı. Yedi alanın SQL türleri 27 baytlık paket yapısıyla eşleşti. |

İlk kurulum stok tablosundaki Korean_Wansung_CI_AS ile SQL_Latin1_General_CP1_CI_AS farkında geri alındı. Grup kodu yerel değişkenle karşılaştırıldı. Test veritabanına aynı fark eklendi. Sonraki kurulumda altı prosedürün bağımlılıkları doğrulandı ve iki veritabanı birlikte onaylandı. Kurulu prosedürde geçersiz karakter ile sonuç -6001, açık işlem 0, teslim fişi 0. Gerçek hesap bakiyesi harcanmadı.

## Derleme ve aktarım

build.cmd FAST=1 gameserver ilk denemede Python'u bulamadı. Taşınabilir Python ile bağlantı tamamlandı, ilk otomatik aktarım açık EXE nedeniyle WinError 32 verdi. Sunucu kapatıldıktan sonra son sürüm VC++ 2005 SP1 ortamında FAST Ninja hedefiyle 23/23 adımda derlendi. Çıkış kodu 0.

```bat
call toolchain\env.cmd
toolchain\ninja\ninja.exe -f build/fast/build.ninja gameserver
```

BinOut/Server_Bin dosyalarının SHA-256 değerleri derleme çıktısıyla eşleşti.

| Dosya | SHA-256 |
|---|---|
| SR_GameServer.exe | 558D7460924611A25BF5FAA955AAF0F8D4F18DE2ACE37F35C02261E3D52044ED |
| SR_GameServer.pdb | B0FF9F30AEB94FD36CB35F747384F86D2B556C2BE345F255A4EAAFD7BAF7206F |

Önceki beş prosedürün tanımları ve previous.exe / previous.pdb yerel build/silkfix altında. Bu dizin Git dışında, temiz derleme öncesinde yedekleri ayrıca saklayın. Geri dönüşte her iki katmanın sürümlerini birlikte değerlendirin ve satış fişlerini silmeyin.

## Kalan doğrulama

Canlı oyunda stoklu ve stoksuz alımı, dolu envanteri, kiralık eşya bilgisini, stok bildirimini ve yeniden girişte bakiye ile eşyayı karşılaştırın. Kiralama kaydı mevcut ayrı GameServer adımında kalıyor. SQL reddinde istemcinin mevcut bağlantı kapatma davranışı canlı sınanmadı. Tekrar koruması aynı iş kimliğiyle sınırlı. Ayrı oyun paketleri yeni birer iş oluşturur. GUID göndermeyen eski çağrılar farklı oturumlarda aynı ticari talep olarak tanınamaz. Normal mağaza fiyatı GameServer tarafından hesaplanır.

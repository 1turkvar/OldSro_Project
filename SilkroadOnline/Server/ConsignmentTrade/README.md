# Consignment Trade · vSRO

Tek GameServer örneği ve SRO_VT_SHARD için test kurulumu. [Araştırma](../../../AnalizRaporu/ConsignmentTrade/README.md), [oyun kodu](../SR_GameServer/ConsignmentMgr.cpp), [ortak mesajlar](../../ConsignmentTrade.h).

## Kurulum

Bu dizinden SQLCMD ile çalıştırılır. Test kendi nesnelerini tempdb içinde geri alır. Install.sql mevcut ayarları korur ve kutu referansını etkinleştirir.

```powershell
sqlcmd -S . -E -C -b -d tempdb -i Test.sql
sqlcmd -S . -E -C -b -d SRO_VT_SHARD -i Install.sql
```

İstemci ve GameServer aynı sürüm olmalı. İlk çalıştırmada shard referans verisini yeniden yüklemek için modülleri normal sırada başlatın. Aynı rota için birden fazla GS çalıştırmayın. Çoklu GS sahiplik protokolü yoktur.

## Oyun testi

1. GM ile Jangan güney kapısının dışına gidin. Boş seferde /ct start iki ayrı grup oluşturur. Her grupta beş taşıyıcı ve iki muhafız vardır. [Grup hareketi ve kaynak incelemesi](Formation.md) ayrıntıları açıklar. Test rotaları 24744 bölgesinde X 1010 ve 960, Z 600 civarından başlayıp 24744 bölgesinde Z 1895 kapı noktasında biter. 25000 bölgesindeki son hedef mantıksal varıştır. CT.Route içindeki ara noktalar öneridir. NavMesh ve agresif NPC davranışı oyunda doğrulanmalıdır.
2. /ct stop ile NPC’leri kaldırıp son kayıtlı noktada duraklatın. /ct start aynı seferi kayıtlı noktadan yeniden doğurur. Can ve savaş durumu yeniden oluşturulur. /ct end kalan seferleri iptal eder. **İptal edilen kervanın kutuları iade edilmez ve ödül verilmez.** Daha önce tamamlanmış kervanın ödemesi korunur.
3. Yatırım testi için aktif bir meslek seçin. Thief 2 veya Hunter 3 gerekir. GM yetkili karakterde /MakeItem ITEM_TRADE_SPECIAL_BOX 3 ile kutu oluşturun. NPC_CH_SPECIAL veya mesleğinize uygun Hunter/Thief yetkilisinde “Consignment Trade - deposit first box stack” seçeneği ilk yığının tamamını tüketir. CT.Investment satırında ItemID, Qty, CharID ve Side kontrol edilir. Tüketilen kutunun _Inventory bağlantısı kaldırılır. _Items satırı geçmiş kaydı için kalır.
4. Varsayılan eşik toplam 1000 kutudur. Günlük saat 17 UTC, Türkiye saatiyle 20.00. Ayarlar CT.Settings içindedir. Saat ve ödül değişiklikleri yeni turda alınır. /ct start ile eşiği beklemeden kalkış yapılabilir.
5. Her kervanın varış bütçesi 1.000.000 Gold ve 10.000 Job EXP. Aynı tarafta 1 ve 2 kutu yatıranlara 333.333/3.333 ve 666.667/6.667 düşer. İki tarafın yatırımları ayrı hesaplanır. Birlikte saldıran rakip meslek kıyafetli oyuncular, son vuruş da rakipten geldiyse 250.000 Gold ve 2.500 Job EXP paylaşır. Boş kervan ödül vermez. Ek sabit bonus için özel NPC ölümünde normal oyuncu OnKill yolu kullanılmaz.
6. CT.Payout satırında Reserved boşsa kayıt ödeme bekler. Karakter uygun meslekle bağlı olduğunda GameServer teslimi ayırır. Karakter ve meslek kayıtlarının kalıcı güncellemesi Applied işaretiyle aynı işlemdedir. Reserved dolu, Applied boş satırlar uzun süre kalırsa GS kayıtları ve bakiyeyi karşılaştırın. Otomatik yeniden ödeme yapılmaz. Sefer sırasında yeniden başlatma son kayıtlı noktayı kullanır. Saldırgan listesi bellektedir.

## İzleme

```sql
SELECT TOP (5) * FROM CT.Round ORDER BY ID DESC;
SELECT TOP (10) * FROM CT.Convoy ORDER BY RoundID DESC, Side;
SELECT TOP (30) * FROM CT.Audit ORDER BY ID DESC;
SELECT TOP (30) * FROM CT.Investment ORDER BY Received DESC;
SELECT TOP (30) * FROM CT.Payout ORDER BY ID DESC;
```

Aşamalar 0 toplama, 1 hareket, 2 duraklama, 3 bitiş, 4 GM iptali. Kervan sonuçları 0 yolda, 1 varış, 2 yıkım, 3 iptal. Audit işlem numaraları Schema.sql içindedir. Yeni istemci isteği 0x75E1 ile DWORD NPC, BYTE slot ve WORD adet gönderir. Yanıt 0xB5E1 tek bayttır. GM işlemleri 0x7010 komut 50 altında 0xCE ve işlem baytı ile mevcut izin kontrolünden geçer.



# _SiegeFortress neden yeniden oluşturuldu? · 15 Aralık 2026

**Sonuç** — SQL Server varsayılan izi, SSMS sorgu penceresinden gelen DROP TABLE ve CREATE TABLE işlemlerinin ayrı ayrı tamamlandığını gösteriyor. Windows son dosya kaydı, komut sırası ve veri karşılaştırması birlikte değerlendirildiğinde kaynak çok yüksek olasılıkla proje altındaki `BinOut\Clean DB\2- Fortress Fix (All).sql`. SQL izinde TextData boş. Tam sorgu metni veya dosya yolu doğrudan SQL izinde kayıtlı değil.

## Olay zinciri

Yerel kayıt saatleri kullanıldı. 15 Aralık oturumu SPID 159, istemci PID 12324, uygulama Microsoft SQL Server Management Studio - Query. [İz sorgusu](2026-12-15_SiegeFortress_Trace.sql) varsayılan iz döngüsünde henüz silinmemiş kayıtları ve yapı karşılaştırmasını döndürür.

| Saat | Kaynak | Gözlem |
|---|---|---|
| 22.50.06,527 | Windows Recent | 2- Fortress Fix (All).sql kısayolu doğrudan bu projenin BinOut altını gösteriyor |
| 22.50.07,250 | Olay 47, alt sınıf 1 | Eski tablo 2102871154 silindi. İşlem 10157771 |
| 22.50.07,267 | Olay 46, alt sınıf 1 | Yeni tablo 483389387 oluşturuldu. İşlem 10157787 |
| 22.50.07,277 | Olay 46 | IX__SiegeFortress oluşturuldu |
| 22.50.07,280 | Olay 164 ve 46 | PRIMARY KEY eklendi. İşlem 10157822 |
| 22.50.08,615 | Windows Recent | 3- Fortress Fix.sql açılışına ait kısayol |
| 22.50.13,545 | Windows Recent | 6- SRO_VT_SHARD.sql açılışına ait kısayol |

13 Aralık 19.34.36'da SPID 60 ile 948771033 → 717818215, 14 Aralık 21.03.16'da SPID 120 ile 717818215 → 2102871154 geçişleri aynı SSMS olay dizisini gösteriyor. 15 Aralık 23.22'deki dış anahtar işlemleri ayrı tablo olan _SiegeFortressRequest üzerindeydi. Eski ve yeni PK ile yedi DEFAULT kimliğinin değişmesi tablo yeniden yaratıldığında SQL Server'ın bunları yeniden adlandırmasıyla uyumlu.

SHARD yordamlarında ilgili kalıcı tabloyu silip oluşturan kod bulunmadı. _SiegeFortressResetTempStruct_NoTx içindeki DROP hedefi #TMP_FORTRESS. İncelenen üç SQL Agent adımı sistem ilkesi geçmişi temizliğine ait. Son veritabanı restore kaydı 13 Aralık 19.11.25. DDL anında çalışan oturum artık açık değildi ve plan önbelleğinde özgün sorgu bulunamadı. Windows kısayolu tek başına bir betiğin çalıştırıldığını ispatlamaz.

## Risk ve kayıp değerlendirmesi

Özgün 2 numaralı dosyanın 3–4. satırları ödülleri ve yapıları boşaltıyor. 11. satır ana tabloyu siliyor, 13. satır yeniden oluşturuyor. 25, 28 ve 31. satırlar yalnızca 1, 3 ve 6 numaralı kaleleri sahipsiz ve vergisiz olarak ekliyor. 34 ve 38. satırlar indeks ve anahtarı oluşturuyor. Son dört UPDATE diğer kaleleri kapatıyor. Ayrı işlemler nedeniyle ilk silmeden sonra hata alınması tabloyu eksik bırakabilir. Özel izin, tetikleyici ve ek indeksler de kaybolabilir.

3 numaralı dosya belirli yapıları silip sahiplik ve vergi alanlarını sıfırlıyordu. 6 numaralı betik tüm shard temizliği kapsamında loncaları, karakterleri ve başka verileri de siliyor. Bu iki betikte ana tabloyu yeniden oluşturan komut yok. Sonraki DML komutlarının tamamının çalıştırılıp çalıştırılmadığı bilinmiyor.

| Kale | Özgün başlangıç yapısı | 3. betiğin elediği | Mevcut eşleşme |
|---|---:|---:|---:|
| 1 | 52 | 17 | 35 |
| 3 | 52 | 21 | 31 |
| 6 | 43 | 16 | 27 |

Karşılaştırma FortressID, RefEventStructID ve RefObjID üzerinden yapıldı. 147 başlangıç tanımının tamamı referans tablosunda mevcut. 93 kalıcı yapı ve altı ödül var. Üç kalede GuildID, TempGuildID ve Tax sıfır, CreatedDungeonCount NULL. Bunlar sıfırlanmış durumla uyumlu. Olay öncesi dolu olduklarını gösteren kanıt yok. SIMPLE kurtarma modelinde, yerel msdb geçmişinde 13 Aralık sonrası SHARD yedeği ve sunucuda bu DB'ye bağlı snapshot bulunmadı. Harici veya başka isimli bir yedek olasılığı açık. Geçmiş değerler tahmin edilmedi. Önceki veriler gerekiyorsa olay öncesi yedek ayrı bir veritabanına geri yüklenip FortressID ve lonca kimlikleri doğrulanmalı.

## Kurulan çözüm

- [Yeni 2 numaralı betik](2026-12-15_SiegeFortress.sql) mevcut kaleleri ve hizmet ayarlarını değiştirmiyor. Yalnız etkin ve eksik 1, 3, 6 kayıtlarını kurulu şemada tek işlemde başlatıyor. Mevcut yapı varken kale satırı eksikse sahipliği varsaymadan duruyor. Eksik tablo, bilinmeyen yapı referansı ve yarım işlemde hata veriyor. Mevcut ödül grubunu koruyor. Oyun sırasında kaybedilen yapıları yeniden eklemiyor.
- [Kurulum ve dosya geri dönüşü](2026-12-15_SiegeFortress_Install.ps1) özgün SHA-256 değerlerini doğruluyor. 3 ve 6 numaralı dosyaların başına ayrı tek kullanımlık oturum onayı, işlem ve hata geri alma kodu ekliyor. Normal çalıştırma 55101 ile duruyor. Bu mekanizma yanlışlıkla tüm dosyayı çalıştırmaya karşıdır. Seçili SQL satırları, eski açık SSMS sekmeleri ve harici kopyalar koruma dışında. **Eski sekmeleri kaydetmeden kapatıp diskteki dosyaları yeniden açın.**
- Yalnız doğrulanmış yedeği olan, bilerek sıfırlanacak çevrimdışı kopyada ilgili oturumun OldSroReset değeri kale için RESET_FORTRESS, tüm shard için RESET_ENTIRE_SHARD olarak ayarlanır. Onay betik başlamadan tüketilir. Bu işlemler verileri siler. Canlıda kullanılmamalı.
- BinOut Git dışında. Üç yerel dosya güncellendi. Özgün dosyalar `build\FortressFix_20261215\*.original` altında. Bu klasör derleme temizliğinden önce korunmalı. Bu yedekler yalnız betik dosyalarıdır. Veritabanı yedeği alınmadı. Kalıcı veritabanı nesnesi, oyun verisi veya C++ kodu değiştirilmedi.

| Dosya | Kurulum sonrası SHA-256 |
|---|---|
| 2 | D9D6CBFFB8D99C482667E3960A73725DB2D5CC5072A10D372C04A4988AF56FA4 |
| 3 | C31F0D8717F8B8C111753ADA25CA28B490264F24B499DCE754EFD26A3F66C3F3 |
| 6 | A452A920B00585276D156847AB772B6DC6A63B55125A05A871A05255EAFF49C4 |

## Doğrulama

Proje kökünde aşağıdaki komutlar kurulum durumunu gösterir ve [testleri](2026-12-15_SiegeFortress_Test.ps1) çalıştırır.

```powershell
& ./FixReport/2026-12-15_SiegeFortress_Install.ps1
& ./FixReport/2026-12-15_SiegeFortress_Test.ps1
```

Kurulum betiğinin -Install seçeneği korumayı uygular. -Restore yalnız üç eski dosyayı geri koyar ve yıkıcı davranışları tekrar açar. Ayrı klasörde kurulum, tekrar kurulum ve geri dönüşte üç özgün SHA-256 doğrulandı. SQL geçici tablolarında ilk kurulum 3/93/6, ikinci çalıştırmada sahiplik, vergi, açıklama, zindan sayısı, HP, ödül ve kapalı kale koruması geçti. Eksik sahiplikte 55002, zorlanan CHECK hatasında 547 ve tam geri alma doğrulandı. 3 ve 6 için yalnız koruma başlıkları sınandı. Eksik ve yanlış onay reddedildi, doğru onay tüketildi. Sıfırlama gövdeleri ve canlı oyun testi çalıştırılmadı. Son salt okunur kontrol 483389387 tablo kimliğini ve 3/93/6 sayılarını doğruladı.

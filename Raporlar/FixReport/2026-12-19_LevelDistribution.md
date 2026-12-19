# LevelLimits.dat otomatik istemci dağıtımı

19 Aralık 2026 · [SMC ayar ekranı](../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Config/SR_Config.cpp) · [Dağıtım](../../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Config/LevelDistribution.h) · [Profil yazıcısı](../../SilkroadOnline/Server/ServerCommon/LevelProfileFile.h)

## Neden ve kullanım

ShardManager sürüm 4 beklerken istemci sürüm 3 gönderiyordu. Önceki Publish işlemi yalnızca Server_Bin profilini yazıyordu. ChineseMasteryTotal 180'den 240'a çıkmıştı. İstemci eski değer ve sürümle giriş istediği için sunucu isteği reddetti.

1. SMC'de Level & Mastery Limits ekranını aç. Save all SQL taslağını kaydeder.
2. GameServer ve ShardManager kapalıyken Publish seç. Eklenti yerel Client_Bin ve Server_Bin profillerini yazar ve doğrular.
3. Sunucuları başlat. Açık istemcileri yeniden aç. Başka bilgisayarlardaki istemcilere profil ayrıca dağıtılmalıdır.

Aynı sürümde istemci dosyası eksik, bozuk veya eski ise Query sonrasında Publish yeniden kullanılabilir. Server.cfg metin dosyası doğrudan izlenmez. Seviye profilinin kaynağı SMC'de doğrulanan SQL kaydıdır.

## Hata davranışı

Yayıncı LevelLimits.lock dosyasını özel erişimle açar. Yeni dosyalar geçici konumdan ayrı ayrı taşınır. İstemci önce güncellenir. Sunucu tarafı başarısız olursa istemci dosyası eski haline döndürülür. İki klasördeki işlem tek bir atomik yazma değildir. Beklenmeyen kapanıştan sonra .rollback veya .new kalırsa iki profil ve yedekler karşılaştırılmadan silinmemelidir.

## Derleme ve test

VC8 x86 ile smc_srconfig hedefi derlendi. BinOut/SMC_Bin/SMPlugins/SR_Config.dll ve SR_Config.pdb için SHA-256 değerleri derleme çıktılarıyla eşleşti. Eski sürüm build/revert-level-sync-bb445213-46dc-4126-b614-db2306a22465 altında yedeklendi.

[İzole test](../../tools/tests/LevelDistribution.cpp) geçici klasörlerde eksik dizin, ilk yayın, tekrar, aynı sürüm onarımı, kilitli dosyalar, geri alma, yeniden deneme ve giriş profili denetimlerini geçti. Mevcut iki profil aynı SHA-256 değerini korudu. Canlı SMC üzerinden SQL yayını ve karakter girişi denenmedi.

```bat
call toolchain\env.cmd
toolchain\ninja\ninja.exe -j 6 -f build/build.ninja smc_srconfig
cl /nologo /MT /EHsc /D_WIN32_WINNT=0x0501 /Fobuild\LevelDistribution.obj /Febuild\LevelDistribution.exe tools\tests\LevelDistribution.cpp && build\LevelDistribution.exe
```

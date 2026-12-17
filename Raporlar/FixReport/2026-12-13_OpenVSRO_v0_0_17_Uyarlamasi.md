# OpenVSRO v0.0.17 uyarlaması

13 Aralık 2026. OpenVSRO `v0.0.13..v0.0.17` arasındaki 23 commit, OldSro karşılıklarıyla incelendi. WAV, kamera, dünya haritası etiketleri, görüntü seçenekleri, Arena, Siege, compound, çıraklık, karakter sıralaması, PML ve iki Certification SQL şeması için yerel uygulamalar kaynakta mevcut. [Karşılaştırma raporu](../BugReport/2026-12-13_OpenVSRO_v0_0_17_Karsilastirma.md).

| Düzeltme | OldSro uygulaması |
| --- | --- |
| GS-514 hareket senkronizasyonu | `CGObjChar::OnMoveRequest`, `0xB021` yanıtına hareketin başladığı sunucu konumunu `GetPlace()` üzerinden ekliyor. `CNetProcessIn::OnObjectMove` X/Z alanlarının genişliğini paketteki kaynak bölgesinden seçiyor. Alan X/Z değerleri 16 bit, zindan değerleri işaretli 32 bit. [GameServer](../SilkroadOnline/Server/SR_GameServer/GObjChar_2.cpp) · [Client](../SilkroadOnline/Client/client/Network/NetProcessInNavAndSkill.cpp) · [Upstream](https://github.com/OpenVSRO/OpenVSRO/commit/2ed28e3a). |
| Giriş rehberi ve F1 durumu | `CGObjPC::OnCmd`, veritabanı işi sırasında `m_pLifeState[4] == 1` ise `0x70EA` isteğini mevcut `OnEventGuideReq` işleyicisine veriyor. İşleyici 8 baytlık maskeyi okumadan uzunluğu denetliyor. Geçerli maskeler mevcut `QEVENT_GUIDE` kayıt yolunu kullanıyor. [Bekleme yolu](../SilkroadOnline/Server/SR_GameServer/GObjPC.cpp) · [Paket işleyicisi](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp) · [Upstream](https://github.com/OpenVSRO/OpenVSRO/commit/a0847171). |
| Binek görüntü nesnesi | `CICharactor::GetDisplayCharacter`, `pRideModelFile` alanını sürücünün `m_pLodData` kaydında arıyor. Binek, LOD verisi veya model alanı yoksa sürücüyü döndürüyor. [Client](../SilkroadOnline/Client/client/Entity/CICharactor.cpp) · [Upstream](https://github.com/OpenVSRO/OpenVSRO/commit/169d3fd0). |
| Certification dağıtımı | GitHub Actions, C++ `CertificationServer.exe` ve `ServerFrameworkRes.dll` dosyalarını `Servers` arşivine koyuyor. Dağıtımın ayrı Rust derleme bağımlılığı kaldırıldı. Rust kaynakları yerelde tutuldu. [İş akışı](../.github/workflows/build.yml) · [Upstream](https://github.com/OpenVSRO/OpenVSRO/commit/5ea90ebf). |

## Doğrulama

- VC++ 2005 SP1 x86 ile `toolchain\ninja\ninja.exe -f build\fast\build.ninja -j 12 client gameserver cert` tamamlandı. Beş C++ dosyası derlendi, `sro_client.exe` ve `SR_GameServer.exe` yeniden linklendi. Certification hedefi günceldi. `client gameserver servers` tekrar çalıştırıldığında Ninja tüm hedeflerin güncel olduğunu bildirdi.
- Değişen kaynak bölümlerinden oluşturulan C++03 çevrimdışı testte `0xB021` kaynak alanı iki bölge türünde de uçtan uca yazılıp okundu. Beklenen 11 ve 15 baytlık boyutlar ile negatif zindan koordinatı doğrulandı.
- Çevrimdışı rehber testinde bekleme koşulu, geçerli 8 baytlık maske, 0/7/9 baytlık hatalı paketler ve aynı maskenin tekrarı sınandı. Test yerel maske davranışını kapsadı.
- Çevrimdışı binek testinde sürücü modelinin bulunduğu, bulunmadığı ve binek nesnesinin olmadığı yollar geçti. CI dosyasında Certification EXE ve DLL’nin `Servers` grubunda olduğu ve yayın işinin ana derleme sonucunu beklediği kontrol edildi.
- GitHub Actions üzerinde yayın çalıştırılmadı. Derleme çıktıları `build/fast/bin` altında.

## BinOut aktarımı ve canlı test

`4a87695` derleme çıktıları 13 Aralık 2026 saat 18:05'te BinOut'a aktarıldı. Önceki iki EXE, `build/upstream/BinOut-backup-v17-20261213-180537` klasörüne yedeklendi. Kaynak ve hedef SHA-256 değerleri eşleşti.

| Hedef | SHA-256 |
| --- | --- |
| `BinOut/Client_Bin/sro_client.exe` | `FE2E2C83421466FA4AA01B89230878559616DE593FC82F1A73B6F67F773866DD` |
| `BinOut/Server_Bin/SR_GameServer.exe` | `B34D111A5B021B9A22060C506C83EC1E9BBDFBDC6AC1F3C6AEB2270C339C942B` |

Yerel GatewayServer ve AgentServer dinlemeye başladı. Yeni GameServer `InitializeLocalData() Succeeded` sonucunu 18:07:22'de `BinOut/Server_Bin/GameLog/SR_GameServer_20261213_180640.log` dosyasına yazdı.

- **Karakter girişi doğrulandı.** `1TurkVar`, güncel BinOut istemcisiyle Jangan'a girdi. `_LogEventChar` tablosunda olay `4`, 18:09:33.890'da kaydedildi.
- **Yaya hareket, tek hedef denemesi geçti.** Meydanda yere tıklayınca minimap konumu `(6443, 1027)` → `(6443, 1040)` → `(6441, 1060)` ilerledi ve karakter durdu. Yakalanan görüntülerde başlangıç konumuna sıçrama görülmedi. Yön tuşu, zindan ve bölge sınırı geçişleri canlıda sınanmadı.
- **Binekli hareket geçti.** 1TurkVar, Jangan kapısında at üzerindeydi. Hedef tıklamasından sonra minimap konumu `(6417, 941)` → `(6428, 868)` ilerledi. At göstergesi açık kaldı. Sonraki görüntüde konum `(6433, 851)` idi. SQL'de konum kaydı bölge `25000`'den `24744`'e geçti. Kullanıcı binek hareketinin düzgün olduğunu doğruladı.
- **Mevcut rehber ayarı normal çıkış ve tekrar girişte korundu.** `SRO_VT_LOG.dbo._LogEventChar`, 1TurkVar için 18:13:37.810'da çıkış (`6`) ve 18:13:47.520'de yeniden giriş (`4`) kaydetti. `SRO_VT_SHARD.dbo._CharQuest` tablosunda `QEVENT_GUIDE` (`QuestID=1`) için `QuestData1`, 18:13:01'deki çıkış öncesi ölçümde ve 18:14:29'daki yeniden giriş sonrası ölçümde `0x0000000001C10357` idi. İki ölçümde de `Status=5` görüldü. SQL'de yeni bir rehber bitinin yazıldığı gözlenmedi.

`H` rehber penceresini açar. `F1`–`F4`, hızlı çubuk sayfalarını seçer. Rehberde okunan konular `QEVENT_GUIDE.QuestData1` maskesinde saklanır. [Tuş işleyicisi](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L8257) · [Rehber kaydı](../SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp#L5714).

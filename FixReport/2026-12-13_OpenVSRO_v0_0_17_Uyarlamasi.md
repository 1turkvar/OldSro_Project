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
- Canlı hareket, yeniden girişte rehber kaydı ve binek görünümü doğrulanmayı bekliyor. GitHub Actions üzerinde yayın çalıştırılmadı. Derleme çıktıları `build/fast/bin` altında.

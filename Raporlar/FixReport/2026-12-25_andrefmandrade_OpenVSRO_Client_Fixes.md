# `andrefmandrade/OpenVSRO` İstemci Düzeltmeleri Raporu

- **Tarih:** 2026-12-25
- **Kaynak:** `https://github.com/andrefmandrade/OpenVSRO.git` (`master` = `3fd41c71` ve `client-*` dalları)
- **Hedef Proje:** `OldSro_Project` (`2f58c6d` tabanı)
- **Derleme Durumu:** `build.cmd FAST=1 client` (`9/9` adım, `LINK build\fast\bin\sro_client.exe`) — **çıkış kodu `0`** (canlı oyunda test edilmedi)

---

## 1. Karşılaştırma Özeti (`client-*` Dalları)

| Dal | Commit | `OldSro_Project` Durumu | Yapılan İşlem |
|---|---|---|---|
| `client-effect-turn` | `03e5072e` | Eksik | Uygulandı (`CIDecoMoveObj.cpp`, `CIDecoStopObj.cpp`) |
| `client-skin-preview` | `3d92742c` | Eksik | Uygulandı + `m_pPreview` null/boyut koruması eklendi (`CIFChangePlayerModel.cpp`) |
| `client-music-thread-exit` | `2ef19fcb` | Kısmen mevcut (`1500 ms`) | `STOP_TIMEOUT_MS = 5000` ve sadeleştirme uygulandı (`CStreamingMusicPlayer.h/.cpp`) |
| `client-pet-refused` | `c4f7edf3` | Kısmen mevcut | `switch (wResult)` + `0x18B4`/`0x18B5` + `0x189C`/`0x4414` + `default:` güvenlik dalı (`CDropItemManager.cpp`) |
| `client-exit-crash` | `fae03030` | Zaten mevcut | Değişiklik yapılmadı (`targets.py`) |
| `client-footprint-phbot` | `69e5aa6d` | Zaten mevcut | Değişiklik yapılmadı (`CICharactorStates.cpp`, `2567fe8`) |
| `client-guild-grant-name` | `a535c41c` | Zaten mevcut | Değişiklik yapılmadı (`CICUser.h`, `2567fe8`) |
| `client-pet-pickup` | `88d34047` | Zaten mevcut | Değişiklik yapılmadı (`CDropItemManager.cpp` / `NetProcessInInterface.cpp`) |
| `client-text-table-comment` | `2d7ddbb0` | Zaten mevcut | Değişiklik yapılmadı (`CTextStringManager.cpp`, `a5de175`) |

---

## 2. Düzeltilen Alanlar ve Kod Değişiklikleri

### 2.1. Uçan Efekt ve Dash İzi Yönü (`client-effect-turn`)
- **Dosyalar:**
  - `SilkroadOnline/Client/client/Core/CIDecoMoveObj.cpp` (`0xA4D1A0`)
  - `SilkroadOnline/Client/client/Entity/CIDecoStopObj.cpp` (`0xA55500`)
- **Kök Neden:** Orijinal istemci `0x43CDA0` (`Matrix44_RotationY`) ile `D3DXMatrixRotationY` matrisinin transpozunu üretiyor. `D3DXMatrixRotationY` doğrudan çağrıldığında uçan efektler ve dash izleri ters yöne dönüyordu.
- **Düzeltme:** Her iki çağrı da zaten projede dahil edilmiş olan `EngineCommon/EngineMath.h` içindeki `Matrix44_RotationY` fonksiyonuna yönlendirildi.

```diff
--- a/SilkroadOnline/Client/client/Core/CIDecoMoveObj.cpp
+++ b/SilkroadOnline/Client/client/Core/CIDecoMoveObj.cpp
@@ -576,7 +576,7 @@ void CIDecoMoveObj::Update()
         {
             trail.pEffect->SetLoop(1);
             D3DXMATRIX matTransform;
-            D3DXMatrixRotationY(&matTransform, m_fYaw);   // 0x43CDA0
+            Matrix44_RotationY(reinterpret_cast<Matrix44*>(&matTransform), m_fYaw);   // 0x43CDA0, the transpose of D3DXMatrixRotationY
             matTransform._41 = m_vWorldPos.x;
             matTransform._42 = m_vWorldPos.y;
             matTransform._43 = m_vWorldPos.z;
```

```diff
--- a/SilkroadOnline/Client/client/Entity/CIDecoStopObj.cpp
+++ b/SilkroadOnline/Client/client/Entity/CIDecoStopObj.cpp
@@ -179,7 +179,7 @@ void CIDecoStopObj::OnTransformChanged(int nKind, int /*nParam*/)
             switch (m_byRotationAxis)
             {
             case ROTATION_AXIS_X: D3DXMatrixRotationX(&matTransform, m_fYaw); break;
-            case ROTATION_AXIS_Y: D3DXMatrixRotationY(&matTransform, m_fYaw); break;
+            case ROTATION_AXIS_Y: Matrix44_RotationY(reinterpret_cast<Matrix44*>(&matTransform), m_fYaw); break;   // 0x43CDA0, the transpose of D3DXMatrixRotationY
             case ROTATION_AXIS_Z: D3DXMatrixRotationZ(&matTransform, m_fYaw); break;
             default:              D3DXMatrixIdentity(&matTransform);          break;
             }
```

---

### 2.2. Karakter Görünüm Değiştirme Penceresi Önizleme Kırpması (`client-skin-preview`)
- **Dosya:** `SilkroadOnline/Client/client/Windows/CIFChangePlayerModel.cpp` (`OnPhaseLast`, `0x7EE800`)
- **Kök Neden:** Viewport kırpma alanı önizleme kutusu (`m_pPreview`) yerine tüm pencere (`GetRect(&rcWindow)`) olarak verildiği için karakter modeli tüm pencerenin üzerine çiziliyordu.
- **Düzeltme ve Ek İyileştirme:**
  - `m_pPreview->GetRect(&rcPreview)` ve `SetClippedViewport(&rcPreview)` kullanıldı.
  - Orijinal PR'dan farklı olarak `if ( !m_pPreview ) return 0;` null kontrolü ile `rcPreview.right <= 0 || rcPreview.bottom <= 0` geçersiz boyut koruması eklendi.

```diff
--- a/SilkroadOnline/Client/client/Windows/CIFChangePlayerModel.cpp
+++ b/SilkroadOnline/Client/client/Windows/CIFChangePlayerModel.cpp
@@ -238,13 +238,16 @@ void CIFChangePlayerModel::UpdateChildrenAndOrder()
 // slot 15 (0x7EE800)
 int CIFChangePlayerModel::OnPhaseLast()
 {
-    RECT rcWindow;   // {x, y, cx, cy}
-    GetRect(&rcWindow);
-    if ( rcWindow.left <= 0 || rcWindow.top <= 0 || g_fBackBufferWidth <= (float)(rcWindow.left + rcWindow.right)
-         || g_fBackBufferHeight <= (float)(rcWindow.top + rcWindow.bottom) )
+    if ( !m_pPreview )
+        return 0;
+    RECT rcPreview;   // {x, y, cx, cy}
+    m_pPreview->GetRect(&rcPreview);
+    if ( rcPreview.left <= 0 || rcPreview.top <= 0 || rcPreview.right <= 0 || rcPreview.bottom <= 0
+         || g_fBackBufferWidth <= (float)(rcPreview.left + rcPreview.right)
+         || g_fBackBufferHeight <= (float)(rcPreview.top + rcPreview.bottom) )
         return 0;
 
-    SetClippedViewport(&rcWindow);
+    SetClippedViewport(&rcPreview);
     g_RStateMgr.m_pDevice->Clear(0, NULL, D3DCLEAR_ZBUFFER, 0, 1.0f, 0);
```

---

### 2.3. Müzik İşçi Thread'inin Çıkış Bekleme Süresi (`client-music-thread-exit`)
- **Dosyalar:**
  - `SilkroadOnline/Client/client/Audio/CStreamingMusicPlayer.h`
  - `SilkroadOnline/Client/client/Audio/CStreamingMusicPlayer.cpp` (`StopWorker`, `0xBB68D0`)
- **Kök Neden:** Çıkışta müzik işçi thread'i DirectSound / WASAPI veya `msvcrt.dll` kilidini tutarken erken `TerminateThread` çağrılması beyaz ekranda donmaya yol açabiliyor.
- **Düzeltme:** `STOP_TIMEOUT_MS = 5000` (`5 sn`) sabiti eklendi, mevcut `1500 ms` bekleme süresi `5000 ms`'ye çıkarıldı ve gereksiz iç `if ( GetState() != STATE_EXITED )` sarmalayıcısı sadeleştirildi.

```diff
--- a/SilkroadOnline/Client/client/Audio/CStreamingMusicPlayer.h
+++ b/SilkroadOnline/Client/client/Audio/CStreamingMusicPlayer.h
@@ -55,8 +55,9 @@ public:
     // 0xBB7040: (re)start the worker thread (time-critical priority) and its notification event. TRUE
     // when the thread was created.
     BOOL StartWorker();
-    // 0xBB68D0: ask the thread to quit (state 5), spin until it reports 6 (500 polls, then
-    // TerminateThread), close the thread and the event.
+    // 0xBB68D0: ask the thread to quit (state 5), wait up to STOP_TIMEOUT_MS before falling back to
+    // TerminateThread, close the thread and the event.
+    enum { STOP_TIMEOUT_MS = 5000 };
     void StopWorker();
```

```diff
--- a/SilkroadOnline/Client/client/Audio/CStreamingMusicPlayer.cpp
+++ b/SilkroadOnline/Client/client/Audio/CStreamingMusicPlayer.cpp
@@ -98,14 +98,11 @@ void CStreamingMusicPlayer::StopWorker()
     if ( m_hThread )
     {
         SetState(STATE_QUIT);
-        if ( GetState() != STATE_EXITED )
+        if ( WaitForSingleObject(m_hThread, STOP_TIMEOUT_MS) == WAIT_TIMEOUT && GetState() != STATE_EXITED )
         {
-            if ( WaitForSingleObject(m_hThread, 1500) == WAIT_TIMEOUT && GetState() != STATE_EXITED )
-            {
-                DWORD dwExitCode = 0;
-                GetExitCodeThread(m_hThread, &dwExitCode);
-                TerminateThread(m_hThread, dwExitCode);
-            }
+            DWORD dwExitCode = 0;
+            GetExitCodeThread(m_hThread, &dwExitCode);
+            TerminateThread(m_hThread, dwExitCode);
         }
         CloseHandle(m_hThread);
         m_hThread = NULL;
```

---

### 2.4. Grab Pet Eşya Toplama Ret İşlemleri (`client-pet-refused`)
- **Dosya:** `SilkroadOnline/Client/client/Objects/CDropItemManager.cpp` (`HandlePickupResult`, `0x8AF960`)
- **Kök Neden:** `OldSro_Project`'te `WORD wResult` ve `0x18B1` / `3000` / `5000 ms` kilit mekanizması zaten vardı ancak envanter dolu (`0x18B4` / `0x18B5`) durumunda pet oto-toplama düğmesinin kapatılması (`SetPickupEnabled(1)`) ve pet bekleme sayacı (`pCos->dwField163B4 |= 0x2`, `pCos->dwField163C8`) güncellenmiyordu.
- **Düzeltme ve Ek İyileştirme:**
  - `CGInterface.h`, `CIFCOSManager.h`, `CIFCOSCommand.h` eklendi.
  - `switch (wResult)` ile `1/2/3/0x18B1`, `0x1812/0x1813/0x1839/0x1899`, `0x18B4/0x18B5` ve `0x189C/0x4414` dalları ayrıldı.
  - Orijinal PR'dan farklı olarak `g_pCGInterface` null kontrolü eklendi; ayrıca `0x189C`/`0x4414` ve `default:` dallarında eşyanın `0x2` bayrağı temizlenip `0x4` ve gecikme (`3000`/`5000 ms`) atanarak bilinmeyen retlerde eşyanın kalıcı olarak kilitlenmesi önlendi.

```diff
--- a/SilkroadOnline/Client/client/Objects/CDropItemManager.cpp
+++ b/SilkroadOnline/Client/client/Objects/CDropItemManager.cpp
@@ -2,6 +2,9 @@
 #include "PetFilter.h"
 #include "CICCos.h"
 #include "CCOSDataMgr.h"        // CCOSDataMgr, SCOSInfo (real COS record and its named fields)
+#include "CGInterface.h"        // g_pCGInterface
+#include "CIFCOSManager.h"      // CIFCOSManager
+#include "CIFCOSCommand.h"      // CIFCOSCommand
 #include "CICPlayer.h"          // g_pLocalPlayer (the local character)
@@ -215,17 +218,55 @@ void CDropItemManager::HandlePickupResult(DWORD dwCosId, WORD wResult, DWORD dwG
     if (it == m_mapDropItems.end())
         return;
 
-    if (wResult == 1 || wResult == 2 || wResult == 3 || wResult == 0x18B1)
+    stDropItemData* pItem = it->second;
+
+    switch (wResult)
     {
-        g_poolDropItemData.FreeRaw(it->second);
+    case 1:         // taken or gone
+    case 2:
+    case 3:
+    case 0x18B1:    // speciality goods are not for pets
+        g_poolDropItemData.FreeRaw(pItem);
         m_mapDropItems.erase(it);
-        return;
+        break;
+
+    case 0x1812:    // not this item for now
+    case 0x1813:
+    case 0x1839:
+    case 0x1899:
+        pItem->dwFlags = (pItem->dwFlags & ~0x2) | 0x4;
+        pItem->dwPickupLockMs = 5000;
+        break;
+
+    case 0x18B4:    // no room; turn pet auto-pickup off and pause briefly
+    case 0x18B5:
+    {
+        pItem->dwFlags &= ~0x2;
+        if (g_pCGInterface)
+        {
+            CIFCOSManager* pManager = static_cast<CIFCOSManager*>(g_pCGInterface->GetCosManagerWnd());
+            CIFCOSCommand* pCommand = pManager ? pManager->FindCOSControlWindow(dwCosId) : NULL;
+            if (pCommand)
+                pCommand->SetPickupEnabled(1);
+        }
+        pCos->dwField163B4 |= 0x2;
+        pCos->dwField163C8 = 1000;
+        break;
     }
 
-    // Retry rejected drops after a delay so the nearest one does not block the next candidate.
-    stDropItemData* pItem = it->second;
-    pItem->dwFlags = (pItem->dwFlags & ~0x2) | 0x4;
-    pItem->dwPickupLockMs = (wResult == 0x189C || wResult == 0x4414) ? 3000 : 5000;
+    case 0x189C:    // pet gave up on this drop
+    case 0x4414:
+        pItem->dwFlags = (pItem->dwFlags & ~0x2) | 0x4;
+        pItem->dwPickupLockMs = 3000;
+        pCos->dwField163B4 |= 0x2;
+        pCos->dwField163C8 = 3000;
+        break;
+
+    default:        // keep unknown refusals from stranding the drop with flag 0x2
+        pItem->dwFlags = (pItem->dwFlags & ~0x2) | 0x4;
+        pItem->dwPickupLockMs = 5000;
+        break;
+    }
 }
```

---

## 3. Doğrulama ve Canlı Test Kontrol Listesi
- **Derleme:** `build.cmd FAST=1 client` → `9/9` adım ve `LINK build\fast\bin\sro_client.exe` **çıkış kodu `0`**.
- **Canlı oyunda kontrol edilecekler:**
  1. Uçan yetenek efektleri ve dash izlerinin atanın yönüne doğru hizalanması.
  2. Karakter görünüm değiştirme penceresinde (`CIFChangePlayerModel`) karakterin yalnızca önizleme alanı içinde çizilmesi.
  3. Arka plan müziği açıkken istemciden çıkışta donma/beyaz ekran olmadan kapanma.
  4. Grab Pet çantası doluyken (`0x18B4`/`0x18B5`) oto-toplamanın kapanması ve diğer retlerden sonra tekrar deneme yapılması.

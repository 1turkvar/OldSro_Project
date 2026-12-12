# İstemci kapanışında `0xC0000005` düzeltmesi

- Commit `ee44b5f9bc2026e6b68fde612b6a9d3708bfdc8f` (`Fix region texture lifetime during client shutdown`)
- Kaynak [SWorld.cpp](../SilkroadOnline/Client/Landscape/MapEngine/SWorld.cpp#L5850)

Önceki istemci giriş ekranından **Exit** ile kapatıldığında işlem `0xC0000005` ile sonlanıyordu. Windows olay günlüğü hatayı `ntdll.dll` altında kaydetti. Sembollü hata ayıklayıcı yığınında `SWorld::~SWorld` → `CInstPool::DestroyFreeInstances` → `SRegionCache::~SRegionCache` → `CTextureRuntime::~CTextureRuntime` → `CTextureLoadingManager::UnregisterRuntimeTexture` çağrıları görüldü.

Bölge nesnesini havuza iade etmek doku üyesini yok etmiyordu. Havuzun global yıkıcısı çalıştığında `CGame` içindeki doku yöneticisinin ömrü sona ermişti. `CPSQuit` tarafından çağrılan `SWorld::ResetWorldCaches()` boş havuz nesnelerini şimdi doku yöneticisi geçerliyken yok ediyor. Committeki kod değişikliği aşağıdadır.

```diff
@@ -5892,6 +5892,10 @@ void SWorld::ResetWorldCaches()
         m_decalObjectPool.Delete(pDecal);
     }
     m_listDecals.clear();
+
+    // Returning a region to its pool does not destroy its runtime texture. Drain
+    // unused region objects while CGame's texture loading manager still owns them.
+    m_regionCachePool.DestroyFreeInstances();
 }
```

`build.cmd FAST=1 client` başarılı oldu. `BinOut/Client_Bin/sro_client.exe` ile derleme çıktısının SHA-256 değerleri eşleşti. Aynı giriş ekranı testinde `CPSQuit::OnCreate` ve `ClientLog shutdown` kaydedildi, süreç `0x0` ile kapandı ve yeni Windows uygulama hatası oluşmadı. Oyun dünyasından çıkış bu testin kapsamı dışındaydı.

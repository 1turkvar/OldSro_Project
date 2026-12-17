# SR_Config ve CUIWindowSwitch · Canlı arayüz ayarları

16 Aralık 2026 · Kaynak değerlendirmesi

[Arayüz anahtarları](../SilkroadOnline/Client/client/Windows/CUIWindowSwitch.h) · [Başlangıç değerleri](../SilkroadOnline/Client/client/Windows/CUIWindowSwitch.cpp)

22 bool ve bir derleme sabiti var. Aşağıdaki sınıflandırma teknik öneridir. İlk iki kaynak örneği verilmiştir. Giriş satırları için nesnelerin yeniden kurulması gerekir. Bazı pencereler için istemci yeniden başlatma gerekebilir.

| Anahtar | Geçiş | Gerekçe | Kaynak örnekleri |
|---|---|---|---|
| bOldMainPopupTabs | Pencere | Ana pencere ve sekmeler birlikte yenilenmeli. | [CIFMainPopup:161](../SilkroadOnline/Client/client/Windows/CIFMainPopup.cpp#L161) · [CIFMainPopup:287](../SilkroadOnline/Client/client/Windows/CIFMainPopup.cpp#L287) |
| bOldUnderBar | Giriş | Alt çubuk ile bağlı düğmeler ve yerleşim birlikte oluşturuluyor. | [CIFSlotWithHelp:2719](../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp#L2719) · [AutoPotion:188](../SilkroadOnline/Client/client/Gameplay/AutoPotion.cpp#L188) |
| bOldQuest | Giriş | Görev paneli ana pencereyle eşleşmeli. | [CGInterface:1461](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L1461) · [CGInterface:1470](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L1470) |
| bOldWorldMap | Giriş | Harita nesneleri ve işaretçiler birlikte kurulmalı. | [CIFSlotWithHelp:2992](../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp#L2992) · [CIFSlotWithHelp:3027](../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp#L3027) |
| bOldItemMall | Giriş | Mağaza sorgusu ve yanıtı aynı pencereyi kullanmalı. | [NetProcessInInner:2448](../SilkroadOnline/Client/client/Network/NetProcessInInner.cpp#L2448) · [NetProcessInInner:2654](../SilkroadOnline/Client/client/Network/NetProcessInInner.cpp#L2654) |
| bOldGuild | Pasif | Etkin tüketici bulunamadı. Önce eski lonca görünümü gerekir. | — |
| bOldStallNetwork | Pencere | Açık pazar ve devam eden sorgular kapanmadan geçiş yapılmamalı. | [CGInterface:3464](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L3464) · [CGInterface:6788](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L6788) |
| bOldEnchant | Giriş | Simya arayüzü ve bekleyen işlem yanıtları birlikte korunmalı. | [NetProcessInInterface:4589](../SilkroadOnline/Client/client/Network/NetProcessInInterface.cpp#L4589) · [CGInterface:3745](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L3745) |
| bOldCos | Yenileme | COS düğmeleri, çerçeve ve konum yeniden hesaplanmalı. | [CIFCOSCommand:526](../SilkroadOnline/Client/client/Windows/CIFCOSCommand.cpp#L526) · [CIFCOSCommand:527](../SilkroadOnline/Client/client/Windows/CIFCOSCommand.cpp#L527) |
| bDisableTargetMenu | Canlı aday | Sonraki sağ tıkta okunuyor. Açık menü ayrıca kapatılmalı. | [CGInterface:6881](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L6881) |
| bOldCombatLog | Canlı aday | Yeni hasar olaylarının mesajlarını etkiler. | [CIDecoDamageEffect:87](../SilkroadOnline/Client/client/Effects/CIDecoDamageEffect.cpp#L87) |
| bOldExchange | Giriş | Aktif takas ve onay ekranı boyunca aynı görünüm korunmalı. | [CIFSlotWithHelp:5733](../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp#L5733) · [CIFSlotWithHelp:5751](../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp#L5751) |
| bOldTooltip | Canlı aday | Eşya açıklaması oluşturulurken okunuyor. İki balon birlikte yenilenebilir. | [CIFSlotWithHelp:1083](../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp#L1083) · [CIFSlotWithHelp:1106](../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp#L1106) |
| bOldSkillName | Yenileme | Ustalık başlığı, etiketler ve eski koordinatlar birlikte geri yüklenmeli. | [CIFSkillBoard:255](../SilkroadOnline/Client/client/Windows/CIFSkillBoard.cpp#L255) |
| bOldTarget | Giriş | Hedef sayfaları oluşturulurken ve hedef değişiminde okunuyor. | [CIFTargetWindow:181](../SilkroadOnline/Client/client/Windows/CIFTargetWindow.cpp#L181) · [CIFTargetWindow:344](../SilkroadOnline/Client/client/Windows/CIFTargetWindow.cpp#L344) |
| bOldCape | Ortak kural | Pelerin ve PvP kuralları sunucuyla eşleşmeli. | [CIFSlotWithHelp:3125](../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp#L3125) · [InterfaceNetSender:1409](../SilkroadOnline/Client/client/Core/InterfaceNetSender.cpp#L1409) |
| oldBuffWnd | Yenileme | Buff simgelerinin konumlarını tekrar hesaplamak gerekir. | [CIFMagicStateBoard:861](../SilkroadOnline/Client/client/Windows/CIFMagicStateBoard.cpp#L861) |
| bOldLogin | Sahne | Karakter seçim sahnesi oluşturulmadan önce alınmalı. | [CPSCharacterSelect:1493](../SilkroadOnline/Client/client/Scenes/CPSCharacterSelect.cpp#L1493) · [CPSCharacterSelect:1494](../SilkroadOnline/Client/client/Scenes/CPSCharacterSelect.cpp#L1494) |
| bNewExtQuickSlot | Giriş | Kısayol sayfaları, tuşlar ve kayıt yapısı korunmalı. | [CGInterface:3295](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L3295) · [CGInterface:3316](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L3316) |
| bSroMacroBot | Giriş | Makro ve otomatik iksir akışı birlikte yönetilmeli. | [AutoPotion:165](../SilkroadOnline/Client/client/Gameplay/AutoPotion.cpp#L165) · [CAlramGuideMgrWnd:192](../SilkroadOnline/Client/client/Windows/CAlramGuideMgrWnd.cpp#L192) |
| bItemLinking | Ortak kural | Sohbet bağlantı paketleri ve sunucu desteği gerekir. | [CIFSlotWithHelp:5868](../SilkroadOnline/Client/client/Controls/CIFSlotWithHelp.cpp#L5868) · [CIFChatViewer:1018](../SilkroadOnline/Client/client/Windows/CIFChatViewer.cpp#L1018) |
| bAchievementTitleSystem | Ortak kural | Başarım ve unvan verisinin paket düzeni istemci ve sunucuda eşleşmeli. | [CGInterface:6786](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L6786) · [CGInterface:733](../SilkroadOnline/Client/client/Windows/CGInterface.cpp#L733) |
| OldAlchemyTabCount | Derleme | Sabit sekme sayısı. Dinamik geçiş için önce yapı değişikliği gerekir. | [CIFAlchemyBox:159](../SilkroadOnline/Client/client/Windows/CIFAlchemyBox.cpp#L159) · [CIFAlchemyBox:160](../SilkroadOnline/Client/client/Windows/CIFAlchemyBox.cpp#L160) |

## Uygulanan OldTooltip geçişi

İlk aşamada yalnız bOldTooltip bağlandı. [Kurulum, testler ve sınırlar](../FixReport/2026-12-16_LiveTooltip.md) ile [kaynak yaması](../FixReport/LiveTooltip.patch) ayrı kaydedildi. Diğer satırlar sonraki aşamalar için öneridir.

CIFSlotWithHelp::ShowTooltip iki balonu sıfırlar, eşya özelliklerini tekrar oluşturur ve boş kalan ikinci balonu gizler. bOldTooltip=false olduğunda yeni düzen ve uygun eşyalarda set veya soket satırları devreye girer. Her eşyada ikinci balon çıkması beklenmez.

SMC ile istemci farklı makinelerde çalışabilir. Yerel dosya güncellemesi yalnız sunucuda izlenmeli. Önerilen akış Grup 1 yetkisiyle SR_Config → sürümlü ayar → GameServer → bağlı oyuncular ve yeni girişler → CUIWindowSwitch. LevelLimits.dat ve 0x34A6 bağımsız kalmalı. Eski istemci desteği için yetenek bildirimi veya eşleşen sürüm dağıtımı gerekir.

Açık balon güncellenirken CGWnd::GetHoverWindow() ile güncel hedef alınmalı. Sınıf, görünürlük, balon sahibi ve ilişkili yardım penceresi doğrulanmalı. Önceki hedefin adresi saklanmamalı. İlişkili pencere açıksa değişiklik bir sonraki normal gösterimde uygulanmalı.

Kabul senaryoları arasında eski → yeni → eski görünüm, aynı değerin tekrarı, boş slot, açık yan bilgi, set ve soketli eşya, iki oyuncu, yeni giriş, bozuk ayar, yetkisiz oturum, eksik paket ve tekrar bağlanma yer alır.

# SR_Config · 60 seviye profili kayıt incelemesi

16 Aralık 2026 · Sürüm 0 · [Kurulum raporu](../FixReport/2026-12-16_LevelLimits.md)

**Sonuç** — Dört tavanı 60 olan taslak geçerli. Tek bir silinmemiş karakterin mevcut seviyesi 100. SQL prosedürü bu durumda kayıt ve yayınlamayı engelliyor. Üretimde işlem geçmişi hâlâ sürüm 0. Varsayılan 110 korundu.

## İşlem sırası

1. Stage yalnız bellekteki taslağı değiştiriyor. Dört alanın da 60 olması Skill ≤ Mastery ≤ Player ve Pet ≤ Player koşullarını sağlıyor.
2. Save all önce [CommitLevels](../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Config/SR_Config.cpp) üzerinden mod 1 önizlemesini çağırıyor. Üretimde yalnız okuma ve önizlemeyle aynı sonuç alındı. Karakter 1, ustalık 0, COS 0, beceri referansı 3220, meslek 0, lonca 0. Referans özeti 633148457. Beceri referans sayısı oyuncuların öğrendiği beceri sayısı veya ret koşulu değildir.
3. Evet sonrası mod 2 çalışır. [_LevelLimits](../FixReport/LevelLimits.sql#L139) mevcut veya tarihsel seviye tavanı aşarsa karakteri sayar. 147–148. satırlar mod 2 ve 3 için 51005 üretir. Geçmişe ekleme 152. satırda, kontrolden sonra gelir. Mod 2 dosya yazmaz. Sunucuları kapatmak bu kontrolü değiştirmez.
4. [ODBC katmanı](../JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Config/ConfigStore.h) SQL hatasını false olarak döndürüyor. Ekranda farklı hatalar aynı Not confirmed metninde birleşiyor. Özgün oturumun SQL hata numarası loglanmamış. Kurulu prosedürün koşulu ve aynı verilerle çevrimdışı tekrar doğrulandı.

## Doğrulama

Üretimde CurLevel=100, MaxLevel=10, Deleted=0 olan bir satır bulundu. MaxLevel değerinin düşük olması ayrıca tutarsızlık. LocalDB geçici veritabanında aynı kurulum betiğiyle 100/10 ve 100/100 reddedildi. İlk durumda 51005 ve değişmeyen sürüm 0 doğrulandı. 60/60 kabul edildi. Üretim verileri değiştirilmedi.

## Öneri

Tavan üstü karakter varsa önizlemede sayıyı ve engeli belirtip kayıt onayını açmadan işlemi durdurun. SQL denetimini koruyun. ODBC dönüşünde yerel hata numarasını ve işlem adımını gösterin. Karakterin geçmişini incelemeden seviye, stat, EXP veya beceri kayıtlarını değiştirmeyin. 60 profilinde varsayılan Association eşiği 105 erişilemez kalır. Bu ayrı bir denge kararıdır.

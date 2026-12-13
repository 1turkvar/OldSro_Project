# Gori • 13 Aralık 2026 canlı test kontrolü

**Sonuç** — 1TurkVar karakterinde 12 kupon tüketildi, 12 ayrı D11 Rare ödül bulundu. Dört kupon için de seçimle eşleşen hedef teslim edildi. Başlangıç ve bitiş Gold değeri 23.387.101. Toplam kesinti 0.

Oyuncu istemci testini gerçekleştirdi. Kontrol SRO_VT_SHARD üzerinde salt okunur sorgularla yapıldı. İncelenen aralık 21.18.41–21.19.15 Türkiye saati, _GoriPayment.PaymentID 16–27. [Doğrulama sorgusu](SQL/Dogrula.sql) bu testin başlangıç kimliklerini ve beklenen bakiyeyi kullanır. Sonraki satış, taşıma veya Gold hareketleri sonucu değiştirebilir.

| Kupon | Kaynak slot / ID64 | Ödeme numaraları | Ödül dağılımı | Kalan |
|---|---|---|---|---:|
| 5889 Blue Dragon | 19 / 15 | 16, 17, 18 | Dagger, Sword, Two-handed Sword | 0 |
| 5890 Phoenix | 20 / 17 | 19, 20, 21 | 1 göğüslük, 2 omuzluk | 0 |
| 5891 White Tiger | 21 / 16 | 22, 25, 26 | 2 kolye, 1 yüzük | 0 |
| 5892 Turtle | 22 / 11 | 23, 24, 27 | 3 kalkan | 0 |

## Kanıt ve sınırlar

- **Doğrulanmış** — Teslimden hemen sonra dört kaynak kayıt da Data=3 idi. Her kaynak kimliğine bağlı üç başarılı ücretsiz ödeme var. Her hedef _GoriChoices içinde etkin. Test sonunda bu dört kupondan hiçbiri envanterde kalmadı.
- **Doğrulanmış** — _Inventory ve _Items üzerinde 12 farklı ID64 ve 12 farklı Serial64 bulundu. Son ödüller dört kaynak kimliğini ve slotunu korudu. Diğer sekiz ödül 23–30 numaralı slotlarda. Aynı hedefi birkaç kez seçmek ayrı eşyalar üretti.
- **Türetilmiş** — Her yığının 3 → 2 → 1 → 0 sırası başlangıç adedi, ödemeler ve çalışan prosedürlerle doğrulandı. _GoriStack yalnız Data=@Expected eşleşirse Data=Data-1 uygular. _GoriExchange son adette Data=1 koşuluyla referansı değiştirir. _GoriPayment önceki ve sonraki adedi saklamadığı için 2 ve 1 değerleri tarihsel anlık görüntü olarak okunamaz.
- **Kapsam** — SQL’deki hedef referansları envanterle karşılaştırıldı. Tıklanan UI satırları ayrıca kaydedilmiyor. Bu oturumda dört gruptan sekiz farklı hedef denenmiş. Tüm 19 seçeneğin canlı testi yapılmadı.

## Ödül bazında eşleşme

| RefItemID | Kayıttaki adet | Envanter | Slotlar |
|---:|---:|---:|---|
| 11251 | 1 | 1 | 23 |
| 11287 | 1 | 1 | 24 |
| 11323 | 1 | 1 | 19 |
| 14041 | 1 | 1 | 25 |
| 14005 | 2 | 2 | 20, 26 |
| 14869 | 2 | 2 | 27, 30 |
| 14797 | 1 | 1 | 21 |
| 11611 | 3 | 3 | 22, 28, 29 |

## Paket doğrulaması

Gori.patch temiz tabanın geçici Git dizinine uygulandı ve 25 dosya satır sonları normalleştirilerek kaynaklarla karşılaştırıldı. Birleşik SQL kurulumu geçici test şemasında tekrar çalıştırıldı. Beş grupta toplam 22 seçim görüldü. Eski ve yığınlı SQL testleri geçti. Bu rapor çalışmasında üretim kodu değiştirilmedi, yeni derleme veya canlı envanter yazımı yapılmadı.

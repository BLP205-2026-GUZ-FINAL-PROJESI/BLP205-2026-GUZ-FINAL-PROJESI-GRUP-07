# Test Senaryoları

**Test ortamı:** Linux, `g++ 13.3` (`-std=c++11 -Wall -Wextra`), ayrıca `-fsanitize=address,undefined` ile derlenip çalıştırıldı (bellek sızıntısı ve tanımsız davranış hatası çıkmadı).
**Önemli:** Aşağıdaki "Gerçekleşen" sütunu bu ortamdaki çalıştırma sonucudur. Grup, teslimden önce testleri kendi bilgisayarında tekrar çalıştırmalı ve farklı bir sonuç çıkarsa tabloyu güncellemelidir.

## Modül 1 – Bağlı Listeler ve Dosya İşlemleri

| No | Test | Girdi / adımlar | Beklenen | Gerçekleşen | Sonuç |
|---|---|---|---|---|---|
| 1.1 | Boş kitap listesi | Tüm kitaplar silindi; sonra seçenek 5, 6, 7, 9 ve 4 | Hata vermeden uygun mesaj | "Katalog bos, listelenecek kitap yok", "analiz yapilamaz", "dosyaya yazilacak kayit yok", "silinecek kitap yok" | Geçti |
| 1.2 | Başa ekleme | ID 10 | Kitap listenin başında | İleri listede ilk sırada göründü | Geçti |
| 1.3 | Sona ekleme | ID 20 | Kitap listenin sonunda | İleri listede son sırada, geri listede ilk sırada göründü | Geçti |
| 1.4 | Araya ekleme (orta) | Hedef ID 105, yeni ID 30 | 30, 105'ten hemen önce | 30 numaralı kitap 105'in hemen önünde | Geçti |
| 1.5 | Araya ekleme (ilk düğüm öncesi) | Hedef ID 10 (ilk düğüm), yeni ID 31 | 31 yeni başlangıç düğümü olur | 31 listenin başında | Geçti |
| 1.6 | Silme – ilk, orta, son | Sırayla ID 31 (ilk), 30 (orta), 20 (son) | Üçü de silinir, liste bozulmaz | Üçü de silindi, liste 9 kitaba düştü, ileri listeleme doğru | Geçti |
| 1.7 | Olmayan ID silme | ID 999 | Anlaşılır hata | "999 numarali kitap bulunamadi." | Geçti |
| 1.8 | Aynı ID ile ekleme | ID 10 (zaten var) | Hata, işlem iptal | "10 numarali kitap zaten kayitli. Islem iptal edildi." | Geçti |
| 1.9 | Olmayan hedef ID | Araya ekle, hedef 777 | Hata | "777 numarali hedef kitap bulunamadi." | Geçti |
| 1.10 | Liste yönleri | Seçenek 5 ve 6 (12 kitap) | Aynı kayıtlar ters sırada | Geri liste, ileri listenin tam tersi | Geçti |
| 1.11 | Katalog analizi | Örnek veri, eşik 400 | Toplam 8, 4810 sayfa, ort. 601.25, min Küçük Prens (96), max Sefiller (1463), eşik üstü 5 kitap | Aynen çıktı | Geçti |
| 1.12 | Dairesel duyuru listesi | Seçenek 8 → 1; sonra bir duyuru ekle, tekrar görüntüle | Bir tam tur, başlangıç düğümüne dönüş, sonsuz döngü yok | 4, sonra 5 duyuru yazdırıldı; "Baslangic dugumune donuldu: Duyuru #1" | Geçti |
| 1.13 | Dosya yazma / okuma | Seçenek 9 | Yazılan kayıtlar okunup gösterilir | 8 satır `kitaplar.txt` dosyasına yazıldı; "Okunan kayit: 8, hatali satir: 0" | Geçti |
| 1.14 | Harf girişi | Menüde `abc` | Hata mesajı, program çökmez | "Gecersiz giris! Lutfen bir tam sayi giriniz." | Geçti |

## Modül 2 – Yığın ve Kuyruk

| No | Test | Girdi / adımlar | Beklenen | Gerçekleşen | Sonuç |
|---|---|---|---|---|---|
| 2.1 | Boş kuyruk | 3 öğrenci çıkarıldıktan sonra Dequeue ve listeleme | Hata vermeden uyarı | "Kuyruk bos, hizmet verilecek ogrenci yok", "Bekleyen ogrenci yok, kuyruk bos" | Geçti |
| 2.2 | Boş yığın | Tüm kayıtlar Pop ile çıkarıldıktan sonra Pop, Peek, listeleme | Hata vermeden uyarı | "geri alinacak islem yok", "gosterilecek islem yok", "Islem gecmisi yigini bos" | Geçti |
| 2.3 | Kuyruk FIFO sırası | Zeynep (2024010), sonra Can (2024011) eklendi; Dequeue iki kez | Zeynep önce çıkar | Önce Zeynep, sonra Can'a hizmet verildi | Geçti |
| 2.4 | Yığın LIFO sırası | Birkaç işlemden sonra yığını listele ve Pop yap | En son işlem en üstte, ilk Pop onu çıkarır | Listede en yeni kayıt "UST (TOP)" ve Pop ile ilk o çıktı | Geçti |
| 2.5 | Push ve Peek | Manuel Push, sonra Peek | Peek az önce eklenen kaydı gösterir | "Manuel: Elle eklenen islem" | Geçti |
| 2.6 | Geçersiz öğrenci numarası | `abc` | Hata, işlem iptal | "Ogrenci numarasi 1-12 haneli ve sadece rakamlardan olusmalidir." | Geçti |
| 2.7 | Katalogda olmayan kitap | Kitap ID 555 | Hata, işlem iptal | "555 numarali kitap katalogda bulunamadi." | Geçti |

## Modül 3 – Sıralama ve Arama

| No | Test | Girdi / adımlar | Beklenen | Gerçekleşen | Sonuç |
|---|---|---|---|---|---|
| 3.1 | Bubble ve Insertion Sort | Örnek veri, sayfa sayısına göre | 96, 160, 328, 436, 464, 551, 1312, 1463 sırası; sayaçlar raporlanır | Doğru sıra. Bubble: 25 karşılaştırma, 12 takas. Insertion: 18 karşılaştırma, 12 kaydırma | Geçti |
| 3.2 | Quick Sort (ID) | Örnek veri | ID 101'den 108'e artan sıra; sayaçlar raporlanır | Doğru sıra. 14 karşılaştırma, 9 takas | Geçti |
| 3.3 | Binary Search – bulunan ID | 106, 101, 108 | Bulundu, adım sayısı gösterilir | 106: 6. sırada, 2 adım. 101: 1. sırada, 3 adım. 108: 8. sırada, 4 adım | Geçti |
| 3.4 | Binary Search – bulunamayan ID | 999, 50 | Bulunamadı, adım sayısı gösterilir | 999: 4 adım, 50: 3 adım, ikisi de "BULUNAMADI" | Geçti |
| 3.5 | Boş katalog | Tüm kitaplar silindikten sonra Modül 3 | Hata vermeden uyarı | "Katalog bos, siralanacak kitap yok" ve "siralama ve arama yapilamaz" | Geçti |
| 3.6 | Tek kitaplı katalog | Yalnızca ID 108 kaldı | Sayaçlar 0, arama çalışır | Sayaçlar 0; ID 108 1 adımda bulundu | Geçti |

## Modül 4 – Graf

| No | Test | Girdi / adımlar | Beklenen | Gerçekleşen | Sonuç |
|---|---|---|---|---|---|
| 4.1 | Komşuluk matrisi | Seçenek 1 | 6x6 simetrik tablo | Köşegen 0, matris simetrik, mesafeler README ile aynı | Geçti |
| 4.2 | BFS | Başlangıç 2 (MYO Lab.) | Genişlik öncelikli sıra, 6 birim | 2, 1, 3, 5, 4, 6 | Geçti |
| 4.3 | DFS | Başlangıç 4 (Öğrenci İşleri) | Derinlik öncelikli sıra, 6 birim | 4, 1, 2, 3, 6, 5 | Geçti |
| 4.4 | Dijkstra | 1 → 6 | 400 m; Kütüphane, Öğrenci İşleri, Yemekhane, Konferans | 400 m, aynı rota (150 + 110 + 140) | Geçti |
| 4.5 | Dijkstra (ters yön) | 6 → 1 | 400 m | 400 m, rota ters sırada | Geçti |
| 4.6 | Dijkstra (alternatif rota) | 2 → 6 | 380 m (Lab., Mühendislik, Konferans) | 380 m (80 + 300) | Geçti |
| 4.7 | Aynı birim | 3 → 3 | 0 m | "En kisa mesafe: 0 metre" | Geçti |
| 4.8 | Geçersiz bina numarası | 9 | Anlaşılır hata | "Gecersiz bina numarasi! 1 ile 6 arasinda bir deger giriniz." | Geçti |

## Genel Testler

| No | Test | Girdi / adımlar | Beklenen | Gerçekleşen | Sonuç |
|---|---|---|---|---|---|
| G.1 | Geçersiz ana menü seçimi | `77`, `-5`, `abc`, boş satır | Hata mesajı, menü tekrar gösterilir | "Gecersiz secim" / "Gecersiz giris" mesajları, program devam etti | Geçti |
| G.2 | Hızlı demo | Ana menü 5 | 4 modülün fonksiyonları sırayla çalışır | Hatasız tamamlandı | Geçti |
| G.3 | Çıkışta bellek temizliği | Ana menü 0 | Düğümler delete edilir, adetler yazılır | "Kitap 8, Duyuru 4, Yigin 2, Kuyruk 3 adet silindi" | Geçti |
| G.4 | Girdi aniden biterse | Binary Search sırasında girdi kesildi | Program çökmeden temizlik yapıp çıkar | "Girdi sonlandi", ardından tüm düğümler silindi | Geçti |
| G.5 | Temiz derleme | `g++ -std=c++11 -Wall -Wextra` | Uyarı ve hata yok | Hiç uyarı çıkmadı | Geçti |
| G.6 | Türkçe karakter kontrolü | `.cpp` ve `.h` dosyalarında ASCII dışı karakter taraması | Hiç yok | Bulunmadı | Geçti |

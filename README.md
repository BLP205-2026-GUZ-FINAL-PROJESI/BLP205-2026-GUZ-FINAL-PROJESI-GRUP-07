# Kampüs Kütüphanesi ve Öğrenci Hizmetleri Otomasyonu

**Ders:** BLP 205 – Veri Yapıları | **Dönem:** 2026-2027 Güz | **Dil:** C++11
**Program:** Bilgisayar Programcılığı (Ön lisans, 2. sınıf) – Doğuş Üniversitesi MYO

Menülerle kullanılan bir konsol uygulamasıdır. Kitap kataloğu, duyuru panosu, ödünç kitap bekleme sırası, işlem geçmişi ve kampüs birimleri arasındaki rota bilgisi dört modül altında yönetilir.

> Grup üyeleri ve görev dağılımı için bkz. [GOREV_DAGILIMI.md](GOREV_DAGILIMI.md) · Test tablosu için bkz. [TEST_SENARYOLARI.md](TEST_SENARYOLARI.md)

---

## 1. Kullanılan Veri Yapıları

| Modül | Veri yapısı | Nerede kullanıldı |
|---|---|---|
| 1 | Çift yönlü doğrusal bağlı liste (`next` + `prev`) | Kitap kataloğu (`KitapListesi`) |
| 1 | Tek yönlü dairesel bağlı liste | Duyuru panosu (`DuyuruListesi`) |
| 1 | Metin dosyası (`;` ayıraçlı) | `kitaplar.txt` (ofstream / ifstream) |
| 2 | Bağlı liste tabanlı yığın (Stack, LIFO) | İşlem geçmişi (`IslemYigini`) |
| 2 | Bağlı liste tabanlı kuyruk (Queue, FIFO) | Ödünç kitap bekleyen öğrenciler (`OduncKuyrugu`) |
| 3 | Dizi + Bubble / Insertion / Quick Sort | Kitapların sayfaya ve ID'ye göre sıralanması |
| 3 | Binary Search | ID'ye göre sıralı dizide arama |
| 4 | İki boyutlu komşuluk matrisi | Kampüs grafı (`KampusGrafi`) |
| 4 | BFS (dizi kuyruk), DFS (özyineleme), Dijkstra | Gezinme ve en kısa rota |

## 2. Dosya Yapısı

```
main.cpp        Ana menü, örnek veri yükleme, hızlı demo, çıkışta bellek temizliği
yardimci.h      Ortak güvenli girdi okuma fonksiyonları
modul1.h/.cpp   Modül 1 - Bağlı listeler ve dosya işlemleri
modul2.h/.cpp   Modül 2 - Yığın ve kuyruk
modul3.h/.cpp   Modül 3 - Sıralama ve arama
modul4.h/.cpp   Modül 4 - Graf ve rota analizi
Makefile        Derleme kolaylığı (isteğe bağlı)
```

## 3. Derleme ve Çalıştırma

```bash
g++ -std=c++11 main.cpp modul1.cpp modul2.cpp modul3.cpp modul4.cpp -o kutuphane
./kutuphane          # Windows: kutuphane.exe
```

`make` kuruluysa sadece `make` yazmak yeterlidir (`make temizle` ile derleme dosyaları silinir).

## 4. Menü Özeti

**Ana menü:** `1` Modül 1 · `2` Modül 2 · `3` Modül 3 · `4` Modül 4 · `5` Hızlı tam demo · `0` Belleği temizle ve çık

| Modül | Alt menü seçenekleri |
|---|---|
| 1 | Başa ekle · Sona ekle · Araya ekle (hedef ID öncesine) · ID ile sil · İleri listele · Geri listele · Katalog analizi (+ sayfa eşiği) · Duyuru panosu (görüntüle/ekle) · Dosyaya yaz ve dosyadan oku |
| 2 | Öğrenciyi kuyruğa ekle (Enqueue) · Sıradakine kitap ver (Dequeue) · Kuyruğu listele (FIFO) · Yığını göster · Peek/Top · Pop/Undo · Manuel Push |
| 3 | Bubble vs Insertion Sort (sayfa sayısına göre) · Quick Sort (ID'ye göre) + Binary Search |
| 4 | Komşuluk matrisi · BFS · DFS · Dijkstra en kısa rota |

**Modüller arası bağlantı (entegrasyon):**
- Modül 1'deki her ekleme/silme/dosya işlemi, Modül 2'deki işlem geçmişi yığınına otomatik `push` edilir.
- Modül 2'de kuyruğa öğrenci eklenirken kitap ID'si Modül 1 kataloğundan doğrulanır.
- Modül 3, Modül 1'deki bağlı listeyi diziye aktararak çalışır (orijinal liste bozulmaz).

## 5. Örnek Kullanım

```
Seciminiz: 3                                  (Modul 3)
Alt Seciminiz: 2                              (Quick Sort + Binary Search)
Aranacak kitap ID (bitirmek icin 0): 106
[BULUNDU] ID 106 dizide 6. sirada. Adim sayisi: 2
Aranacak kitap ID (bitirmek icin 0): 999
[BULUNAMADI] ID 999 katalogda yok. Adim sayisi: 4
```

Program açılışta 8 kitap, 4 duyuru, 3 bekleyen öğrenci ve 6 birimlik kampüs modelini otomatik yükler.

## 6. Kampüs Modeli (referans model kullanıldı)

| No | Birim |
|---|---|
| 1 | Merkez Kütüphane |
| 2 | MYO Bilgisayar Laboratuvarı |
| 3 | Mühendislik Binası |
| 4 | Öğrenci İşleri |
| 5 | Yemekhane ve Sosyal Alan |
| 6 | Konferans Salonu |

Kenar ağırlıkları yürüme mesafesidir (metre): 1-2: 120, 1-3: 200, 1-4: 150, 2-3: 80, 2-5: 250, 3-4: 90, 3-6: 300, 4-5: 110, 5-6: 140. Graf yönsüzdür; matris simetriktir, `0` doğrudan yol olmadığını gösterir.

> Not: Mesafeler yönergedeki referans model için örnek değerlerdir. Farklı bir model kurulursa bu bölümde açıklanmalıdır.

## 7. Bellek Yönetimi

`new` ile ayrılan tüm düğümler `delete` edilir. Liste, yığın ve kuyruk sınıflarının `temizle()` fonksiyonu vardır; çıkışta çağrılır ve silinen düğüm sayısı ekrana yazılır. Sınıfların yıkıcıları (destructor) da aynı fonksiyonu çağırır. Dairesel listede önce daire açılır (`son->next = nullptr`), sonra düğümler silinir. Kopyalama yapıcıları `= delete` ile kapatılmıştır (çift silme olmasın diye). Girdi akışı beklenmedik şekilde kapanırsa (Ctrl+Z / Ctrl+D) program yine temizlik yaparak çıkar.

## 8. Bilinen Sınırlılıklar

- Konsol mesajları ve kod ASCII'dir (yönerge gereği); kullanıcı Türkçe karakterli kitap adı girebilir ancak tablo hizası konsol kodlamasına göre kayabilir.
- Aynı ID ile ikinci kitap eklenemez; kitap ID'si pozitif tam sayı olmalıdır.
- Dosya ayıracı `;` olduğundan kullanıcı girdisindeki `;` karakteri `,` ile değiştirilir.
- "Dosyadan oku" seçeneği satırları ekranda gösterir; dosyadaki kayıtları kataloğa geri yüklemez.
- Quick Sort son elemanı pivot seçer; zaten sıralı dizide en kötü durum O(n²) olur (veri küçük olduğundan sorun yaşanmaz).
- Yığındaki "Pop/Undo" yalnızca en üstteki kaydı yığından çıkarır; ilgili işlemi gerçekten geri almaz.
- Graf en fazla 10 birim içerir (`MAX_BINA`); Dijkstra negatif ağırlıkla çalışmaz (mesafeler zaten pozitiftir).
- Duyuru panosunda silme işlemi yoktur (yönergede istenmemiştir).


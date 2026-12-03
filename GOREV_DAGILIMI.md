# Görev Dağılımı

> \*\*Doldurulması gerekenler:\*\* `\[Ad Soyad]`, `\[Öğrenci No]`, `\[GitHub kullanıcı adı]` alanları. Her üye kendi bilgisini kendi hesabıyla commit ederek girmelidir.
> \*\*5 kişilik gruplar:\*\* Beşinci üye, grubun seçtiği modülde ana sorumlu öğrenciyle birlikte çalışır. Aşağıdaki "Ortak çalışma" sütununa hangi fonksiyonları kimin yazdığı açıkça bölünerek yazılmalıdır.

## 1\. Üyeler ve Ana Sorumluluklar

|Üye|Ad Soyad|Öğrenci No|GitHub|Ana sorumluluk|
|-|-|-|-|-|
|1. öğrenci|Berat EMİR|202507012027|mello017|Modül 1 – Bağlı listeler ve dosya işlemleri|
|2. öğrenci|Ramazan DEMİR|202507012116|ramazandemir2-hash|Modül 2 – Yığın ve kuyruk|
|3. öğrenci|Bulut Deniz AVCI|202507012057|Bulut-7|Modül 3 – Sıralama ve arama|
|4. öğrenci|Hasan Oğuz UYSAL|202507012032|434w|Modül 4 – Graf ve rota analizi|

## 2\. Yazılan Fonksiyonlar ve Dosyalar

|Üye|Dosyalar|Yazdığı fonksiyonlar / sınıflar|
|-|-|-|
|1. öğrenci|`modul1.h`, `modul1.cpp`|`KitapListesi` (`basaEkle`, `sonaEkle`, `arayaEkle`, `idIleSil`, `ileriListele`, `geriListele`, `analizYap`, `dosyayaYaz`, `diziyeAktar`, `temizle`), `DuyuruListesi` (`duyuruEkle`, `tamTurYazdir`, `temizle`), `dosyadanOkuVeGoster`, `modul1Menu`, `modul1OrnekVeriYukle`, `modul1Demo`|
|2. öğrenci|`modul2.h`, `modul2.cpp`|`IslemYigini` (`push`, `pop`, `peek`, `listele`, `temizle`), `OduncKuyrugu` (`enqueue`, `dequeue`, `listele`, `temizle`), `modul2Menu`, `modul2OrnekVeriYukle`, `modul2Demo`|
|3. öğrenci|`modul3.h`, `modul3.cpp`|`bubbleSortSayfa`, `insertionSortSayfa`, `quickSortId` (`bolumle`, `quickSortYardimci`), `binarySearchId`, `modul3Menu`, `modul3Demo`|
|4. öğrenci|`modul4.h`, `modul4.cpp`|`KampusGrafi` (`binaEkle`, `kenarEkle`, `matrisYazdir`, `bfs`, `dfs`, `enKisaYol` = Dijkstra), `modul4Menu`, `modul4OrnekVeriYukle`, `modul4Demo`|

## 3\. Ortak / Entegrasyon İşleri

|İş|Sorumlu|Açıklama|
|-|-|-|
|`yardimci.h`, `Makefile`, `.gitignore`, bu dosya|1. öğrenci|Ortak girdi okuma fonksiyonları, derleme dosyaları, görev tablosu|
|`main.cpp` (ana menü, hızlı demo, çıkışta `delete`)|2. öğrenci|Modüllerin tek programda birleştirilmesi, modüller arası bağlantı|
|`TEST\_SENARYOLARI.md`|3. öğrenci|Zorunlu test senaryolarının çalıştırılması ve sonuçların yazılması|
|`README.md`, `ekran\_goruntuleri/`|4. öğrenci|Proje açıklaması, ekran görüntüleri|

## 4\. Çapraz Test ve İnceleme (kim kimin kodunu test etti)

|Test eden|Test edilen modül|Test edilen senaryolar|
|-|-|-|
|1. öğrenci|Modül 2|Boş yığın/kuyruk, FIFO sırası, geçersiz öğrenci numarası, katalogda olmayan kitap ID'si|
|2. öğrenci|Modül 3|Sıralama doğruluğu, Binary Search bulunan ve bulunamayan ID, boş katalog|
|3. öğrenci|Modül 4|Matris simetrisi, BFS/DFS sırası, Dijkstra rotaları, geçersiz bina numarası|
|4. öğrenci|Modül 1|Boş liste, baş/son/araya ekleme, ilk/orta/son silme, ileri-geri listeleme, dairesel tur, dosya işlemleri|

Pull request incelemeleri de aynı eşleşmeye göre yapılır (bir öğrenci, test ettiği modülün PR'ını inceler ve onaylar).

## 5\. Her Üyenin Savunmada Anlatacağı Konular

|Üye|Veri yapısı|Anlatılacak test senaryosu|
|-|-|-|
|1. öğrenci|Çift yönlü liste, dairesel liste|Dairesel listede bir tam turun sonsuz döngüye girmeden bitmesi|
|2. öğrenci|Yığın (LIFO), kuyruk (FIFO)|Kuyruğun ilk giren ilk çıkar sırasını koruması|
|3. öğrenci|Dizi, sıralama algoritmaları, ikili arama|Binary Search ile bulunan ve bulunamayan ID denemesi|
|4. öğrenci|Komşuluk matrisi, graf algoritmaları|İki bina arası Dijkstra rotası|




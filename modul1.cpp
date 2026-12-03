#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include "modul1.h"
#include "modul2.h"
#include "yardimci.h"

static const char* KATALOG_DOSYASI = "kitaplar.txt";

// ------------------------------------------------------------
// KitapListesi (cift yonlu dogrusal bagli liste)
// ------------------------------------------------------------

KitapListesi::KitapListesi() : bas(nullptr), son(nullptr), adet(0) {
}

KitapListesi::~KitapListesi() {
    temizle();
}

bool KitapListesi::bosMu() const {
    return bas == nullptr;
}

int KitapListesi::kitapSayisi() const {
    return adet;
}

// ID'ye sahip dugumu arar, bulamazsa nullptr doner
KitapDugumu* KitapListesi::idIleDugumBul(int id) const {
    for (KitapDugumu* p = bas; p != nullptr; p = p->next) {
        if (p->veri.id == id) {
            return p;
        }
    }
    return nullptr;
}

bool KitapListesi::idVarMi(int id) const {
    return idIleDugumBul(id) != nullptr;
}

bool KitapListesi::kitapBul(int id, Kitap& sonuc) const {
    KitapDugumu* d = idIleDugumBul(id);
    if (d == nullptr) {
        return false;
    }
    sonuc = d->veri;
    return true;
}

// Listenin basina ekler
bool KitapListesi::basaEkle(const Kitap& k) {
    if (idVarMi(k.id)) {
        return false;
    }
    KitapDugumu* yeni = new KitapDugumu;
    yeni->veri = k;
    yeni->prev = nullptr;
    yeni->next = bas;
    if (bas != nullptr) {
        bas->prev = yeni;  // eski ilk dugum artik ikinci
    } else {
        son = yeni;        // liste bostu, tek dugum hem bas hem son
    }
    bas = yeni;
    adet++;
    return true;
}

// Listenin sonuna ekler
bool KitapListesi::sonaEkle(const Kitap& k) {
    if (idVarMi(k.id)) {
        return false;
    }
    KitapDugumu* yeni = new KitapDugumu;
    yeni->veri = k;
    yeni->next = nullptr;
    yeni->prev = son;
    if (son != nullptr) {
        son->next = yeni;
    } else {
        bas = yeni;
    }
    son = yeni;
    adet++;
    return true;
}

// hedefId'li dugumun ONCESINE ekler
bool KitapListesi::arayaEkle(int hedefId, const Kitap& k) {
    KitapDugumu* hedef = idIleDugumBul(hedefId);
    if (hedef == nullptr) {
        return false;  // hedef ID yok
    }
    if (idVarMi(k.id)) {
        return false;  // yeni ID zaten var
    }
    if (hedef == bas) {
        return basaEkle(k);  // hedef ilk dugumse bastan eklemek ile ayni
    }
    KitapDugumu* yeni = new KitapDugumu;
    yeni->veri = k;
    yeni->next = hedef;
    yeni->prev = hedef->prev;
    hedef->prev->next = yeni;  // onceki dugum yeniyi gostersin
    hedef->prev = yeni;        // hedef yeniyi onceki bilsin
    adet++;
    return true;
}

// ID'ye gore siler (ilk, orta veya son dugum)
bool KitapListesi::idIleSil(int id) {
    KitapDugumu* d = idIleDugumBul(id);
    if (d == nullptr) {
        return false;
    }
    if (d->prev != nullptr) {
        d->prev->next = d->next;
    } else {
        bas = d->next;  // ilk dugum siliniyor
    }
    if (d->next != nullptr) {
        d->next->prev = d->prev;
    } else {
        son = d->prev;  // son dugum siliniyor
    }
    delete d;
    adet--;
    return true;
}

void kitapBaslikYaz() {
    std::cout << std::left << std::setw(7) << "ID" << std::setw(30) << "Kitap Adi"
              << std::setw(26) << "Yazar" << std::right << std::setw(7) << "Sayfa" << "\n";
    cizgiYaz(70);
}

void kitapSatirYaz(const Kitap& k) {
    std::cout << std::left << std::setw(7) << k.id << std::setw(30) << k.ad
              << std::setw(26) << k.yazar << std::right << std::setw(7) << k.sayfa << "\n";
}

// next baglantisi ile bastan sona
void KitapListesi::ileriListele() const {
    if (bosMu()) {
        std::cout << "[UYARI] Katalog bos, listelenecek kitap yok.\n";
        return;
    }
    std::cout << "\n--- Kitaplar (bastan sona, next ile) ---\n";
    kitapBaslikYaz();
    for (KitapDugumu* p = bas; p != nullptr; p = p->next) {
        kitapSatirYaz(p->veri);
    }
    std::cout << "Toplam: " << adet << " kitap\n";
}

// prev baglantisi ile sondan basa
void KitapListesi::geriListele() const {
    if (bosMu()) {
        std::cout << "[UYARI] Katalog bos, listelenecek kitap yok.\n";
        return;
    }
    std::cout << "\n--- Kitaplar (sondan basa, prev ile) ---\n";
    kitapBaslikYaz();
    for (KitapDugumu* p = son; p != nullptr; p = p->prev) {
        kitapSatirYaz(p->veri);
    }
    std::cout << "Toplam: " << adet << " kitap\n";
}

// Katalog istatistikleri
void KitapListesi::analizYap(int sayfaEsigi) const {
    if (bosMu()) {
        std::cout << "[UYARI] Katalog bos, analiz yapilamaz.\n";
        return;
    }
    long toplamSayfa = 0;
    KitapDugumu* enAz = bas;
    KitapDugumu* enCok = bas;
    for (KitapDugumu* p = bas; p != nullptr; p = p->next) {
        toplamSayfa += p->veri.sayfa;
        if (p->veri.sayfa < enAz->veri.sayfa) {
            enAz = p;
        }
        if (p->veri.sayfa > enCok->veri.sayfa) {
            enCok = p;
        }
    }
    double ortalama = static_cast<double>(toplamSayfa) / adet;

    std::cout << "\n--- Katalog Analizi ---\n";
    std::cout << "Toplam kitap sayisi : " << adet << "\n";
    std::cout << "Toplam sayfa sayisi : " << toplamSayfa << "\n";
    std::cout << "Ortalama sayfa      : " << std::fixed << std::setprecision(2) << ortalama << "\n";
    std::cout << "En az sayfali kitap : " << enAz->veri.ad << " (" << enAz->veri.sayfa << " sayfa)\n";
    std::cout << "En cok sayfali kitap: " << enCok->veri.ad << " (" << enCok->veri.sayfa << " sayfa)\n";

    std::cout << "\n" << sayfaEsigi << " sayfadan fazla olan kitaplar:\n";
    int sayac = 0;
    for (KitapDugumu* p = bas; p != nullptr; p = p->next) {
        if (p->veri.sayfa > sayfaEsigi) {
            if (sayac == 0) {
                kitapBaslikYaz();
            }
            kitapSatirYaz(p->veri);
            sayac++;
        }
    }
    if (sayac == 0) {
        std::cout << "(Bu esigi asan kitap bulunamadi)\n";
    }
}

// Katalogu "ID;Ad;Yazar;Sayfa" bicimiyle metin dosyasina yazar
bool KitapListesi::dosyayaYaz(const std::string& dosyaAdi) const {
    std::ofstream dosya(dosyaAdi.c_str());
    if (!dosya.is_open()) {
        return false;
    }
    for (KitapDugumu* p = bas; p != nullptr; p = p->next) {
        dosya << p->veri.id << ';' << p->veri.ad << ';' << p->veri.yazar << ';' << p->veri.sayfa << '\n';
    }
    dosya.close();
    return true;
}

// Modul 3 icin: liste elemanlarini diziye kopyalar, kopyalanan adedi doner
int KitapListesi::diziyeAktar(Kitap dizi[], int kapasite) const {
    int i = 0;
    for (KitapDugumu* p = bas; p != nullptr && i < kapasite; p = p->next) {
        dizi[i] = p->veri;
        i++;
    }
    return i;
}

// Tum dugumleri delete eder
int KitapListesi::temizle() {
    int silinen = 0;
    while (bas != nullptr) {
        KitapDugumu* gecici = bas;
        bas = bas->next;
        delete gecici;
        silinen++;
    }
    son = nullptr;
    adet = 0;
    return silinen;
}

// ------------------------------------------------------------
// DuyuruListesi (tek yonlu dairesel bagli liste)
// ------------------------------------------------------------

DuyuruListesi::DuyuruListesi() : bas(nullptr), son(nullptr), adet(0), sonNo(0) {
}

DuyuruListesi::~DuyuruListesi() {
    temizle();
}

bool DuyuruListesi::bosMu() const {
    return bas == nullptr;
}

// Sona ekler; son dugumun next'i hep ilk dugumu gosterir
void DuyuruListesi::duyuruEkle(const std::string& metin) {
    DuyuruDugumu* yeni = new DuyuruDugumu;
    sonNo++;
    yeni->no = sonNo;
    yeni->metin = metin;
    if (bas == nullptr) {
        yeni->next = yeni;  // tek dugum kendini gosterir
        bas = yeni;
        son = yeni;
    } else {
        son->next = yeni;
        yeni->next = bas;   // daireyi kapat
        son = yeni;
    }
    adet++;
}

// Baslangic dugumune geri donene kadar bir tam tur yazdirir
void DuyuruListesi::tamTurYazdir() const {
    if (bosMu()) {
        std::cout << "[UYARI] Duyuru panosu bos.\n";
        return;
    }
    std::cout << "\n--- Duyuru Panosu (bir tam tur) ---\n";
    DuyuruDugumu* p = bas;
    do {
        std::cout << "Duyuru #" << p->no << ": " << p->metin << "\n";
        p = p->next;
    } while (p != bas);  // basa donunce dur, sonsuz dongu olmaz
    std::cout << "(Baslangic dugumune donuldu: Duyuru #" << bas->no << ", toplam " << adet << " duyuru)\n";
}

int DuyuruListesi::temizle() {
    int silinen = 0;
    if (bas != nullptr) {
        son->next = nullptr;  // once daireyi ac, yoksa dongu bitmez
        while (bas != nullptr) {
            DuyuruDugumu* gecici = bas;
            bas = bas->next;
            delete gecici;
            silinen++;
        }
    }
    son = nullptr;
    adet = 0;
    return silinen;
}

// ------------------------------------------------------------
// Dosyadan okuma
// ------------------------------------------------------------

// "ID;Ad;Yazar;Sayfa" satirini parcalar
static bool satiriAyristir(const std::string& satir, Kitap& k) {
    std::stringstream ss(satir);
    std::string idMetin, ad, yazar, sayfaMetin;
    if (!std::getline(ss, idMetin, ';')) return false;
    if (!std::getline(ss, ad, ';')) return false;
    if (!std::getline(ss, yazar, ';')) return false;
    if (!std::getline(ss, sayfaMetin, ';')) return false;
    if (!tamSayiyaCevir(idMetin, k.id)) return false;
    if (!tamSayiyaCevir(sayfaMetin, k.sayfa)) return false;
    k.ad = ad;
    k.yazar = yazar;
    return true;
}

bool dosyadanOkuVeGoster(const std::string& dosyaAdi) {
    std::ifstream dosya(dosyaAdi.c_str());
    if (!dosya.is_open()) {
        std::cout << "[HATA] Dosya acilamadi: " << dosyaAdi << " (once dosyaya yaziniz)\n";
        return false;
    }
    std::string satir;
    int satirNo = 0;

    std::cout << "\n--- " << dosyaAdi << " dosyasindaki ham satirlar (ayirac: ;) ---\n";
    while (std::getline(dosya, satir)) {
        satir = bosluklariKirp(satir);
        if (satir.empty()) {
            continue;
        }
        satirNo++;
        std::cout << satirNo << ") " << satir << "\n";
    }
    if (satirNo == 0) {
        std::cout << "(Dosya bos)\n";
        return true;
    }

    // Dosyanin basina don ve alanlara ayirarak tablo olarak goster
    dosya.clear();
    dosya.seekg(0, std::ios::beg);
    std::cout << "\n--- Alanlarina ayrilmis kayitlar ---\n";
    kitapBaslikYaz();
    int gecerli = 0;
    int hatali = 0;
    while (std::getline(dosya, satir)) {
        satir = bosluklariKirp(satir);
        if (satir.empty()) {
            continue;
        }
        Kitap k;
        if (satiriAyristir(satir, k)) {
            kitapSatirYaz(k);
            gecerli++;
        } else {
            hatali++;
        }
    }
    std::cout << "Okunan kayit: " << gecerli << ", hatali satir: " << hatali << "\n";
    dosya.close();
    return true;
}

// ------------------------------------------------------------
// Ornek veri
// ------------------------------------------------------------

void modul1OrnekVeriYukle(KitapListesi& kitaplar, DuyuruListesi& duyurular) {
    // ID ve sayfa degerleri bilerek karisik sirada eklenir (siralama testi icin)
    Kitap ornekler[8] = {
        {105, "Kurk Mantolu Madonna", "Sabahattin Ali", 160},
        {101, "Kucuk Prens", "Antoine de Saint-Exupery", 96},
        {108, "Algoritmalara Giris", "Thomas Cormen", 1312},
        {103, "Suc ve Ceza", "Fyodor Dostoyevski", 551},
        {107, "Temiz Kod", "Robert C. Martin", 464},
        {102, "Sefiller", "Victor Hugo", 1463},
        {104, "1984", "George Orwell", 328},
        {106, "Ince Memed", "Yasar Kemal", 436}
    };
    for (int i = 0; i < 8; i++) {
        kitaplar.sonaEkle(ornekler[i]);
    }
    duyurular.duyuruEkle("Kutuphane hafta ici 08.30 - 22.00 saatleri arasinda aciktir.");
    duyurular.duyuruEkle("Final haftasinda kutuphane 7/24 acik olacaktir.");
    duyurular.duyuruEkle("Odunc alinan kitaplar 14 gun icinde iade edilmelidir.");
    duyurular.duyuruEkle("Yeni gelen kitaplar katalogda yayinlanmistir.");
}

// ------------------------------------------------------------
// Menu islemleri
// ------------------------------------------------------------

// Yeni kitap bilgilerini ister ve dogrular. Gecersizse false doner.
static bool yeniKitapBilgisiOku(const KitapListesi& liste, Kitap& k) {
    int id = tamSayiOku("Kitap ID (pozitif tam sayi): ");
    if (id <= 0) {
        std::cout << "[HATA] Kitap ID pozitif olmalidir. Islem iptal edildi.\n";
        return false;
    }
    if (liste.idVarMi(id)) {
        std::cout << "[HATA] " << id << " numarali kitap zaten kayitli. Islem iptal edildi.\n";
        return false;
    }
    k.id = id;
    k.ad = metinOku("Kitap adi: ");
    k.yazar = metinOku("Yazar adi: ");
    int sayfa = tamSayiOku("Sayfa sayisi: ");
    if (sayfa <= 0) {
        std::cout << "[HATA] Sayfa sayisi pozitif olmalidir. Islem iptal edildi.\n";
        return false;
    }
    k.sayfa = sayfa;
    return true;
}

static void kitapBasaEkleIslemi(KitapListesi& kitaplar, IslemYigini& gecmis) {
    Kitap k;
    if (!yeniKitapBilgisiOku(kitaplar, k)) return;
    kitaplar.basaEkle(k);
    std::cout << "[+] Kitap listenin basina eklendi (ID " << k.id << ").\n";
    gecmis.push("Modul 1: Kitap basa eklendi (ID " + sayiMetne(k.id) + " - " + k.ad + ")");
}

static void kitapSonaEkleIslemi(KitapListesi& kitaplar, IslemYigini& gecmis) {
    Kitap k;
    if (!yeniKitapBilgisiOku(kitaplar, k)) return;
    kitaplar.sonaEkle(k);
    std::cout << "[+] Kitap listenin sonuna eklendi (ID " << k.id << ").\n";
    gecmis.push("Modul 1: Kitap sona eklendi (ID " + sayiMetne(k.id) + " - " + k.ad + ")");
}

static void kitapArayaEkleIslemi(KitapListesi& kitaplar, IslemYigini& gecmis) {
    if (kitaplar.bosMu()) {
        std::cout << "[UYARI] Katalog bos, araya ekleme icin hedef kitap yok. Once basa veya sona ekleyin.\n";
        return;
    }
    int hedef = tamSayiOku("Hedef kitap ID (yeni kitap bu ID'nin oncesine eklenecek): ");
    if (!kitaplar.idVarMi(hedef)) {
        std::cout << "[HATA] " << hedef << " numarali hedef kitap bulunamadi.\n";
        return;
    }
    Kitap k;
    if (!yeniKitapBilgisiOku(kitaplar, k)) return;
    kitaplar.arayaEkle(hedef, k);
    std::cout << "[+] Kitap basariyla ID " << hedef << " oncesine eklendi.\n";
    gecmis.push("Modul 1: Kitap araya eklendi (ID " + sayiMetne(k.id) + ", hedef " + sayiMetne(hedef) + ")");
}

static void kitapSilIslemi(KitapListesi& kitaplar, IslemYigini& gecmis) {
    if (kitaplar.bosMu()) {
        std::cout << "[UYARI] Katalog bos, silinecek kitap yok.\n";
        return;
    }
    int id = tamSayiOku("Silinecek kitap ID: ");
    if (kitaplar.idIleSil(id)) {
        std::cout << "[-] " << id << " numarali kitap silindi.\n";
        gecmis.push("Modul 1: Kitap silindi (ID " + sayiMetne(id) + ")");
    } else {
        std::cout << "[HATA] " << id << " numarali kitap bulunamadi.\n";
    }
}

static void katalogAnaliziIslemi(const KitapListesi& kitaplar) {
    if (kitaplar.bosMu()) {
        std::cout << "[UYARI] Katalog bos, analiz yapilamaz.\n";
        return;
    }
    int esik = tamSayiOku("Sayfa esigi (bu sayidan fazla sayfali kitaplar ayrica listelenir): ");
    if (esik < 0) {
        std::cout << "[HATA] Esik negatif olamaz.\n";
        return;
    }
    kitaplar.analizYap(esik);
}

static void duyuruMenusu(DuyuruListesi& duyurular, IslemYigini& gecmis) {
    std::cout << "\n  1. Duyurulari goruntule (bir tam tur)\n";
    std::cout << "  2. Yeni duyuru ekle\n";
    std::cout << "  0. Geri\n";
    int secim = tamSayiOku("Duyuru seciminiz: ");
    if (secim == 1) {
        duyurular.tamTurYazdir();
    } else if (secim == 2) {
        std::string metin = metinOku("Duyuru metni: ");
        duyurular.duyuruEkle(metin);
        std::cout << "[+] Duyuru eklendi.\n";
        gecmis.push("Modul 1: Duyuru eklendi (" + metin + ")");
    } else if (secim != 0) {
        std::cout << "[HATA] Gecersiz secim!\n";
    }
}

static void dosyaIslemi(const KitapListesi& kitaplar, IslemYigini& gecmis) {
    if (kitaplar.bosMu()) {
        std::cout << "[UYARI] Katalog bos, dosyaya yazilacak kayit yok.\n";
        return;
    }
    if (!kitaplar.dosyayaYaz(KATALOG_DOSYASI)) {
        std::cout << "[HATA] Dosya yazilamadi: " << KATALOG_DOSYASI << "\n";
        return;
    }
    std::cout << "[OK] " << kitaplar.kitapSayisi() << " kitap " << KATALOG_DOSYASI << " dosyasina yazildi.\n";
    gecmis.push("Modul 1: Katalog dosyaya yazildi (" + sayiMetne(kitaplar.kitapSayisi()) + " kayit)");
    std::cout << "Dosya yeniden aciliyor ve satirlar okunuyor...\n";
    dosyadanOkuVeGoster(KATALOG_DOSYASI);
}

void modul1Menu(KitapListesi& kitaplar, DuyuruListesi& duyurular, IslemYigini& gecmis) {
    bool devam = true;
    while (devam) {
        std::cout << "\n--- [MODUL 1: BAGLI LISTELER & DOSYA ISLEMLERI] ---\n";
        std::cout << "1. Kitap Basa Ekle (Cift Yonlu Bagli Liste)\n";
        std::cout << "2. Kitap Sona Ekle (Cift Yonlu Bagli Liste)\n";
        std::cout << "3. Kitap Araya Ekle (Hedef ID Oncesine)\n";
        std::cout << "4. Kitap Sil (ID ile)\n";
        std::cout << "5. Kitaplari Bastan Sona Listele (next ile Ileri)\n";
        std::cout << "6. Kitaplari Sondan Basa Listele (prev ile Ters)\n";
        std::cout << "7. Katalog Istatistik Analizi (Toplam, Ortalama, Min, Max, Filtre)\n";
        std::cout << "8. Dairesel Bagli Liste Duyuru Panosunu Goruntule / Ekle\n";
        std::cout << "9. Katalogu Dosyaya Yaz (ofstream) ve Dosyadan Oku (ifstream)\n";
        std::cout << "0. Ana Menuye Don\n";
        int secim = tamSayiOku("Alt Seciminiz: ");
        switch (secim) {
            case 1: kitapBasaEkleIslemi(kitaplar, gecmis); break;
            case 2: kitapSonaEkleIslemi(kitaplar, gecmis); break;
            case 3: kitapArayaEkleIslemi(kitaplar, gecmis); break;
            case 4: kitapSilIslemi(kitaplar, gecmis); break;
            case 5: kitaplar.ileriListele(); break;
            case 6: kitaplar.geriListele(); break;
            case 7: katalogAnaliziIslemi(kitaplar); break;
            case 8: duyuruMenusu(duyurular, gecmis); break;
            case 9: dosyaIslemi(kitaplar, gecmis); break;
            case 0: devam = false; break;
            default:
                std::cout << "[HATA] Gecersiz secim! Lutfen menudeki numaralardan birini giriniz.\n";
        }
    }
}

void modul1Demo(KitapListesi& kitaplar, DuyuruListesi& duyurular) {
    std::cout << "\n===== MODUL 1 DEMO =====\n";
    kitaplar.ileriListele();
    kitaplar.geriListele();
    kitaplar.analizYap(400);
    duyurular.tamTurYazdir();
    if (kitaplar.dosyayaYaz(KATALOG_DOSYASI)) {
        std::cout << "\n[OK] Katalog dosyaya yazildi, simdi dosyadan okunuyor:\n";
        dosyadanOkuVeGoster(KATALOG_DOSYASI);
    }
}

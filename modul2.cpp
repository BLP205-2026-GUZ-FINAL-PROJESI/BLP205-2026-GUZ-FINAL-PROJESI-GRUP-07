// ============================================================
// modul2.cpp - MODUL 2: Yigin (Stack) ve Kuyruk (Queue)
// Her ikisi de bagli liste ile gerceklenmistir.
// ============================================================

#include <iostream>
#include "modul2.h"
#include "yardimci.h"

// ------------------------------------------------------------
// IslemYigini (bagli liste tabanli Stack, LIFO)
// ------------------------------------------------------------

IslemYigini::IslemYigini() : ust(nullptr), adet(0) {
}

IslemYigini::~IslemYigini() {
    temizle();
}

bool IslemYigini::bosMu() const {
    return ust == nullptr;
}

int IslemYigini::boyut() const {
    return adet;
}

// Yeni dugumu tepeye koyar
void IslemYigini::push(const std::string& aciklama) {
    YiginDugumu* yeni = new YiginDugumu;
    yeni->aciklama = aciklama;
    yeni->alt = ust;  // eski tepe artik bir alttaki dugum
    ust = yeni;
    adet++;
}

// Tepedeki dugumu cikarir
bool IslemYigini::pop(std::string& cikan) {
    if (ust == nullptr) {
        return false;  // yigin bos
    }
    YiginDugumu* gecici = ust;
    cikan = gecici->aciklama;
    ust = ust->alt;
    delete gecici;
    adet--;
    return true;
}

// Tepedeki dugumu cikarmadan gosterir
bool IslemYigini::peek(std::string& ustteki) const {
    if (ust == nullptr) {
        return false;
    }
    ustteki = ust->aciklama;
    return true;
}

// Tepeden tabana listeler
void IslemYigini::listele() const {
    if (bosMu()) {
        std::cout << "[UYARI] Islem gecmisi yigini bos.\n";
        return;
    }
    std::cout << "\n--- Islem Gecmisi Yigini (en yeni ustte, LIFO) ---\n";
    int sira = 1;
    for (YiginDugumu* p = ust; p != nullptr; p = p->alt) {
        std::cout << sira << ". " << p->aciklama;
        if (sira == 1) {
            std::cout << "   <-- UST (TOP)";
        }
        std::cout << "\n";
        sira++;
    }
    std::cout << "Yigin boyutu: " << adet << "\n";
}

int IslemYigini::temizle() {
    int silinen = 0;
    while (ust != nullptr) {
        YiginDugumu* gecici = ust;
        ust = ust->alt;
        delete gecici;
        silinen++;
    }
    adet = 0;
    return silinen;
}

// ------------------------------------------------------------
// OduncKuyrugu (bagli liste tabanli Queue, FIFO)
// ------------------------------------------------------------

OduncKuyrugu::OduncKuyrugu() : bas(nullptr), son(nullptr), adet(0) {
}

OduncKuyrugu::~OduncKuyrugu() {
    temizle();
}

bool OduncKuyrugu::bosMu() const {
    return bas == nullptr;
}

int OduncKuyrugu::boyut() const {
    return adet;
}

// Sona ekler
void OduncKuyrugu::enqueue(const OgrenciKaydi& kayit) {
    KuyrukDugumu* yeni = new KuyrukDugumu;
    yeni->veri = kayit;
    yeni->next = nullptr;
    if (son == nullptr) {
        bas = yeni;        // kuyruk bostu
    } else {
        son->next = yeni;  // eski son artik yeniyi gosterir
    }
    son = yeni;
    adet++;
}

// Bastan cikarir (ilk giren ilk cikar)
bool OduncKuyrugu::dequeue(OgrenciKaydi& cikan) {
    if (bas == nullptr) {
        return false;  // kuyruk bos
    }
    KuyrukDugumu* gecici = bas;
    cikan = gecici->veri;
    bas = bas->next;
    if (bas == nullptr) {
        son = nullptr;  // kuyruk bosaldi, son da sifirlanmali
    }
    delete gecici;
    adet--;
    return true;
}

// Siradaki ogrencileri FIFO sirasiyla listeler
void OduncKuyrugu::listele() const {
    if (bosMu()) {
        std::cout << "[UYARI] Bekleyen ogrenci yok, kuyruk bos.\n";
        return;
    }
    std::cout << "\n--- Bekleyen Ogrenci Kuyrugu (FIFO) ---\n";
    int sira = 1;
    for (KuyrukDugumu* p = bas; p != nullptr; p = p->next) {
        std::cout << sira << ". [" << p->veri.ogrenciNo << "] " << p->veri.adSoyad
                  << " -> Kitap: " << p->veri.kitapAdi << " (ID " << p->veri.kitapId << ")";
        if (sira == 1) {
            std::cout << "   <-- SIRADAKI";
        }
        std::cout << "\n";
        sira++;
    }
    std::cout << "Bekleyen ogrenci sayisi: " << adet << "\n";
}

int OduncKuyrugu::temizle() {
    int silinen = 0;
    while (bas != nullptr) {
        KuyrukDugumu* gecici = bas;
        bas = bas->next;
        delete gecici;
        silinen++;
    }
    son = nullptr;
    adet = 0;
    return silinen;
}

// ------------------------------------------------------------
// Ornek veri
// ------------------------------------------------------------

void modul2OrnekVeriYukle(IslemYigini& gecmis, OduncKuyrugu& kuyruk) {
    OgrenciKaydi o1 = {"2024001", "Ali Yilmaz", 101, "Kucuk Prens"};
    OgrenciKaydi o2 = {"2024002", "Ayse Demir", 104, "1984"};
    OgrenciKaydi o3 = {"2024003", "Mehmet Kaya", 107, "Temiz Kod"};
    kuyruk.enqueue(o1);
    kuyruk.enqueue(o2);
    kuyruk.enqueue(o3);
    gecmis.push("Sistem: ornek veriler yuklendi");
    gecmis.push("Modul 2: 3 ogrenci odunc kuyruguna eklendi");
}

// ------------------------------------------------------------
// Menu islemleri
// ------------------------------------------------------------

static void siraEkleIslemi(IslemYigini& gecmis, OduncKuyrugu& kuyruk, const KitapListesi& kitaplar) {
    std::string no = bosluklariKirp(satirOku("Ogrenci numarasi (sadece rakam): "));
    if (!sadeceRakamMi(no) || no.size() > 12) {
        std::cout << "[HATA] Ogrenci numarasi 1-12 haneli ve sadece rakamlardan olusmalidir. Islem iptal edildi.\n";
        return;
    }
    std::string adSoyad = metinOku("Ad Soyad: ");
    int kitapId = tamSayiOku("Talep edilen kitap ID: ");
    Kitap kitap;
    if (!kitaplar.kitapBul(kitapId, kitap)) {
        std::cout << "[HATA] " << kitapId << " numarali kitap katalogda bulunamadi. Islem iptal edildi.\n";
        return;
    }
    OgrenciKaydi kayit;
    kayit.ogrenciNo = no;
    kayit.adSoyad = adSoyad;
    kayit.kitapId = kitapId;
    kayit.kitapAdi = kitap.ad;
    kuyruk.enqueue(kayit);
    std::cout << "[+] " << adSoyad << " kuyruga eklendi (sira no: " << kuyruk.boyut() << ").\n";
    gecmis.push("Modul 2: Kuyruga eklendi - " + no + " " + adSoyad + " (" + kitap.ad + ")");
}

static void siradakiniCikarIslemi(IslemYigini& gecmis, OduncKuyrugu& kuyruk) {
    OgrenciKaydi kayit;
    if (!kuyruk.dequeue(kayit)) {
        std::cout << "[UYARI] Kuyruk bos, hizmet verilecek ogrenci yok.\n";
        return;
    }
    std::cout << "[OK] Hizmet verildi: " << kayit.adSoyad << " (" << kayit.ogrenciNo << ") -> "
              << kayit.kitapAdi << " odunc verildi.\n";
    std::cout << "Kuyrukta kalan ogrenci sayisi: " << kuyruk.boyut() << "\n";
    gecmis.push("Modul 2: Kitap verildi - " + kayit.ogrenciNo + " " + kayit.adSoyad + " (" + kayit.kitapAdi + ")");
}

static void peekIslemi(const IslemYigini& gecmis) {
    std::string ustteki;
    if (!gecmis.peek(ustteki)) {
        std::cout << "[UYARI] Islem gecmisi bos, gosterilecek islem yok.\n";
        return;
    }
    std::cout << "En son yapilan islem (Peek/Top): " << ustteki << "\n";
}

static void popIslemi(IslemYigini& gecmis) {
    std::string cikan;
    if (!gecmis.pop(cikan)) {
        std::cout << "[UYARI] Islem gecmisi bos, geri alinacak islem yok.\n";
        return;
    }
    std::cout << "[-] Yigindan cikarildi (Pop): " << cikan << "\n";
    std::cout << "Yigindaki kalan kayit sayisi: " << gecmis.boyut() << "\n";
}

static void manuelPushIslemi(IslemYigini& gecmis) {
    std::string aciklama = metinOku("Islem aciklamasi: ");
    gecmis.push("Manuel: " + aciklama);
    std::cout << "[+] Kayit yigina eklendi (Push).\n";
}

void modul2Menu(IslemYigini& gecmis, OduncKuyrugu& kuyruk, const KitapListesi& kitaplar) {
    bool devam = true;
    while (devam) {
        std::cout << "\n--- [MODUL 2: YIGIN (STACK) & KUYRUK (QUEUE)] ---\n";
        std::cout << "1. Odunc Sirasina Ogrenci Ekle (Queue - Enqueue)\n";
        std::cout << "2. Siradaki Ogrenciye Kitap Ver ve Cikar (Queue - Dequeue)\n";
        std::cout << "3. Bekleyen Ogrenci Kuyrugunu Listele (FIFO)\n";
        std::cout << "4. Islem Gecmisi Yigini Goruntule (Stack - LIFO)\n";
        std::cout << "5. En Son Yapilan Islemi Gor (Stack - Peek/Top)\n";
        std::cout << "6. Son Islemi Geri Al / Yigindan Cikar (Stack - Pop/Undo)\n";
        std::cout << "7. Yigina Manuel Islem Aciklamasi Ekle (Stack - Push)\n";
        std::cout << "0. Ana Menuye Don\n";
        int secim = tamSayiOku("Alt Seciminiz: ");
        switch (secim) {
            case 1: siraEkleIslemi(gecmis, kuyruk, kitaplar); break;
            case 2: siradakiniCikarIslemi(gecmis, kuyruk); break;
            case 3: kuyruk.listele(); break;
            case 4: gecmis.listele(); break;
            case 5: peekIslemi(gecmis); break;
            case 6: popIslemi(gecmis); break;
            case 7: manuelPushIslemi(gecmis); break;
            case 0: devam = false; break;
            default:
                std::cout << "[HATA] Gecersiz secim! Lutfen menudeki numaralardan birini giriniz.\n";
        }
    }
}

void modul2Demo(IslemYigini& gecmis, OduncKuyrugu& kuyruk) {
    std::cout << "\n===== MODUL 2 DEMO =====\n";
    kuyruk.listele();
    siradakiniCikarIslemi(gecmis, kuyruk);
    kuyruk.listele();
    gecmis.listele();
    peekIslemi(gecmis);
    popIslemi(gecmis);
    peekIslemi(gecmis);
}

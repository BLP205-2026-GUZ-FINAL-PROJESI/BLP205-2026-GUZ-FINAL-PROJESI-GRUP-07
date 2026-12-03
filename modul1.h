#ifndef MODUL1_H
#define MODUL1_H

// ============================================================
// MODUL 1 - Bagli Listeler ve Dosya Islemleri (1. Ogrenci)
//  - Cift yonlu dogrusal bagli liste : kitap katalogu
//  - Tek yonlu dairesel bagli liste  : duyuru panosu
//  - Dosyaya yazma / dosyadan okuma  : kitaplar.txt
// ============================================================

#include <string>

class IslemYigini;  // Modul 2'de tanimlidir (ileri bildirim)

// Tek bir kitap kaydi
struct Kitap {
    int id;
    std::string ad;
    std::string yazar;
    int sayfa;
};

// Cift yonlu listenin dugumu: hem next hem prev baglantisi vardir
struct KitapDugumu {
    Kitap veri;
    KitapDugumu* next;
    KitapDugumu* prev;
};

// Cift yonlu dogrusal bagli liste
class KitapListesi {
private:
    KitapDugumu* bas;  // ilk dugum (head)
    KitapDugumu* son;  // son dugum (tail)
    int adet;

    KitapDugumu* idIleDugumBul(int id) const;

public:
    KitapListesi();
    ~KitapListesi();
    KitapListesi(const KitapListesi&) = delete;             // kopyalama yasak (cift delete olmasin)
    KitapListesi& operator=(const KitapListesi&) = delete;

    bool bosMu() const;
    int kitapSayisi() const;
    bool idVarMi(int id) const;
    bool kitapBul(int id, Kitap& sonuc) const;

    bool basaEkle(const Kitap& k);                 // ID tekrar ediyorsa false
    bool sonaEkle(const Kitap& k);                 // ID tekrar ediyorsa false
    bool arayaEkle(int hedefId, const Kitap& k);   // hedefId'li kitabin ONCESINE ekler
    bool idIleSil(int id);                         // bulunamazsa false

    void ileriListele() const;                     // next ile bastan sona
    void geriListele() const;                      // prev ile sondan basa
    void analizYap(int sayfaEsigi) const;          // toplam, ortalama, min, max, esik ustu

    bool dosyayaYaz(const std::string& dosyaAdi) const;
    int diziyeAktar(Kitap dizi[], int kapasite) const;  // Modul 3 icin

    int temizle();                                 // tum dugumleri delete eder, silinen sayisini doner
};

// Tek yonlu dairesel listenin dugumu: son dugumun next'i ilk dugumu gosterir
struct DuyuruDugumu {
    int no;
    std::string metin;
    DuyuruDugumu* next;
};

// Tek yonlu dairesel bagli liste
class DuyuruListesi {
private:
    DuyuruDugumu* bas;
    DuyuruDugumu* son;
    int adet;
    int sonNo;

public:
    DuyuruListesi();
    ~DuyuruListesi();
    DuyuruListesi(const DuyuruListesi&) = delete;
    DuyuruListesi& operator=(const DuyuruListesi&) = delete;

    bool bosMu() const;
    void duyuruEkle(const std::string& metin);
    void tamTurYazdir() const;   // baslangic dugumune donene kadar bir tam tur
    int temizle();
};

// Tablo yazdirma yardimcilari (Modul 3 de kullanir)
void kitapBaslikYaz();
void kitapSatirYaz(const Kitap& k);

// Dosyayi yeniden acip satirlari okur ve ekranda gosterir
bool dosyadanOkuVeGoster(const std::string& dosyaAdi);

// Program basinda ornek veri yukler
void modul1OrnekVeriYukle(KitapListesi& kitaplar, DuyuruListesi& duyurular);

// Modul 1 alt menusu (gecmis: islem kayitlari icin Modul 2'deki yigin)
void modul1Menu(KitapListesi& kitaplar, DuyuruListesi& duyurular, IslemYigini& gecmis);

// Hizli demo: modulun fonksiyonlarini sirayla calistirir
void modul1Demo(KitapListesi& kitaplar, DuyuruListesi& duyurular);

#endif

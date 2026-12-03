#ifndef MODUL2_H
#define MODUL2_H

// ============================================================
// MODUL 2 - Yigin (Stack) ve Kuyruk (Queue) (2. Ogrenci)
//  - Bagli liste tabanli yigin : islem gecmisi (LIFO)
//  - Bagli liste tabanli kuyruk: odunc kitap bekleyen ogrenciler (FIFO)
// ============================================================

#include <string>
#include "modul1.h"

// ---------------- Yigin (Stack) ----------------

struct YiginDugumu {
    std::string aciklama;
    YiginDugumu* alt;  // bir alttaki dugum
};

class IslemYigini {
private:
    YiginDugumu* ust;  // yiginin tepesi (top)
    int adet;

public:
    IslemYigini();
    ~IslemYigini();
    IslemYigini(const IslemYigini&) = delete;
    IslemYigini& operator=(const IslemYigini&) = delete;

    bool bosMu() const;
    int boyut() const;
    void push(const std::string& aciklama);       // tepeye ekle
    bool pop(std::string& cikan);                 // tepeyi cikar, yigin bossa false
    bool peek(std::string& ustteki) const;        // tepeyi goster (cikarmaz), bossa false
    void listele() const;                         // tepeden tabana (LIFO)
    int temizle();                                // tum dugumleri delete eder
};

// ---------------- Kuyruk (Queue) ----------------

struct OgrenciKaydi {
    std::string ogrenciNo;
    std::string adSoyad;
    int kitapId;
    std::string kitapAdi;
};

struct KuyrukDugumu {
    OgrenciKaydi veri;
    KuyrukDugumu* next;
};

class OduncKuyrugu {
private:
    KuyrukDugumu* bas;  // front: hizmet alacak ilk ogrenci
    KuyrukDugumu* son;  // rear : en son siraya giren
    int adet;

public:
    OduncKuyrugu();
    ~OduncKuyrugu();
    OduncKuyrugu(const OduncKuyrugu&) = delete;
    OduncKuyrugu& operator=(const OduncKuyrugu&) = delete;

    bool bosMu() const;
    int boyut() const;
    void enqueue(const OgrenciKaydi& kayit);      // sona ekle
    bool dequeue(OgrenciKaydi& cikan);            // bastan cikar, kuyruk bossa false
    void listele() const;                         // FIFO sirasi
    int temizle();                                // tum dugumleri delete eder
};

// Program basinda ornek veri yukler
void modul2OrnekVeriYukle(IslemYigini& gecmis, OduncKuyrugu& kuyruk);

// Modul 2 alt menusu (kitaplar: kitap ID'sini katalogdan dogrulamak icin)
void modul2Menu(IslemYigini& gecmis, OduncKuyrugu& kuyruk, const KitapListesi& kitaplar);

// Hizli demo
void modul2Demo(IslemYigini& gecmis, OduncKuyrugu& kuyruk);

#endif

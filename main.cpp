// ============================================================
// main.cpp - Ana menu ve modullerin entegrasyonu
// DOGUS UNIVERSITESI MYO - BLP 205 VERI YAPILARI FINAL PROJESI
// KAMPUS KUTUPHANESI VE OGRENCI HIZMETLERI OTOMASYONU (C++)
//
// Derleme: g++ -std=c++11 main.cpp modul1.cpp modul2.cpp modul3.cpp modul4.cpp -o kutuphane
// ============================================================

#include <iostream>
#include "yardimci.h"
#include "modul1.h"
#include "modul2.h"
#include "modul3.h"
#include "modul4.h"

static void anaMenuYazdir() {
    std::cout << "\n";
    std::cout << std::string(70, '=') << "\n";
    std::cout << " DOGUS UNIVERSITESI MYO - BLP 205 VERI YAPILARI FINAL PROJESI\n";
    std::cout << " KAMPUS KUTUPHANESI VE OGRENCI HIZMETLERI OTOMASYONU (C++)\n";
    std::cout << std::string(70, '=') << "\n";
    std::cout << "[1] MODUL 1 (1. Ogrenci): Bagli Listeler (Cift Yonlu & Dairesel) ve Dosya\n";
    std::cout << "[2] MODUL 2 (2. Ogrenci): Yigin (Stack - Undo) ve Kuyruk (Queue - Sira)\n";
    std::cout << "[3] MODUL 3 (3. Ogrenci): Siralama ve Arama Algoritmalari\n";
    std::cout << "[4] MODUL 4 (4. Ogrenci): Graf (Graph - Matris, BFS, DFS, En Kisa Yol)\n";
    std::cout << "[5] HIZLI TAM DEMO: 4 Modulun Tum Fonksiyonlarini Sirayla Calistir\n";
    std::cout << "[0] Bellegi Temizle (delete) ve Cikis\n";
    std::cout << std::string(70, '-') << "\n";
}

int main() {
    // Tum veri yapilari burada olusturulur; modullere referansla verilir
    KitapListesi kitaplar;
    DuyuruListesi duyurular;
    IslemYigini gecmis;
    OduncKuyrugu kuyruk;
    KampusGrafi graf;

    modul1OrnekVeriYukle(kitaplar, duyurular);
    modul2OrnekVeriYukle(gecmis, kuyruk);
    modul4OrnekVeriYukle(graf);
    std::cout << "[OK] Tum moduller icin ornek veriler basariyla bellege yuklendi!\n";

    try {
        bool devam = true;
        while (devam) {
            anaMenuYazdir();
            int secim = tamSayiOku("Seciminiz: ");
            switch (secim) {
                case 1: modul1Menu(kitaplar, duyurular, gecmis); break;
                case 2: modul2Menu(gecmis, kuyruk, kitaplar); break;
                case 3: modul3Menu(kitaplar); break;
                case 4: modul4Menu(graf); break;
                case 5:
                    modul1Demo(kitaplar, duyurular);
                    modul2Demo(gecmis, kuyruk);
                    modul3Demo(kitaplar);
                    modul4Demo(graf);
                    std::cout << "\n[OK] Hizli demo tamamlandi.\n";
                    break;
                case 0: devam = false; break;
                default:
                    std::cout << "[HATA] Gecersiz secim! Lutfen menudeki numaralardan birini giriniz.\n";
            }
        }
    } catch (const GirdiBitti&) {
        std::cout << "\n[BILGI] Girdi sonlandi, program kapatiliyor.\n";
    }

    // Cikis: new ile ayrilan tum dugumler delete edilir
    std::cout << "\nBellek temizleniyor (delete)...\n";
    std::cout << "  Kitap dugumleri   : " << kitaplar.temizle() << " adet silindi\n";
    std::cout << "  Duyuru dugumleri  : " << duyurular.temizle() << " adet silindi\n";
    std::cout << "  Yigin dugumleri   : " << gecmis.temizle() << " adet silindi\n";
    std::cout << "  Kuyruk dugumleri  : " << kuyruk.temizle() << " adet silindi\n";
    std::cout << "Cikis yapiliyor. Iyi gunler!\n";
    return 0;
}

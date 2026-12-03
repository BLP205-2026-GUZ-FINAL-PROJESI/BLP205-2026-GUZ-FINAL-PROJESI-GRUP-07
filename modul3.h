#ifndef MODUL3_H
#define MODUL3_H

// ============================================================
// MODUL 3 - Siralama ve Arama Algoritmalari (3. Ogrenci)
//  - Bubble Sort  : sayfa sayisina gore (karsilastirma, takas)
//  - Insertion Sort: sayfa sayisina gore (karsilastirma, kaydirma)
//  - Quick Sort   : ID'ye gore (karsilastirma, takas)
//  - Binary Search: ID'ye gore sirali dizide arama (adim sayisi)
// ============================================================

#include "modul1.h"

// Siralama istatistigi: hareket = takas (Bubble, Quick) veya kaydirma (Insertion)
struct SiralamaIstatistik {
    long karsilastirma;
    long hareket;
};

SiralamaIstatistik bubbleSortSayfa(Kitap dizi[], int n);
SiralamaIstatistik insertionSortSayfa(Kitap dizi[], int n);
SiralamaIstatistik quickSortId(Kitap dizi[], int n);

// Bulursa dizideki indeksi, bulamazsa -1 doner. adimSayisi: yapilan adim adedi
int binarySearchId(const Kitap dizi[], int n, int arananId, long& adimSayisi);

// Modul 3 alt menusu (katalogu diziye aktarip uzerinde calisir)
void modul3Menu(const KitapListesi& kitaplar);

// Hizli demo
void modul3Demo(const KitapListesi& kitaplar);

#endif

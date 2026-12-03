#ifndef MODUL4_H
#define MODUL4_H

// ============================================================
// MODUL 4 - Graf ve Kampus Rota Analizi (4. Ogrenci)
//  - Komsuluk matrisi (iki boyutlu dizi), agirlik = yurume mesafesi (metre)
//  - BFS, DFS ve Dijkstra (en kisa rota)
// ============================================================

#include <string>

const int MAX_BINA = 10;           // en fazla bina sayisi
const int SONSUZ = 1000000000;     // "ulasilamaz" mesafe degeri

class KampusGrafi {
private:
    int binaSayisi;
    std::string binaAdlari[MAX_BINA];
    int komsuluk[MAX_BINA][MAX_BINA];  // 0 = dogrudan yol yok, >0 = mesafe (metre)

    void dfsYardimci(int dugum, bool ziyaret[], int& sira) const;

public:
    KampusGrafi();

    bool binaEkle(const std::string& ad);
    bool kenarEkle(int a, int b, int mesafe);   // cift yonlu (yonsuz graf), indeksler 0 tabanli
    int binaSayisiGetir() const;
    bool gecerliBina(int indeks) const;

    void binalariListele() const;
    void matrisYazdir() const;
    void bfs(int baslangic) const;
    void dfs(int baslangic) const;
    void enKisaYol(int baslangic, int hedef) const;   // Dijkstra
};

// Referans kampus modelini yukler (6 bina)
void modul4OrnekVeriYukle(KampusGrafi& graf);

// Modul 4 alt menusu
void modul4Menu(KampusGrafi& graf);

// Hizli demo
void modul4Demo(KampusGrafi& graf);

#endif

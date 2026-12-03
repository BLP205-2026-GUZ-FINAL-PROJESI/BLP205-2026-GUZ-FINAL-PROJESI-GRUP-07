// ============================================================
// modul4.cpp - MODUL 4: Graf ve Kampus Rota Analizi
// Graf iki boyutlu komsuluk matrisi ile tutulur.
// ============================================================

#include <iostream>
#include <iomanip>
#include "modul4.h"
#include "yardimci.h"

KampusGrafi::KampusGrafi() : binaSayisi(0) {
    for (int i = 0; i < MAX_BINA; i++) {
        for (int j = 0; j < MAX_BINA; j++) {
            komsuluk[i][j] = 0;
        }
    }
}

bool KampusGrafi::binaEkle(const std::string& ad) {
    if (binaSayisi >= MAX_BINA) {
        return false;
    }
    binaAdlari[binaSayisi] = ad;
    binaSayisi++;
    return true;
}

// Yonsuz graf: matrisin iki simetrik hucresine de mesafe yazilir
bool KampusGrafi::kenarEkle(int a, int b, int mesafe) {
    if (!gecerliBina(a) || !gecerliBina(b) || a == b || mesafe <= 0) {
        return false;
    }
    komsuluk[a][b] = mesafe;
    komsuluk[b][a] = mesafe;
    return true;
}

int KampusGrafi::binaSayisiGetir() const {
    return binaSayisi;
}

bool KampusGrafi::gecerliBina(int indeks) const {
    return indeks >= 0 && indeks < binaSayisi;
}

void KampusGrafi::binalariListele() const {
    std::cout << "\nKampus birimleri:\n";
    for (int i = 0; i < binaSayisi; i++) {
        std::cout << "  " << (i + 1) << " - " << binaAdlari[i] << "\n";
    }
}

// Komsuluk matrisini tablo halinde yazdirir
void KampusGrafi::matrisYazdir() const {
    std::cout << "\n--- Komsuluk Matrisi (deger: yurume mesafesi, metre; 0: dogrudan yol yok) ---\n\n";
    std::cout << std::right << std::setw(6) << " ";
    for (int j = 0; j < binaSayisi; j++) {
        std::cout << std::setw(6) << (j + 1);
    }
    std::cout << "\n";
    cizgiYaz(6 + 6 * binaSayisi);
    for (int i = 0; i < binaSayisi; i++) {
        std::cout << std::right << std::setw(4) << (i + 1) << " |";
        for (int j = 0; j < binaSayisi; j++) {
            std::cout << std::setw(6) << komsuluk[i][j];
        }
        std::cout << "\n";
    }
    binalariListele();
}

// BFS: kuyruk kullanir, once yakin komsular gezilir
void KampusGrafi::bfs(int baslangic) const {
    if (!gecerliBina(baslangic)) {
        std::cout << "[HATA] Gecersiz bina numarasi.\n";
        return;
    }
    bool ziyaret[MAX_BINA];
    for (int i = 0; i < MAX_BINA; i++) {
        ziyaret[i] = false;
    }
    int kuyruk[MAX_BINA];  // her dugum en fazla bir kez kuyruga girer
    int on = 0;
    int arka = 0;

    ziyaret[baslangic] = true;
    kuyruk[arka++] = baslangic;

    std::cout << "\n--- BFS (Genislik Oncelikli) - Baslangic: " << binaAdlari[baslangic] << " ---\n";
    int sira = 1;
    while (on < arka) {
        int u = kuyruk[on++];  // kuyruktan cikar
        std::cout << "  " << sira << ". " << binaAdlari[u] << " (bina " << (u + 1) << ")\n";
        sira++;
        for (int v = 0; v < binaSayisi; v++) {
            if (komsuluk[u][v] > 0 && !ziyaret[v]) {
                ziyaret[v] = true;
                kuyruk[arka++] = v;
            }
        }
    }
    std::cout << "Ulasilan toplam bina: " << (sira - 1) << "\n";
}

// DFS: ozyinelemeli, bir yolu sonuna kadar izler
void KampusGrafi::dfsYardimci(int dugum, bool ziyaret[], int& sira) const {
    ziyaret[dugum] = true;
    std::cout << "  " << sira << ". " << binaAdlari[dugum] << " (bina " << (dugum + 1) << ")\n";
    sira++;
    for (int v = 0; v < binaSayisi; v++) {
        if (komsuluk[dugum][v] > 0 && !ziyaret[v]) {
            dfsYardimci(v, ziyaret, sira);
        }
    }
}

void KampusGrafi::dfs(int baslangic) const {
    if (!gecerliBina(baslangic)) {
        std::cout << "[HATA] Gecersiz bina numarasi.\n";
        return;
    }
    bool ziyaret[MAX_BINA];
    for (int i = 0; i < MAX_BINA; i++) {
        ziyaret[i] = false;
    }
    std::cout << "\n--- DFS (Derinlik Oncelikli) - Baslangic: " << binaAdlari[baslangic] << " ---\n";
    int sira = 1;
    dfsYardimci(baslangic, ziyaret, sira);
    std::cout << "Ulasilan toplam bina: " << (sira - 1) << "\n";
}

// Dijkstra: baslangictan hedefe en kisa mesafe ve rota
void KampusGrafi::enKisaYol(int baslangic, int hedef) const {
    if (!gecerliBina(baslangic) || !gecerliBina(hedef)) {
        std::cout << "[HATA] Gecersiz bina numarasi.\n";
        return;
    }
    int mesafe[MAX_BINA];   // baslangictan bilinen en kisa mesafe
    int onceki[MAX_BINA];   // rotada bir onceki bina
    bool kesin[MAX_BINA];   // mesafesi kesinlesen binalar
    for (int i = 0; i < MAX_BINA; i++) {
        mesafe[i] = SONSUZ;
        onceki[i] = -1;
        kesin[i] = false;
    }
    mesafe[baslangic] = 0;

    for (int tur = 0; tur < binaSayisi; tur++) {
        // Kesinlesmemis binalar arasindan en yakin olani sec
        int u = -1;
        for (int i = 0; i < binaSayisi; i++) {
            if (!kesin[i] && mesafe[i] < SONSUZ && (u == -1 || mesafe[i] < mesafe[u])) {
                u = i;
            }
        }
        if (u == -1) {
            break;  // kalan binalara ulasilamiyor
        }
        kesin[u] = true;
        // Komsulari gevset (daha kisa yol varsa guncelle)
        for (int v = 0; v < binaSayisi; v++) {
            if (komsuluk[u][v] > 0 && !kesin[v] && mesafe[u] + komsuluk[u][v] < mesafe[v]) {
                mesafe[v] = mesafe[u] + komsuluk[u][v];
                onceki[v] = u;
            }
        }
    }

    std::cout << "\n--- Dijkstra: " << binaAdlari[baslangic] << " -> " << binaAdlari[hedef] << " ---\n";
    if (mesafe[hedef] == SONSUZ) {
        std::cout << "[UYARI] Bu iki birim arasinda yol bulunamadi.\n";
        return;
    }
    // Rotayi hedeften geriye dogru cikar, sonra ters yazdir
    int yol[MAX_BINA];
    int yolUzunluk = 0;
    for (int d = hedef; d != -1; d = onceki[d]) {
        yol[yolUzunluk++] = d;
    }
    std::cout << "En kisa mesafe: " << mesafe[hedef] << " metre\n";
    std::cout << "Izlenen rota:\n";
    for (int k = yolUzunluk - 1; k >= 0; k--) {
        std::cout << "  " << (yolUzunluk - k) << ") " << binaAdlari[yol[k]] << "\n";
        if (k > 0) {
            std::cout << "       |-- " << komsuluk[yol[k]][yol[k - 1]] << " m\n";
        }
    }
}

// ------------------------------------------------------------
// Ornek veri: referans kampus modeli (6 birim)
// ------------------------------------------------------------
void modul4OrnekVeriYukle(KampusGrafi& graf) {
    graf.binaEkle("Merkez Kutuphane");               // 1 (indeks 0)
    graf.binaEkle("MYO Bilgisayar Laboratuvari");    // 2
    graf.binaEkle("Muhendislik Binasi");             // 3
    graf.binaEkle("Ogrenci Isleri");                 // 4
    graf.binaEkle("Yemekhane ve Sosyal Alan");       // 5
    graf.binaEkle("Konferans Salonu");               // 6

    graf.kenarEkle(0, 1, 120);
    graf.kenarEkle(0, 2, 200);
    graf.kenarEkle(0, 3, 150);
    graf.kenarEkle(1, 2, 80);
    graf.kenarEkle(1, 4, 250);
    graf.kenarEkle(2, 3, 90);
    graf.kenarEkle(2, 5, 300);
    graf.kenarEkle(3, 4, 110);
    graf.kenarEkle(4, 5, 140);
}

// ------------------------------------------------------------
// Menu islemleri
// ------------------------------------------------------------

// Kullanicidan 1 tabanli bina numarasi alir; gecersizse -1 doner
static int binaSec(const KampusGrafi& graf, const std::string& mesaj) {
    int no = tamSayiOku(mesaj);
    if (no < 1 || no > graf.binaSayisiGetir()) {
        std::cout << "[HATA] Gecersiz bina numarasi! 1 ile " << graf.binaSayisiGetir() << " arasinda bir deger giriniz.\n";
        return -1;
    }
    return no - 1;
}

void modul4Menu(KampusGrafi& graf) {
    bool devam = true;
    while (devam) {
        std::cout << "\n--- [MODUL 4: GRAF (GRAPH) VERI YAPISI & KAMPUS ROTA ANALIZI] ---\n";
        std::cout << "1. Kampus Binalari Komsuluk Matrisini Goruntule (2B Dizi)\n";
        std::cout << "2. Graf BFS (Genislik Oncelikli Arama) Gezinmesi\n";
        std::cout << "3. Graf DFS (Derinlik Oncelikli Arama) Gezinmesi\n";
        std::cout << "4. Iki Kampus Binasi Arasi En Kisa Rota (Dijkstra Algoritmasi)\n";
        std::cout << "0. Ana Menuye Don\n";
        int secim = tamSayiOku("Alt Seciminiz: ");
        switch (secim) {
            case 1:
                graf.matrisYazdir();
                break;
            case 2:
            case 3: {
                graf.binalariListele();
                int bas = binaSec(graf, "Baslangic bina no: ");
                if (bas >= 0) {
                    if (secim == 2) graf.bfs(bas); else graf.dfs(bas);
                }
                break;
            }
            case 4: {
                graf.binalariListele();
                int bas = binaSec(graf, "Baslangic bina no: ");
                if (bas < 0) break;
                int hedef = binaSec(graf, "Hedef bina no: ");
                if (hedef < 0) break;
                graf.enKisaYol(bas, hedef);
                break;
            }
            case 0:
                devam = false;
                break;
            default:
                std::cout << "[HATA] Gecersiz secim! Lutfen menudeki numaralardan birini giriniz.\n";
        }
    }
}

void modul4Demo(KampusGrafi& graf) {
    std::cout << "\n===== MODUL 4 DEMO =====\n";
    graf.matrisYazdir();
    graf.bfs(0);
    graf.dfs(0);
    graf.enKisaYol(0, 5);
    graf.enKisaYol(1, 5);
}

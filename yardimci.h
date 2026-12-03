#ifndef YARDIMCI_H
#define YARDIMCI_H

// ============================================================
// yardimci.h - Tum moduller tarafindan kullanilan ortak fonksiyonlar
// Guvenli girdi okuma (cin hata durumuna dusmez), metin temizleme
// ============================================================

#include <iostream>
#include <string>
#include <sstream>

// Girdi akisi bittiginde (Ctrl+Z / Ctrl+D) firlatilir.
// main() icinde yakalanir ve bellek temizlenerek cikilir.
struct GirdiBitti {};

// Sayiyi metne cevirir (std::to_string eski derleyicilerde sorun cikarabildigi icin)
inline std::string sayiMetne(long deger) {
    std::ostringstream cikti;
    cikti << deger;
    return cikti.str();
}

// Cizgi cizer (menu ve tablo ayiraci)
inline void cizgiYaz(int uzunluk = 70) {
    std::cout << std::string(uzunluk, '-') << "\n";
}

inline bool bosluksalKarakterMi(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

// Metnin basindaki ve sonundaki bosluklari siler
inline std::string bosluklariKirp(const std::string& metin) {
    size_t bas = 0;
    size_t son = metin.size();
    while (bas < son && bosluksalKarakterMi(metin[bas])) {
        bas++;
    }
    while (son > bas && bosluksalKarakterMi(metin[son - 1])) {
        son--;
    }
    return metin.substr(bas, son - bas);
}

// Metin yalnizca rakamlardan olusuyor mu? (bos metin gecersiz)
inline bool sadeceRakamMi(const std::string& metin) {
    if (metin.empty()) {
        return false;
    }
    for (size_t i = 0; i < metin.size(); i++) {
        if (metin[i] < '0' || metin[i] > '9') {
            return false;
        }
    }
    return true;
}

// Metni tam sayiya cevirir. Gecersizse false doner. (en fazla 9 basamak)
inline bool tamSayiyaCevir(const std::string& metin, int& sonuc) {
    std::string s = bosluklariKirp(metin);
    if (s.empty()) {
        return false;
    }
    size_t i = 0;
    bool negatif = false;
    if (s[0] == '-' || s[0] == '+') {
        negatif = (s[0] == '-');
        i = 1;
    }
    if (i >= s.size() || s.size() - i > 9) {
        return false;
    }
    long deger = 0;
    for (; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
        deger = deger * 10 + (s[i] - '0');
    }
    sonuc = static_cast<int>(negatif ? -deger : deger);
    return true;
}

// Ekrana mesaj yazar ve bir satir okur. Girdi biterse GirdiBitti firlatir.
inline std::string satirOku(const std::string& mesaj) {
    std::string satir;
    std::cout << mesaj;
    if (!std::getline(std::cin, satir)) {
        throw GirdiBitti();
    }
    return satir;
}

// Gecerli bir tam sayi girilene kadar tekrar sorar
inline int tamSayiOku(const std::string& mesaj) {
    while (true) {
        std::string satir = satirOku(mesaj);
        int deger = 0;
        if (tamSayiyaCevir(satir, deger)) {
            return deger;
        }
        std::cout << "[HATA] Gecersiz giris! Lutfen bir tam sayi giriniz.\n";
    }
}

// Bos olmayan bir metin okur. Dosya ayiraci olan ';' karakteri ',' yapilir.
inline std::string metinOku(const std::string& mesaj) {
    while (true) {
        std::string s = bosluklariKirp(satirOku(mesaj));
        if (s.empty()) {
            std::cout << "[HATA] Bos giris kabul edilmez. Tekrar deneyiniz.\n";
            continue;
        }
        for (size_t i = 0; i < s.size(); i++) {
            if (s[i] == ';') {
                s[i] = ',';
            }
        }
        return s;
    }
}

#endif

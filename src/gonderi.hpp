#pragma once
#include "durum.hpp"
#include "gozlemci.hpp"
#include "ucret.hpp"
#include <algorithm>
#include <functional>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace kargo {

struct Bilgiler {
    std::string gonderici, alici, adres, icerik;
    int kg = 0;
};

class Gonderi {
    friend class GonderiBuilder;
    int numara;
    Bilgiler bilgi;
    int ucret;
    std::unique_ptr<Durum> durum = std::make_unique<Hazirlandi>();
    std::vector<std::reference_wrapper<Gozlemci>> gozlemciler;

    Gonderi(int no, Bilgiler b, int tutar) : numara(no), bilgi(std::move(b)), ucret(tutar) {}
public:
    const Bilgiler& bilgiler() const { return bilgi; }
    int toplam() const { return ucret; }
    std::string durumAdi() const { return durum->ad(); }

    void aboneOl(Gozlemci& hedef) {
        for (Gozlemci& kayit : gozlemciler) if (&kayit == &hedef) return;
        gozlemciler.push_back(hedef);
        hedef.guncelle(numara, durum->ad());
    }
    void abonelikCikar(Gozlemci& hedef) {
        gozlemciler.erase(
            std::remove_if(gozlemciler.begin(), gozlemciler.end(),
                [&](const std::reference_wrapper<Gozlemci>& k) { return &k.get() == &hedef; }),
            gozlemciler.end());
    }
            // Durumu değiştiren metotlar, geri alma için önceki durumu döndürür.
    std::unique_ptr<Durum> ilerlet() { return durumDegistir(durum->sonraki()); }
    std::unique_ptr<Durum> iptalEt() { return durumDegistir(durum->iptal()); }
    void durumuGeriYukle(std::unique_ptr<Durum> onceki) {
        if (!onceki) throw std::invalid_argument("Geri yüklenecek durum yok.");
        durumDegistir(std::move(onceki));
    }
private:
    std::unique_ptr<Durum> durumDegistir(std::unique_ptr<Durum> yeni) {
        std::swap(durum, yeni);
        for (Gozlemci& hedef : gozlemciler) hedef.guncelle(numara, durum->ad());
        return yeni;
    }
};

// BUILDER: bilgileri toplar, doğrular ve gönderiyi oluşturur.
class GonderiBuilder {
    Bilgiler bilgi;
public:
    GonderiBuilder& gonderici(std::string ad) { bilgi.gonderici = std::move(ad); return *this; }
    GonderiBuilder& alici(std::string ad) { bilgi.alici = std::move(ad); return *this; }
    GonderiBuilder& adres(std::string yer) { bilgi.adres = std::move(yer); return *this; }
    GonderiBuilder& paket(std::string icerik, int kg) {
        bilgi.icerik = std::move(icerik);
        bilgi.kg = kg;
        return *this;
    }
    Gonderi olustur(int no, const Ucret& ucret) const {
        for (const auto* alan : {&bilgi.gonderici, &bilgi.alici, &bilgi.adres, &bilgi.icerik})
            if (alan->find_first_not_of(" \t\r\n") == std::string::npos)
                throw std::invalid_argument("Gönderici, alıcı, adres ve içerik zorunludur.");
        if (bilgi.kg < 1 || bilgi.kg > 1000)
            throw std::invalid_argument("Ağırlık 1 ile 1000 kg arasında olmalıdır.");
        return Gonderi(no, bilgi, ucret.tutar(bilgi.kg));
    }
};

}

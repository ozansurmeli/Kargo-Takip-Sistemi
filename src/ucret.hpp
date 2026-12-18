#pragma once
#include <memory>
#include <stdexcept>
#include <utility>

namespace kargo {

// STRATEGY: teslimat ücretinin nasıl hesaplanacağını belirler.
struct TeslimatStratejisi {
    virtual int hesapla(int kg) const = 0;
    virtual ~TeslimatStratejisi() = default;
};
struct Standart : TeslimatStratejisi {
    int hesapla(int kg) const override { return 40 + 10 * kg; }
};
struct Ekspres : TeslimatStratejisi {
    int hesapla(int kg) const override { return 70 + 15 * kg; }
};

// DECORATOR: ücretin üstüne ek hizmet bedeli koyar.
struct Ucret {
    virtual int tutar(int kg) const = 0;
    virtual ~Ucret() = default;
};

// Temel ücret, hesabı seçilen stratejiye bırakır.
class TeslimatUcreti : public Ucret {
    std::unique_ptr<TeslimatStratejisi> strateji;
public:
    explicit TeslimatUcreti(std::unique_ptr<TeslimatStratejisi> s) : strateji(std::move(s)) {
        if (!strateji) throw std::invalid_argument("Teslimat stratejisi gerekli.");
    }
    int tutar(int kg) const override { return strateji->hesapla(kg); }
};

class EkHizmet : public Ucret {
protected:
    std::unique_ptr<Ucret> temel;
public:
    explicit EkHizmet(std::unique_ptr<Ucret> u) : temel(std::move(u)) {
        if (!temel) throw std::invalid_argument("Temel ücret gerekli.");
    }
};
struct Sigorta : EkHizmet {
    using EkHizmet::EkHizmet;
    int tutar(int kg) const override { return temel->tutar(kg) + 25; }
};
struct HediyePaketi : EkHizmet {
    using EkHizmet::EkHizmet;
    int tutar(int kg) const override { return temel->tutar(kg) + 15; }
};

inline std::unique_ptr<Ucret> ucretOlustur(bool ekspres, bool sigorta, bool hediye) {
    std::unique_ptr<TeslimatStratejisi> strateji;
    if (ekspres) strateji = std::make_unique<Ekspres>();
    else strateji = std::make_unique<Standart>();

    std::unique_ptr<Ucret> ucret = std::make_unique<TeslimatUcreti>(std::move(strateji));
    if (sigorta) ucret = std::make_unique<Sigorta>(std::move(ucret));
    if (hediye) ucret = std::make_unique<HediyePaketi>(std::move(ucret));
    return ucret;
}

}

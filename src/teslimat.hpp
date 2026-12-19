#pragma once
#include "ucret.hpp"
#include <memory>
#include <utility>

namespace kargo {

// FACTORY METHOD: hangi stratejinin üretileceğine alt sınıf karar verir.
class TeslimatFabrikasi {
public:
    virtual std::unique_ptr<TeslimatStratejisi> stratejiUret() const = 0;
    virtual ~TeslimatFabrikasi() = default;

    std::unique_ptr<Ucret> ucretOlustur(bool sigorta, bool hediye) const {
        std::unique_ptr<Ucret> ucret = std::make_unique<TeslimatUcreti>(stratejiUret());
        if (sigorta) ucret = std::make_unique<Sigorta>(std::move(ucret));
        if (hediye) ucret = std::make_unique<HediyePaketi>(std::move(ucret));
        return ucret;
    }
};

struct StandartFabrikasi : TeslimatFabrikasi {
    std::unique_ptr<TeslimatStratejisi> stratejiUret() const override {
        return std::make_unique<Standart>();
    }
};

struct EkspresFabrikasi : TeslimatFabrikasi {
    std::unique_ptr<TeslimatStratejisi> stratejiUret() const override {
        return std::make_unique<Ekspres>();
    }
};
struct AyniGunFabrikasi : TeslimatFabrikasi {
    std::unique_ptr<TeslimatStratejisi> stratejiUret() const override {
        return std::make_unique<AyniGun>();
    }
};

}

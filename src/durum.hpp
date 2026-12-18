#pragma once
#include <memory>
#include <stdexcept>
#include <string>

namespace kargo {

// STATE: her durum, kendinden sonra hangi duruma geçileceğini bilir.
struct Durum {
    virtual std::string ad() const = 0;
    virtual std::unique_ptr<Durum> sonraki() const = 0;
    virtual ~Durum() = default;
};
struct TeslimEdildi : Durum {
    std::string ad() const override { return "Teslim edildi"; }
    std::unique_ptr<Durum> sonraki() const override {
        throw std::logic_error("Gönderi zaten teslim edildi.");
    }
};
struct Dagitimda : Durum {
    std::string ad() const override { return "Dağıtımda"; }
    std::unique_ptr<Durum> sonraki() const override { return std::make_unique<TeslimEdildi>(); }
};
struct Yolda : Durum {
    std::string ad() const override { return "Yolda"; }
    std::unique_ptr<Durum> sonraki() const override { return std::make_unique<Dagitimda>(); }
};
struct Hazirlandi : Durum {
    std::string ad() const override { return "Hazırlandı"; }
    std::unique_ptr<Durum> sonraki() const override { return std::make_unique<Yolda>(); }
};

}

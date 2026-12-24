#pragma once
#include <memory>
#include <stdexcept>
#include <string>

namespace kargo {

// STATE: her durum, kendinden sonra hangi duruma geçileceğini bilir.
struct Durum {
    virtual std::string ad() const = 0;
    virtual std::unique_ptr<Durum> sonraki() const = 0;
    virtual std::unique_ptr<Durum> iptal() const;
    virtual ~Durum() = default;
};
struct IptalEdildi : Durum {
    std::string ad() const override { return "İptal edildi"; }
    std::unique_ptr<Durum> sonraki() const override {
        throw std::logic_error("İptal edilen gönderi ilerletilemez.");
    }
    std::unique_ptr<Durum> iptal() const override {
        throw std::logic_error("Gönderi zaten iptal edildi.");
    }
};
// Aksi belirtilmedikçe her durumdan iptale geçilebilir.
inline std::unique_ptr<Durum> Durum::iptal() const { return std::make_unique<IptalEdildi>(); }

struct TeslimEdildi : Durum {
    std::string ad() const override { return "Teslim edildi"; }
    std::unique_ptr<Durum> sonraki() const override {
        throw std::logic_error("Gönderi zaten teslim edildi.");
    }
    std::unique_ptr<Durum> iptal() const override {
        throw std::logic_error("Teslim edilen gönderi iptal edilemez.");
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

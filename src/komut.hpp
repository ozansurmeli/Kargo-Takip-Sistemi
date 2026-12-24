#pragma once
#include "gonderi.hpp"
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace kargo {

// COMMAND: bir isteği saklanabilir ve geri alınabilir bir nesneye dönüştürür.
struct Komut {
    virtual void calistir() = 0;
    virtual void geriAl() = 0;
    virtual ~Komut() = default;
};

// Durum değiştiren komutların ortak geri alma davranışı.
class DurumKomutu : public Komut {
protected:
    Gonderi& gonderi;
    std::unique_ptr<Durum> onceki;
public:
    explicit DurumKomutu(Gonderi& g) : gonderi(g) {}
    void geriAl() override {
        if (!onceki) throw std::logic_error("Komut henüz çalıştırılmadı.");
        gonderi.durumuGeriYukle(std::move(onceki));
    }
};
struct IlerletKomutu : DurumKomutu {
    using DurumKomutu::DurumKomutu;
    void calistir() override { onceki = gonderi.ilerlet(); }
};
struct IptalKomutu : DurumKomutu {
    using DurumKomutu::DurumKomutu;
    void calistir() override { onceki = gonderi.iptalEt(); }
};

// Başarıyla çalışan komutları saklar ve sonuncusunu geri alır.
class KomutGecmisi {
    std::vector<std::unique_ptr<Komut>> komutlar;
public:
    void calistir(std::unique_ptr<Komut> komut) {
        if (!komut) throw std::invalid_argument("Komut gerekli.");
        komut->calistir();
        komutlar.push_back(std::move(komut));
    }
    void geriAl() {
        if (komutlar.empty()) throw std::logic_error("Geri alınacak işlem yok.");
        komutlar.back()->geriAl();
        komutlar.pop_back();
    }
};

}

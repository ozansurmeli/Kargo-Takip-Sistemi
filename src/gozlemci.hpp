#pragma once
#include <map>
#include <string>
#include <vector>

namespace kargo {

// OBSERVER: gönderinin durum değişikliklerini dinler.
struct Gozlemci {
    virtual void guncelle(int no, const std::string& durum) = 0;
    virtual ~Gozlemci() = default;
};
struct TakipEkrani : Gozlemci {
    std::map<int, std::string> sonDurum;
    void guncelle(int no, const std::string& durum) override { sonDurum[no] = durum; }
};
struct BildirimKaydi : Gozlemci {
    std::map<int, std::vector<std::string>> gecmis;
    void guncelle(int no, const std::string& durum) override { gecmis[no].push_back(durum); }
};

}

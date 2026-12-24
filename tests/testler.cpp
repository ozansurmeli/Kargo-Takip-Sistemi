#include "../src/gonderi.hpp"
#include "../src/komut.hpp"
#include "../src/teslimat.hpp"
#include <iostream>

using namespace kargo;

int basarisiz = 0;

void kontrol(bool kosul, const char* ad) {
    std::cout << (kosul ? "[GECTI] " : "[KALDI] ") << ad << "\n";
    if (!kosul) ++basarisiz;
}

template <class F>
bool hataVerir(F islem) {
    try { islem(); } catch (const std::logic_error&) { return true; }
    return false;
}

Gonderi ornek(const std::string& alici = "Ayse", int kg = 5) {
    GonderiBuilder b;
    b.gonderici("Ali").alici(alici).adres("Izmir").paket("Kitap", kg);
    return b.olustur(1001, *StandartFabrikasi().ucretOlustur(false, false));
}

int main() {
    kontrol(StandartFabrikasi().ucretOlustur(false, false)->tutar(5) == 90, "Factory: standart ucret");
    kontrol(EkspresFabrikasi().ucretOlustur(false, false)->tutar(5) == 145, "Factory: ekspres ucret");
    kontrol(AyniGunFabrikasi().ucretOlustur(false, false)->tutar(5) == 220, "Factory: ayni gun ucret");
    kontrol(EkspresFabrikasi().ucretOlustur(true, true)->tutar(5) == 185, "Decorator: ek hizmetler");

    kontrol(hataVerir([] { ornek(""); }), "Builder: bos alici reddedilir");
    kontrol(hataVerir([] { ornek("Ayse", 0); }), "Builder: gecersiz agirlik reddedilir");

    auto g = ornek();
    BildirimKaydi kayit;
    TakipEkrani ekran;
    g.aboneOl(kayit);
    g.aboneOl(kayit);
    g.aboneOl(ekran);
    kontrol(kayit.gecmis.at(1001).size() == 1, "Observer: tekrar abonelik engellenir");

    g.ilerlet();
    kontrol(g.durumAdi() == Yolda().ad(), "State: hazirlandi -> yolda");
    kontrol(ekran.sonDurum.at(1001) == Yolda().ad(), "Observer: ekran guncellenir");

    g.abonelikCikar(ekran);
    g.ilerlet();
    kontrol(ekran.sonDurum.at(1001) == Yolda().ad(), "Observer: abonelikten cikilir");

    g.ilerlet();
    kontrol(g.durumAdi() == TeslimEdildi().ad(), "State: teslim edildi");
    kontrol(hataVerir([&] { g.ilerlet(); }), "State: teslimden sonra ilerlemez");

        kontrol(hataVerir([&] { g.iptalEt(); }), "State: teslim edilen iptal edilemez");

    auto k = ornek();
    TakipEkrani komutEkrani;
    k.aboneOl(komutEkrani);
    KomutGecmisi gecmis;
    kontrol(hataVerir([&] { gecmis.geriAl(); }), "Command: bos gecmis geri alinamaz");

    gecmis.calistir(std::make_unique<IlerletKomutu>(k));
    kontrol(k.durumAdi() == Yolda().ad(), "Command: ilerletme calisir");

    gecmis.calistir(std::make_unique<IptalKomutu>(k));
    kontrol(k.durumAdi() == IptalEdildi().ad(), "Command: iptal calisir");
    kontrol(hataVerir([&] { gecmis.calistir(std::make_unique<IlerletKomutu>(k)); }),
            "State: iptal edilen ilerlemez");

    gecmis.geriAl();
    kontrol(k.durumAdi() == Yolda().ad(), "Command: iptal geri alinir");
    gecmis.geriAl();
    kontrol(k.durumAdi() == Hazirlandi().ad(), "Command: ilerletme geri alinir");
    kontrol(komutEkrani.sonDurum.at(1001) == Hazirlandi().ad(), "Observer: geri alma bildirilir");

    return basarisiz == 0 ? 0 : 1;
}

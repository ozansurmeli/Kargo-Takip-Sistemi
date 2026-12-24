# Kargo Takip Sistemi

C++17 ile yazılmış, konsolda çalışan kargo takip uygulaması.

## Amaç
Gönderi oluşturmak, ücretini hesaplamak ve durumunu takip
numarasıyla izlemek. Proje, tasarım kalıplarını gerçek bir
senaryoda uygulamayı hedefler.

## Özellikler
- Standart, ekspres ve aynı gün teslimat
- İsteğe bağlı sigorta ve hediye paketi
- Takip numarasıyla sorgulama ve bildirim geçmişi
- Teslim edilmemiş gönderiyi iptal etme
- Son ilerletme veya iptal işlemini geri alma

## Tasarım Kalıpları
| Kalıp | Dosya | Sınıflar | Kullanım nedeni |
|---|---|---|---|
| Builder | `gonderi.hpp` | `GonderiBuilder` | Zorunlu alanları doğrulamak |
| Strategy  | `ucret.hpp`    | `Standart`, `Ekspres`, `AyniGun`                   | Ücret hesabını çalışma zamanında seçmek |
| Decorator | `ucret.hpp` | `Sigorta`, `HediyePaketi` | Ek hizmetleri ücrete eklemek |
| Observer | `gozlemci.hpp` | `TakipEkrani`, `BildirimKaydi` | Durum değişikliklerini bildirmek |
| State | `durum.hpp` | `Hazirlandi`, `Yolda`, `Dagitimda`, `TeslimEdildi`, `IptalEdildi` | Durum geçişlerini yönetmek |
| Command | `komut.hpp` | `IlerletKomutu`, `IptalKomutu`, `KomutGecmisi` | İşlemleri saklamak ve geri almak |
| Factory Method | `teslimat.hpp` | `StandartFabrikasi`, `EkspresFabrikasi`, `AyniGunFabrikasi` | Teslimat stratejisini üretmek |

## Akış
```mermaid
flowchart LR
    A[Bilgi girişi] --> B[Tarife seçimi]
    B --> C[Ek hizmetler]
    C --> D[GonderiBuilder]
    D --> E[Gonderi]
    E --> F[TakipEkrani]
    E --> G[BildirimKaydi]
```

## Derleme
```bash
cmake -S . -B build
cmake --build build
```

## Testler

Otomatik testler `tests/testler.cpp` dosyasındadır:

```
ctest --test-dir build -C Debug --output-on-failure
```

Elle izlenecek senaryolar `TEST.txt` dosyasındadır.


## Sınırlar
- Kayıtlar yalnızca program açıkken tutulur.
- Ağırlık 1-1000 kg arasında tam sayı olmalıdır.


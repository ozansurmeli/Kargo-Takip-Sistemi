# Kargo Takip Sistemi

C++17 ile yazılmış, konsolda çalışan kargo takip uygulaması.

## Amaç
Gönderi oluşturmak, ücretini hesaplamak ve durumunu takip
numarasıyla izlemek. Proje, tasarım kalıplarını gerçek bir
senaryoda uygulamayı hedefler.

## Özellikler
- Standart ve ekspres teslimat
- İsteğe bağlı sigorta ve hediye paketi
- Takip numarasıyla sorgulama ve bildirim geçmişi

## Tasarım Kalıpları
| Kalıp | Sınıflar | Kullanım nedeni |
|---|---|---|
| Builder | `GonderiBuilder` | Zorunlu alanları doğrulayarak gönderi kurmak |
| Strategy | `Standart`, `Ekspres` | Ücret hesabını çalışma zamanında seçmek |
| Decorator | `Sigorta`, `HediyePaketi` | Ek hizmetleri ücrete eklemek |
| Observer | `TakipEkrani`, `BildirimKaydi` | Durum değişikliklerini bildirmek |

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

## Sınırlar
- Kayıtlar yalnızca program açıkken tutulur.
- Ağırlık 1-1000 kg arasında tam sayı olmalıdır.

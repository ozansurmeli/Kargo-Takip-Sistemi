# Kargo Takip Sistemi: Factory ve Command Genişletmesi

GitHub: https://github.com/ozansurmeli/Kargo-Takip-Sistemi

Projede Builder, Strategy, Decorator, Observer ve State kalıpları bulunuyor. Bu genişletmede **Factory** (Factory Method) ve **Command** kalıplarını ekleyeceğim.

## Eklenecek özellikler

- **Aynı gün teslimat:** Standart ve ekspresin yanına üçüncü bir teslimat türü gelecek.
- **Gönderi iptali:** Teslim edilmemiş bir gönderi iptal edilebilecek.
- **Son işlemi geri alma:** Yanlışlıkla yapılan durum ilerletme veya iptal işlemi geri alınabilecek.

## Factory: teslimat türünü oluşturma

Şu anda `ucretOlustur` fonksiyonu teslimat türünü `if/else` ile seçiyor; her yeni tür bu fonksiyonun değişmesini gerektiriyor. Soyut `TeslimatFabrikasi` sınıfı bir üretim metodu tanımlayacak, her teslimat türünün fabrikası kendi ücret stratejisini üretecek. Böylece aynı gün teslimat, mevcut ücret sınıflarına dokunmadan eklenecek.

## Command: işlemleri nesneye dönüştürme

Şu anda menü, gönderinin `ilerlet()` metodunu doğrudan çağırıyor ve işlem geri alınamıyor. `Komut` arayüzü `calistir()` ve `geriAl()` metotlarını tanımlayacak; `IlerletKomutu` ve `IptalKomutu` bunları uygulayacak. `KomutGecmisi` çalışan komutları saklayacak ve sonuncusunu geri alacak.

## Benzer kalıplardan farkı

| Seçilen | Karıştırılabilen | Ayrım |
| --- | --- | --- |
| Factory | Builder | Builder tek bir gönderiyi adım adım kurar; Factory hangi sınıfın üretileceğini belirler. |
| Factory | Abstract Factory | Abstract Factory ilişkili ürün aileleri üretir; burada tek ürün türü var: teslimat stratejisi. |
| Factory | Strategy | Strategy ücreti hesaplar; Factory o stratejiyi oluşturur. |
| Command | Strategy | Strategy aynı işin farklı yöntemleridir; Command bir isteği saklanabilir ve geri alınabilir yapar. |
| Command | Observer | Observer olmuş bir değişikliği duyurur; Command değişikliği başlatır. |
| Command | State | State hangi geçişin geçerli olduğunu bilir; Command bu geçişi ister ve kaydeder. |

## Diğer iki kalıbı neden seçmedim?

**Singleton:** Projede tek örnek olması zorunlu bir nesne yok; genel erişim testleri birbirine bağımlı hale getirirdi. **Adapter:** Arayüzü uyumsuz bir dış servis veya kütüphane kullanılmıyor.

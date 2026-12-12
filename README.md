# Malzeme Laboratuvarı Isıl Deney Simülasyonu

**Bursa Teknik Üniversitesi — Bilgisayar Mühendisliği**  
**Algoritmalar ve Programlama Proje Ödevi (2026–2027 Güz Dönemi)**

Bu proje, bir malzeme mühendisinin laboratuvarda sekiz farklı malzeme üzerinde dokuz farklı ısıl deneyi yürütmesini taklit eden, yalnızca standart C dili kullanılarak geliştirilmiş konsol tabanlı bir simülasyon uygulamasıdır.

## Özellikler

- **Mühendis ve Tutanak Yönetimi:** Program açılışında mühendis adı ve laboratuvar sicil numarası alınır; tüm deney çıktıları düzenli hizalanmış **"DENEY TUTANAĞI"** başlığı altında sunulur.
- **8 Farklı Malzeme:** Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum ve Cam için oda sıcaklığı fiziksel sabitleri (`c`, `ρ`, `α`, `k`) paralel dizilerde tutulur (`struct` kullanılmaz).
- **9 Isıl Deney:**
  1. Isı Miktarı Deneyi ($Q = m \cdot c \cdot \Delta T$)
  2. Sıcaklık Değişimi Deneyi ($\Delta T = \frac{Q}{m \cdot c}$)
  3. Kütle Ölçüm Deneyi ($m = \rho \cdot V$)
  4. Isı Sığası Deneyi ($C = \rho \cdot V \cdot c$)
  5. Boyca Uzama Deneyi ($\Delta L = L_0 \cdot \alpha \cdot \Delta T$, $L = L_0 + \Delta L$)
  6. Hacimce Genleşme Deneyi ($\Delta V = V_0 \cdot (3\alpha) \cdot \Delta T$)
  7. Isı İletimi Deneyi ($P = \frac{k \cdot A \cdot (T_1 - T_2)}{d}$)
  8. Isıtıcı Süresi Deneyi ($t = \frac{m \cdot c \cdot \Delta T}{P}$)
  9. Isıl Denge (Kalorimetre) Deneyi ($T_{\text{son}} = \frac{m_1 c T_1 + m_2 c_{\text{su}} T_2}{m_1 c + m_2 c_{\text{su}}}$)
- **Teknik Kurallara Tam Uyum:**
  - Tüm dizi erişimleri yalnızca pointer aritmetiği (`*(dizi + i)`) ile yapılır.
  - Her deneyde 8 elemanlı sonuç dizisi `malloc` ile dinamik olarak ayrılır, `NULL` kontrolü yapılır ve işlem sonunda `free` ile serbest bırakılır.
  - En yüksek ve en düşük sonucu veren malzemeler tek bir ortak `enBuyukEnKucuk` fonksiyonu ile işaretli karşılaştırma yapılarak bulunur.
  - Negatif olamayacak büyüklükler (kütle, uzunluk, alan, hacim, kalınlık, güç) `if` veya `abs`/`fabs` kullanılmadan yalnızca ternary operatörü (`?:`) ile mutlak değere çevrilir.
  - Sıfıra bölme, geçersiz menü seçimi ve ısıtıcı için negatif $\Delta T$ gibi hatalı girişlerde program çökmez; kullanıcı uyarılıp değer yeniden istenir.

## Derleme ve Çalıştırma

### GCC (Linux / macOS / MinGW Windows)

```bash
gcc -Wall -Wextra -Wpedantic -std=c11 main.c -o simulasyon
```

Çalıştırmak için:

- **Linux / macOS:**
  ```bash
  ./simulasyon
  ```
- **Windows (PowerShell):**
  ```powershell
  [Console]::OutputEncoding = [System.Text.Encoding]::UTF8
  .\simulasyon.exe
  ```

## Proje Yapısı

```text
isil-deney-simulasyonu/
├── main.c      # Tüm simülasyon kaynak kodu
└── README.md   # Proje tanıtım ve kullanım kılavuzu
```

## Örnek Çıktı

```text
================ DENEY TUTANAĞI ================
Mühendis : Ad Soyad
Sicil No : 12345
Deney 1  : Isı Miktarı Deneyi
Girdiler : m = 1.00 kg, ΔT = 10.00 °C
------------------------------------------------
Alüminyum : Q =      9000.00 J
Bakır     : Q =      3850.00 J
Demir     : Q =      4500.00 J
Gümüş     : Q =      2350.00 J
Altın     : Q =      1290.00 J
Kurşun    : Q =      1280.00 J
Titanyum  : Q =      5230.00 J
Cam       : Q =      8400.00 J
------------------------------------------------
En yüksek : Alüminyum (9000.00 J)
En düşük  : Kurşun (1280.00 J)
================================================
Yorum    : ΔT pozitif olduğundan cisim ısı aldı.
```

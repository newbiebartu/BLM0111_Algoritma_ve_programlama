# Isıl Deney Laboratuvarı Simülasyonu

Bir malzeme mühendisinin laboratuvarda **sekiz farklı malzeme** üzerinde **dokuz ısıl deney** yapmasını taklit eden, konsol tabanlı bir C programı.

> Bursa Teknik Üniversitesi · Bilgisayar Mühendisliği
> Algoritmalar ve Programlama Proje Ödevi · 2026-2027 Güz Dönemi

| Ad Soyad | Öğrenci No |
|---|---|
| Bartu Çağlayan | 25360859089 |

---

## İçindekiler

- [Özellikler](#özellikler)
- [Program akışı](#program-akışı)
- [Deneyler ve formüller](#deneyler-ve-formüller)
- [Malzeme verileri](#malzeme-verileri)
- [Ödev kurallarının uygulanışı](#ödev-kurallarının-uygulanışı)
- [Girdi doğrulama](#girdi-doğrulama)
- [Derleme ve çalıştırma](#derleme-ve-çalıştırma)
- [Örnek deney tutanağı](#örnek-deney-tutanağı)
- [Dosya yapısı](#dosya-yapısı)
- [Yapay zekâ kullanımı](#yapay-zekâ-kullanımı)

## Özellikler

- Mühendis adı ve sicil numarası alınır, her deney çıktısı bu bilgilerle bir **"deney tutanağı"** olarak sunulur.
- 9 deneyin her biri 8 malzeme için ayrı ayrı hesaplanır, sonuçlar malzeme malzeme alt alta yazdırılır.
- Her deneyin sonunda **en yüksek** ve **en düşük** sonucu veren malzeme ile sonucun **fiziksel yorumu** verilir.
- Tüm hesaplar SI birimleriyle yapılır; çok küçük değerler uygun alt birime çevrilir (ΔL → mm, ΔV → cm³).
- Türkçe karakterler (ü, ş, ğ, Δ, °) konsolda doğru görünür ve sütunlar bu harflere rağmen hizalı kalır.
- Hatalı girişler (harf, negatif değer, sıfıra bölme, menü dışı seçim) programı çökertmez; uyarı verilip değer yeniden istenir.
- Menüde `0` girildiğinde, oturumda yapılan deney sayısını gösteren bir özet yazdırılır.

## Program akışı

```mermaid
flowchart TD
    A[Program açılır] --> B[Mühendis adı ve sicil no alınır]
    B --> C[Deney menüsü yazdırılır]
    C --> D{Seçim}
    D -- "1-9" --> E[Deneyin girdileri alınır ve doğrulanır]
    E --> F["8 elemanlı sonuç dizisi malloc ile ayrılır"]
    F --> G[8 malzeme için hesaplanır]
    G --> H[Deney tutanağı + en yüksek / en düşük + yorum]
    H --> I[free ile bellek serbest bırakılır]
    I --> C
    D -- "menü dışı" --> J[Uyarı] --> C
    D -- "0" --> K[Oturum özeti] --> L[Program sonlanır]
```

## Deneyler ve formüller

| # | Deney | Girdiler | Formül | Çıktı | Özel kural |
|---|---|---|---|---|---|
| 1 | Isı Miktarı | m, ΔT | Q = m·c·ΔT | Q (J) | ΔT < 0 → "cisim ısı verdi" |
| 2 | Sıcaklık Değişimi | Q, m | ΔT = Q / (m·c) | ΔT (°C) | m = 0 → yeniden iste |
| 3 | Kütle Ölçüm | V | m = ρ·V | m (kg) | — |
| 4 | Isı Sığası | V | C = ρ·V·c | C (J/K) | Önce kütle bulunur |
| 5 | Boyca Uzama | L₀, ΔT | ΔL = L₀·α·ΔT, L = L₀ + ΔL | ΔL (mm), L (m) | L 6 ondalık basamak |
| 6 | Hacimce Genleşme | V₀, ΔT | ΔV = V₀·(3α)·ΔT | ΔV (cm³) | Katsayı 3α |
| 7 | Isı İletimi | A, d, T₁, T₂ | P = k·A·(T₁ − T₂) / d | P (W) | d = 0 → yeniden iste |
| 8 | Isıtıcı Süresi | m, ΔT, P | t = m·c·ΔT / P | t (s, dk:sn) | P = 0 veya ΔT < 0 → yeniden iste |
| 9 | Isıl Denge (Kalorimetre) | m₁, T₁, m₂, T₂ | T_son = (m₁·c·T₁ + m₂·c_su·T₂) / (m₁·c + m₂·c_su) | T_son (°C) | m₁ = m₂ = 0 → yeniden iste |

Suyun özgül ısısı `C_SU = 4186 J/kg·K` olarak `#define` ile tanımlıdır.

## Malzeme verileri

| İndis | Malzeme | c (J/kg·K) | ρ (kg/m³) | α (1/K) | k (W/m·K) |
|---|---|---|---|---|---|
| 0 | Alüminyum | 900 | 2700 | 23 × 10⁻⁶ | 237 |
| 1 | Bakır | 385 | 8960 | 17 × 10⁻⁶ | 401 |
| 2 | Demir | 450 | 7870 | 12 × 10⁻⁶ | 80 |
| 3 | Gümüş | 235 | 10490 | 19 × 10⁻⁶ | 429 |
| 4 | Altın | 129 | 19300 | 14 × 10⁻⁶ | 318 |
| 5 | Kurşun | 128 | 11340 | 29 × 10⁻⁶ | 35 |
| 6 | Titanyum | 523 | 4510 | 8.6 × 10⁻⁶ | 22 |
| 7 | Cam | 840 | 2500 | 9 × 10⁻⁶ | 1.0 |

## Ödev kurallarının uygulanışı

| Kural | Koddaki karşılığı |
|---|---|
| `struct` kullanılmaz | Malzeme adı `const char *malzemeler[8]`, özellikler dört ayrı `double` dizide (paralel diziler) |
| Diziye yalnızca pointer aritmetiğiyle erişim | Her yerde `*(dizi + i)`; köşeli parantez yalnızca dizi tanımlarında |
| Her deney ayrı fonksiyon, veriler pointer ile | `deneyN_...()` girdileri alır; `...Hesapla(const double *c, const double *m, ...)` hesaplar |
| Sonuç dizisi `malloc` + NULL kontrolü + `free` | Her deney fonksiyonunda; Deney 4'te iki dizi (kütle ve ısı sığası) ayrılır |
| Ortak en yüksek / en düşük fonksiyonu | `enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis)` |
| İşaretli karşılaştırma, eşitlikte küçük indis | Yalnızca `>` ve `<` ile güncellenir (−1280 > −9000) |
| Negatif büyüklük ternary ile mutlak değere | `mutlakDeger()` → `(x < 0) ? -x : x`; `if`, `abs`, `fabs` kullanılmaz |

## Girdi doğrulama

| Durum | Programın davranışı |
|---|---|
| Sayı yerine harf girilmesi | "Geçersiz giriş" uyarısı, yeniden sorulur |
| Ondalık için virgül (`2,5`) | Noktaya çevrilip kabul edilir |
| Negatif kütle, uzunluk, alan, hacim, kalınlık, güç | Ternary ile mutlak değeri alınır, kullanıcı bilgilendirilir |
| Sıfıra bölme (Deney 2'de m, 7'de d, 8'de P, 9'da m₁ = m₂ = 0) | Uyarı verilir, değer yeniden istenir |
| Deney 8'de negatif ΔT | "Isıtıcı soğutma yapamaz" uyarısı, yeniden istenir |
| Menü dışı seçim (örn. 12, −3) | Uyarı verilir, seçim yeniden istenir |

## Derleme ve çalıştırma

**GCC (MinGW, Linux, macOS):**

```bash
gcc -Wall -Wextra -std=c99 -o deney_simulasyonu deney_simulasyonu.c
./deney_simulasyonu
```

**Code::Blocks:** `File → Open` ile `deney_simulasyonu.c` dosyasını açın ve `F9` (Build and Run) tuşuna basın.

**Visual Studio (MSVC):** Kaynak dosya UTF-8 olduğundan `/utf-8` bayrağıyla derleyin: `cl /utf-8 deney_simulasyonu.c`

Windows'ta program konsolu kendiliğinden UTF-8'e alır (`SetConsoleOutputCP`), ayrıca `chcp` komutu gerekmez.

**Hızlı test:** Tüm deneyleri ve hatalı giriş durumlarını sırayla deneyen hazır girdi dosyasıyla:

```bash
./deney_simulasyonu < test/ornek_girdiler.txt
```

## Örnek deney tutanağı

Deney 1, m = 1 kg ve ΔT = 10 °C için:

```text
================== DENEY TUTANAĞI ==================
Mühendis   : Ad Soyad
Sicil No   : 12345
Deney 1    : Isı Miktarı Deneyi
Girdiler   : m = 1.00 kg, ΔT = 10.00 °C
----------------------------------------------------
Alüminyum  : Q = 9000.00 J
Bakır      : Q = 3850.00 J
Demir      : Q = 4500.00 J
Gümüş      : Q = 2350.00 J
Altın      : Q = 1290.00 J
Kurşun     : Q = 1280.00 J
Titanyum   : Q = 5230.00 J
Cam        : Q = 8400.00 J
----------------------------------------------------
En yüksek  : Alüminyum (9000.00 J)
En düşük   : Kurşun (1280.00 J)
Yorum      : ΔT > 0 olduğundan cisim ısı aldı (Q > 0).
             Özgül ısısı (c) büyük olan malzeme, aynı kütle ve ΔT için
             daha çok ısı alışverişi yapar.
```

## Dosya yapısı

```text
.
├── deney_simulasyonu.c      # programın tüm kaynak kodu
├── test/
│   └── ornek_girdiler.txt   # 9 deneyi ve hatalı girişleri deneyen hazır girdiler
├── README.md
└── .gitignore
```

## Yapay zekâ kullanımı

Ödev kuralları gereği belirtilmektedir: Bu projenin kaynak kodu ve README dosyası Anthropic'in **Claude** (Opus 5.5) yapay zekâ modeliyle, Claude Code uygulaması üzerinden yazılmıştır. Kod ayrıca Google'ın **Gemini** modeliyle gözden geçirilmiş ve önerdiği derleyici uyarısı düzeltmesi uygulanmıştır. Programı kendi bilgisayarımda çalıştırdım, deney değerlerini seçip girdim ve rapordaki ekran görüntülerinin alındığı oturumu kaydettim. Hangi işin yapay zekâ tarafından, hangisinin tarafımca yapıldığı raporun 1.3. bölümünde tablo hâlinde verilmiştir. Teslim edilen kodun içeriğinden sorumluyum.

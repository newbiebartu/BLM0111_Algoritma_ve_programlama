# Isıl Deney Laboratuvarı Simülasyonu

Bursa Teknik Üniversitesi Bilgisayar Mühendisliği Bölümü **Algoritmalar ve Programlama** dersi 2026-2027 Güz Dönemi proje ödevi.

- **Öğrenci:** Bartu Çağlayan
- **Öğrenci No:** 25360859089
- **Çalışma şekli:** Bireysel

## Proje Hakkında

Bu konsol programı, laboratuvarda **8 malzeme** (Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam) üzerinde **9 ısıl deney** yapılmasını simüle eder. Program önce mühendisin adını ve sicil numarasını alır, sonra deney menüsünü gösterir. Seçilen deneyin sonuçları 8 malzeme için alt alta bir "deney tutanağı" olarak yazdırılır ve en yüksek ile en düşük sonucu veren malzeme belirtilir. Menüde `0` girilince yapılan deney sayısı yazdırılıp program kapanır.

## Deney Listesi

1. Isı Miktarı Deneyi (`Q = m·c·ΔT`)
2. Sıcaklık Değişimi Deneyi (`ΔT = Q / (m·c)`)
3. Kütle Ölçüm Deneyi (`m = ρ·V`)
4. Isı Sığası Deneyi (`C = ρ·V·c`)
5. Boyca Uzama Deneyi (`ΔL = L₀·α·ΔT`, `L = L₀ + ΔL`)
6. Hacimce Genleşme Deneyi (`ΔV = V₀·3α·ΔT`)
7. Isı İletimi Deneyi (`P = k·A·(T₁ - T₂) / d`)
8. Isıtıcı Süresi Deneyi (`t = m·c·ΔT / P`)
9. Isıl Denge / Kalorimetre Deneyi (`T_son = (m₁·c·T₁ + m₂·c_su·T₂) / (m₁·c + m₂·c_su)`)

## Uygulanan Temel Kurallar

- Sadece standart C kütüphaneleri (`stdio.h`, `stdlib.h`) kullanıldı.
- `struct` kullanılmadı; malzeme bilgileri paralel dizilerde, suyun özgül ısısı `#define C_SU 4186.0` ile tutuldu.
- Dizi elemanlarına sadece pointer aritmetiğiyle (`*(dizi + i)`) erişildi.
- Her deneyde 8 elemanlı sonuç dizisi `malloc` ile ayrıldı, `NULL` kontrolü yapıldı, iş bitince `free` edildi.
- Negatif girilen kütle, uzunluk, alan, hacim, kalınlık ve güç, `if` veya `abs`/`fabs` olmadan ternary operatörle (`?:`) mutlak değere çevrildi.
- En yüksek ve en düşük malzeme ortak `enBuyukEnKucuk` fonksiyonuyla bulundu (işaretli karşılaştırma, eşitlikte küçük indis).
- Sıfıra bölme yapacak girişlerde (Deney 2'de m = 0, Deney 7'de d = 0, Deney 8'de P = 0, Deney 9'da m₁ = m₂ = 0) ve menü dışı seçimlerde uyarı verilip değer yeniden istenir.
- Sayı yerine harf ya da virgüllü sayı (`2,5`) girilirse uyarı verilir. Ondalık sayılar nokta ile yazılır (`2.5`).

## Derleme ve Çalıştırma

```bash
gcc -Wall -Wextra -std=c11 deney_simulasyonu.c -o deney_simulasyonu
./deney_simulasyonu
```

Bütün deneyleri ve uyarıları tek seferde denemek için (test dosyası bu depodadır):

```bash
./deney_simulasyonu < test/ornek_girdiler.txt
```

## Dosyalar

| Dosya | Açıklama |
|---|---|
| `deney_simulasyonu.c` | Programın kaynak kodu |
| `test/ornek_girdiler.txt` | 9 deneyi ve hatalı giriş örneklerini içeren test girdisi |

## Yapay Zekâ Kullanımı

Ödev kuralları gereği belirtilmektedir: Bu projenin kodu yapay zekâ araçlarıyla hazırlanmıştır. İstemlerime göre kodun sade sürümü Google **Gemini** ile yazıldı. Anthropic **Claude** ile ödev kurallarına göre kontrol edildi, çıktısı değişmeden sadeleştirildi ve test sırasında bulunan üç hata (virgüllü sayının yarım okunması, giriş bitince sonsuz döngü, Türkçe karakterli adın bozuk görünmesi) düzeltildi. Son değişiklikler (değişken adları, `#define`'ın kaldırılması gibi) benim kararlarımla yapıldı. Programı kendi bilgisayarımda derleyip çalıştırdım, deney değerlerini girdim ve rapordaki ekran görüntülerini aldım. Ayrıntılar raporun 1.2. bölümündedir.

# Malzeme Laboratuvarı Isıl Deney Simülasyonu

Bursa Teknik Üniversitesi, Bilgisayar Mühendisliği
**Algoritmalar ve Programlama** dersi proje ödevi (2026-2027 Güz Dönemi)

Bu program, bir malzeme mühendisinin laboratuvarda sekiz farklı malzeme üzerinde ısıl deneyler yapmasını taklit eden, **C dili** ile yazılmış konsol tabanlı bir simülasyondur. Kullanıcı bir deney seçer ve gerekli değerleri girer. Program hesabı sekiz malzemenin her biri için ayrı ayrı yapar, sonuçları bir "deney tutanağı" biçiminde yazdırır ve en yüksek ile en düşük sonucu veren malzemeyi belirtir.

---

## Grup Üyeleri

| Ad Soyad | Öğrenci No | Şube | Sorumlu Olduğu Kısımlar |
|---|---|---|---|
| Feyza Güreşen | 25360859088 | Şube-1 | Deney 2, 3, 5, 8 |
| Nihan Burdu | 26360859036 | Şube-2 | Deney 4, 6, 7, 9 ve menü |

Ortak yardımcı fonksiyonlar ve Deney 1 birlikte yazılmıştır.

---

## Deneyler

| No | Deney | Girdiler | Çıktı | Formül |
|---|---|---|---|---|
| 1 | Isı Miktarı | m, ΔT | Q (J) | Q = m·c·ΔT |
| 2 | Sıcaklık Değişimi | Q, m | ΔT (°C) | ΔT = Q / (m·c) |
| 3 | Kütle Ölçümü | V | m (kg) | m = ρ·V |
| 4 | Isı Sığası | V | C (J/K) | C = ρ·V·c |
| 5 | Boyca Uzama | L₀, ΔT | ΔL (mm), L (m) | ΔL = L₀·α·ΔT |
| 6 | Hacimce Genleşme | V₀, ΔT | ΔV (cm³) | ΔV = V₀·(3α)·ΔT |
| 7 | Isı İletimi | A, d, T₁, T₂ | P (W) | P = k·A·(T₁−T₂) / d |
| 8 | Isıtıcı Süresi | m, ΔT, P | t (s ve dk:sn) | t = m·c·ΔT / P |
| 9 | Isıl Denge (Kalorimetre) | m₁, T₁, m₂, T₂ | T_son (°C) | T_son = (m₁·c·T₁ + m₂·c_su·T₂) / (m₁·c + m₂·c_su) |

**Malzemeler:** Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam
Her malzeme için özgül ısı (c), özkütle (ρ), boyca uzama katsayısı (α) ve ısı iletkenliği (k) değerleri programda tanımlıdır. Suyun özgül ısısı `C_SU = 4186 J/kg·K` olarak sabit tanımlanmıştır.

> Konsol üst simge desteklemediği için program çıktılarında m², m³ ve cm³ birimleri `m^2`, `m^3` ve `cm^3` olarak yazılmıştır.

---

## Derleme ve Çalıştırma

Program tek bir kaynak dosyadan (`main.c`) oluşur ve yalnızca standart C kütüphanelerini (`stdio.h`, `stdlib.h`, `string.h`) kullanır.

**GCC ile (Windows / Linux / macOS):**

```bash
gcc main.c -o isil_deney
./isil_deney          # Windows'ta: isil_deney.exe
```

**Code::Blocks ile:**
1. `File → Open` ile `main.c` dosyasını açın.
2. `F9` (Build and run) ile derleyip çalıştırın.

---

## Kullanım

1. Program açılışta mühendis adını ve sicil numarasını sorar.
2. Deney menüsünden 1–9 arası bir deney seçilir.
3. Deneyin istediği değerler girilir.
4. Sekiz malzemenin sonuçları, en yüksek ve en düşük malzeme ile yorum ekrana yazdırılır.
5. Program menüye döner. `0` girildiğinde oturumda yapılan deney sayısını gösteren bir özet yazdırıp kapanır.

### Örnek çıktı (Deney 1, m = 1 kg, ΔT = 10 °C)

```
========== DENEY TUTANAGI ==========
Muhendis : Ad Soyad
Sicil No : 12345
Deney 1 : Isi Miktari (m = 1.00 kg, dT = 10.00 C)
------------------------------------
Aluminyum  : Q = 9000.00 J
Bakir      : Q = 3850.00 J
Demir      : Q = 4500.00 J
Gumus      : Q = 2350.00 J
Altin      : Q = 1290.00 J
Kursun     : Q = 1280.00 J
Titanyum   : Q = 5230.00 J
Cam        : Q = 8400.00 J
------------------------------------
En yuksek : Aluminyum (9000.00 J)
En dusuk  : Kursun (1280.00 J)
Yorum: Cisim isi aldi. Ozgul isisi buyuk olan daha cok isi alir.
```

---

## Girdi Doğrulama

| Durum | Programın davranışı |
|---|---|
| Sayı yerine harf girilmesi | Uyarı verir, yeniden sorar |
| Negatif kütle, uzunluk, alan, hacim, kalınlık, güç | Ternary operatör (`?:`) ile mutlak değere çevirir |
| Sıfıra bölme (Deney 2'de m = 0, Deney 7'de d = 0, Deney 8'de P = 0) | Uyarı verir, değeri yeniden ister |
| Deney 8'de negatif ΔT (ısıtıcı soğutma yapamaz) | Uyarı verir, değeri yeniden ister |
| Deney 9'da m₁ ve m₂'nin birlikte 0 girilmesi | Uyarı verir, iki kütleyi yeniden ister |
| Menü dışı seçim (örn. 12, −3) | Uyarı verir, menüyü yeniden gösterir |

---

## Yararlanılan Kaynaklar ve Alınan Yardım

- Ders notları ve proje ödevi dokümanı.

Yapay zekâ araçları (Claude, Antigravity) aşağıdaki konularda kullanılmıştır:

- Algoritmanın mantığı, program akışı ve hatalı giriş senaryoları üzerine fikir alışverişi.
- Pointer, dinamik bellek ve diğer istenen yapıların doğru kullanımının açıklanması.
- Algoritmanın koda dökülmesinde zorlanılan noktalarda yapay zekânın yazdığı kod örnekleri ve çözümlerden yararlanılması.
- Kodun derlenip test edilmesi, derleme ve mantık hatalarının tespiti ve düzeltilmesi.
- Projenin ödev kriterlerine uygunluğunun kontrolü.
- README metninin taslak olarak hazırlanması. (Tarafımızca düzenlendi, gerekli eklemeler ve açıklamalar yazıldı.)
- Deneylerin formül ve yorumlarında yapay zekadan yararlanıldı.

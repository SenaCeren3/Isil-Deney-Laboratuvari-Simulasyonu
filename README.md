# Isıl Deney Laboratuvarı Simülasyonu

Bursa Teknik Üniversitesi Bilgisayar Mühendisliği Bölümü **Algoritmalar ve Programlama** dersi proje ödevi kapsamında C programlama dili ile geliştirilmiş konsol tabanlı ısıl deney simülasyonudur.

## Proje Hakkında

Program, bir malzeme mühendisinin laboratuvar ortamında **8 farklı katı malzeme** (Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam) üzerinde gerçekleştirdiği **9 temel ısıl deneyi** SI birim sisteminde simüle eder ve her deney sonunda sonuçları deney tutanağı formatında raporlar.

### Desteklenen Deneyler
1. **Isı Miktarı Deneyi** (`Q = m · c · ΔT`)
2. **Sıcaklık Değişimi Deneyi** (`ΔT = Q / (m · c)`)
3. **Kütle Ölçüm Deneyi** (`m = ρ · V`)
4. **Isı Sığası Deneyi** (`C = ρ · V · c`)
5. **Boyca Uzama Deneyi** (`ΔL = L₀ · α · ΔT`)
6. **Hacimce Genleşme Deneyi** (`ΔV = V₀ · 3α · ΔT`)
7. **Isı İletimi Deneyi** (`P = k · A · (T₁ - T₂) / d`)
8. **Isıtıcı Süresi Deneyi** (`t = (m · c · ΔT) / P`)
9. **Isıl Denge (Kalorimetre) Deneyi** (`T_son = (m₁ · c · T₁ + m₂ · c_su · T₂) / (m₁ · c + m₂ · c_su)`)

## Teknik Özellikler
- **Bellek Yönetimi:** Her deneyde sonuç dizisi `malloc` ile dinamik olarak ayrılır ve işlem sonunda `free` ile serbest bırakılır.
- **İşaretçi Kullanımı:** Dizi erişimlerinin tamamı köşeli parantez yerine pointer aritmetiği (`*(dizi + i)`) ile gerçekleştirilir.
- **Girdi Doğrulama:** Negatif olamayacak büyüklükler ternary operatör (`?:`) ile mutlak değere çevrilir; sıfıra bölme ve hatalı karakter girişleri kontrol altına alınır.


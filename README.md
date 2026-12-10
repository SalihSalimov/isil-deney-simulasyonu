# Malzeme Laboratuvarı Isıl Deney Simülasyonu

Bursa Teknik Üniversitesi, Bilgisayar Mühendisliği
BLM0111 Algoritmalar ve Programlama dersi proje ödevi (2026-2027 Güz).

Bu program bir malzeme mühendisinin laboratuvarda yaptığı ısıl deneyleri taklit eder. Konsolda çalışır ve sadece C dili ile yazılmıştır. Kullanıcı bir deney seçer, gereken değerleri girer ve program hesabı 8 malzemenin hepsi için ayrı ayrı yapar. Sonunda en yüksek ve en düşük sonucu veren malzemeyi de yazar.

## Nasıl çalıştırılır?

Bilgisayarda bir C derleyicisi (gcc) olması yeterli.

```bash
gcc main.c -o lab
./lab
```

Windows'ta ikinci komut `lab.exe` olur.

## Program nasıl ilerler?

1. Mühendisin adı, soyadı ve laboratuvar sicil numarası sorulur.
2. Deney menüsü ekrana gelir ve bir seçim istenir.
3. Seçilen deney için gereken değerler girilir.
4. Hesap 8 malzeme için yapılır ve "deney tutanağı" olarak yazdırılır.
5. En yüksek ve en düşük sonucu veren malzeme yazılır.
6. Menüye geri dönülür. 0 girilince kaç deney yapıldığı yazılır ve program kapanır.

## Malzemeler

Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam

## Deneyler

| No | Deney | Girilen değerler | Formül | Sonuç |
|----|-------|------------------|--------|-------|
| 1 | Isı Miktarı | m, ΔT | Q = m · c · ΔT | J |
| 2 | Sıcaklık Değişimi | Q, m | ΔT = Q / (m · c) | °C |
| 3 | Kütle Ölçümü | V | m = ρ · V | kg |
| 4 | Isı Sığası | V | C = ρ · V · c | J/K |
| 5 | Boyca Uzama | L0, ΔT | ΔL = L0 · α · ΔT | mm ve m |
| 6 | Hacimce Genleşme | V0, ΔT | ΔV = V0 · 3α · ΔT | cm³ |
| 7 | Isı İletimi | A, d, T1, T2 | P = k · A · (T1 − T2) / d | W |
| 8 | Isıtıcı Süresi | m, ΔT, P | t = m · c · ΔT / P | s ve dk:sn |
| 9 | Isıl Denge | m1, T1, m2, T2 | Tson = (m1·c·T1 + m2·c_su·T2) / (m1·c + m2·c_su) | °C |

## Örnek çıktı

Deney 1, m = 1 kg ve ΔT = 10 °C için:

```
========== DENEY TUTANAGI ==========
Muhendis : Solikh Salimov
Sicil No : 12345
Deney 1  : Isi Miktari (m = 1.00 kg, dT = 10.00 C)
------------------------------------
Aluminyum : Q = 9000.00 J
Bakir     : Q = 3850.00 J
Demir     : Q = 4500.00 J
Gumus     : Q = 2350.00 J
Altin     : Q = 1290.00 J
Kursun    : Q = 1280.00 J
Titanyum  : Q = 5230.00 J
Cam       : Q = 8400.00 J
------------------------------------
En yuksek : Aluminyum (9000.00 J)
En dusuk  : Kursun (1280.00 J)
Yorum    : Q pozitif, cisim isi aldi (isindi).
           Ozgul isisi buyuk olan malzeme ayni sicaklik
           degisimi icin daha cok isi ister.
```

## Ödev kuralları ve kodda uygulandığı yerler

- **struct yok.** Malzeme bilgileri `main` içindeki 5 paralel dizide tutulur.
- **Pointer aritmetiği.** Köşeli parantez sadece dizi tanımlarında var. Elemanlara hep `*(dizi+i)` ile erişilir.
- **Her deney ayrı fonksiyon.** `deney1` ... `deney9`. Diziler ve girilen değerler fonksiyonlara pointer olarak gönderilir.
- **Dinamik bellek.** Her deneyde 8 elemanlı sonuç dizisi `malloc` ile ayrılır, `NULL` kontrolü yapılır ve sonuçlar yazıldıktan sonra `free` edilir.
- **Ortak karşılaştırma fonksiyonu.** En yüksek ve en düşük malzemeyi bütün deneylerde `enBuyukEnKucuk` bulur.
- **Negatif değerler.** Kütle, uzunluk, alan, hacim, kalınlık ve güç negatif girilirse ternary operatör (`?:`) ile pozitife çevrilir. Bu iş için `if`, `abs` ve `fabs` kullanılmadı.
- **Sıfıra bölme.** Deney 2'de m = 0, Deney 7'de d = 0, Deney 8'de P = 0 ve Deney 9'da m1 = m2 = 0 girilirse program çökmez, uyarı verip değeri yeniden ister.
- **Menü dışı seçim.** 12, -3 veya harf girilirse uyarı verilir ve seçim yeniden istenir.
- **Çıktı biçimi.** Sonuçlar 2 ondalık basamakla yazılır. Deney 5'teki son boy 6 basamakla yazılır.

## Bilinen eksikler

- Bir deneyin içinde sayı yerine harf girilirse bu değer 0 kabul edilir.
- Ad ve soyad tek kelime olarak okunur.
- Çıktılarda Türkçe karakter kullanılmadı (hizalama bozulmasın diye).

## Dosyalar

- `main.c` : programın tamamı
- `README.md` : bu dosya

## Hazırlayan

Solıkh Salımov

# TurkceDil v8 - Türkçe Programlama Dili

Türkçe anahtar kelimeler kullanan özgün bir programlama dili ve entegre geliştirme ortamı (IDE).

## Proje Bileşenleri

| Dosya | Açıklama |
|-------|----------|
| `ide_v2.py` | Python/Tkinter ile yazılmış IDE |
| `TurkceDilv8.cpp` | C++ ile yazılmış yorumlayıcı kaynak kodu |
| `TurkceDilv8.exe` | Derlenmiş yorumlayıcı (Windows x64) |
| `TurkceDil_v8.exe` | Tek tıkla çalışan paketlenmiş uygulama |

---

## Kurulum ve Çalıştırma

### Yöntem 1 — Hazır EXE (Tavsiye Edilen)
1. `TurkceDil_v8.exe` dosyasını indir
2. Çift tıkla, kurulum gerekmez

### Yöntem 2 — Python ile Çalıştır
1. Python 3.x kurulu olmalı
2. `TurkceDilv8.exe` ve `ide_v2.py` aynı klasörde olmalı
3. Terminalde çalıştır:
```
python ide_v2.py
```

---

## TurkceDil Söz Dizimi

```
// Bu bir yorumdur

tamsayi x = 10
metin ad = "Merhaba"

yazdir "Değer:"
yazdir x

eger x > 5
    yazdir "Büyük"
degilse
    yazdir "Küçük"
bitir

fdondur i = 0 ; i < 3 ; i = i + 1
    yazdir i
bitir

calistir
```

## Anahtar Kelimeler

| Kelime | Anlamı |
|--------|--------|
| `tamsayi` | int |
| `metin` | string |
| `yazdir` | print |
| `oku` | input |
| `eger` | if |
| `degilse` | else |
| `bitir` | end / } |
| `dongu` | while |
| `fdondur` | for |
| `yap / bitir dondur` | do-while |
| `calistir` | programı başlat |

---

## Geliştirici
**Tuğhan Halil Canbolat** — 244510126  
Kastamonu Üniversitesi, Bilgisayar Mühendisliği  
Nesne Yönelimli Programlama Projesi — 2026
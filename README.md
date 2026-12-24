# Kütüphane – C++ / Qt Widgets
Kitap ekleme, güncelleme, silme ve listeleme. Kayıtlar SQLite'ta tutulur.

## Çalıştırma
```
cmake -G "MinGW Makefiles" -B build && cmake --build build && .\build\kutuphane.exe
```

## İşlevsellik testi
| Test | Beklenen | Sonuç |
|---|---|---|
| Boş alanla Ekle | Uyarı çıkar | Başarılı |
| Kitap ekle | Tabloda görünür | Başarılı |
| Güncelle | Yeni değer görünür | Başarılı |
| Sil | Kayıt kalkar | Başarılı |
| Kapatıp aç | Kayıtlar durur | Başarılı |

## Ekran görüntüleri
![C++ arayüzü](ekran/cpp.png)

## Ekip üyeleri
- Alper Emre Cesur

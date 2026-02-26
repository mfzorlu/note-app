# 📒 Not Defteri — C & SQLite

Terminal tabanlı, SQLite destekli bir not tutma uygulaması. C diliyle yazılmıştır.

---

## 📁 Dosya Yapısı

```
project/
├── main.c          # Ana uygulama ve veritabanı fonksiyonları
└── more/
    └── func.c      # Yardımcı fonksiyonlar (get_datetime)
```

---

## ⚙️ Gereksinimler

- GCC
- SQLite3

### SQLite3 Kurulumu

```bash
# Debian / Ubuntu
sudo apt install libsqlite3-dev

# Arch Linux
sudo pacman -S sqlite

# macOS (Homebrew)
brew install sqlite
```

---

## 🔨 Derleme

```bash
gcc main.c -o notlar -lsqlite3
```

---

## 🚀 Kullanım

```bash
./notlar
```

Uygulama çalıştığında aşağıdaki menü açılır:

```
╔══════════════════════════════╗
║        NOT DEFTERİ           ║
║  26.02.2026 | 14:35          ║
╠══════════════════════════════╣
║  1. Not Ekle                 ║
║  2. Not Görüntüle (ID ile)   ║
║  3. Tüm Notları Görüntüle    ║
║  4. Not Sil                  ║
║  0. Çıkış                    ║
╚══════════════════════════════╝
Seçim: _
```

| Seçenek | İşlev |
|---------|-------|
| `1` | Yazar adı ve not girerek yeni kayıt ekler |
| `2` | ID numarasıyla tek bir kaydı getirir |
| `3` | Veritabanındaki tüm notları listeler |
| `4` | ID numarasıyla kaydı siler (onay ister) |
| `0` | Uygulamadan çıkış |

---

## 🗄️ Veritabanı

Uygulama ilk çalıştığında bulunduğu dizinde `notlar.db` adında bir SQLite dosyası oluşturur.

**Tablo yapısı:**

```sql
CREATE TABLE notlar (
    id    INTEGER PRIMARY KEY AUTOINCREMENT,
    yazar TEXT    NOT NULL,
    not_  TEXT    NOT NULL,
    tarih TEXT    DEFAULT (datetime('now','localtime'))
);
```

---

## 🔧 Fonksiyonlar

### `more/func.c`

| Fonksiyon | Açıklama |
|-----------|----------|
| `get_datetime(buffer, size)` | Anlık tarihi `GG.AA.YYYY \| SS:DD` formatında döndürür |

### `main.c`

| Fonksiyon | Açıklama |
|-----------|----------|
| `db_init(db_dosya)` | Tabloyu oluşturur, yoksa yaratır |
| `kayit_ekle(db, yazar, not_)` | Yeni kayıt ekler, yeni ID döner |
| `kayit_oku(db, id)` | ID'ye göre tek kayıt döner (`Kayit*`) |
| `kayit_hepsini_oku(db, &adet)` | Tüm kayıtları dizi olarak döner |
| `kayit_sil(db, id)` | ID'ye göre kayıt siler |

> `kayit_oku` ve `kayit_hepsini_oku` heap'te bellek ayırır — kullanım sonrası `free()` çağırılmalıdır.

---

## 📄 Lisans

MIT
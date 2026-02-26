/////////////////////////////////////////////////////////
//                     main.c
// SQL-based basic C note-taking application
// Author: M. Furkan Zorlu 
// mailto:mfzorlu14@gmail.com
/////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>
#include "./more/func.c"  // base functions

// ─── Veri Yapısı ─────────────────────────────────────────────────────────────

typedef struct {
    int  id;
    char yazar[128];
    char not_[512];
    char tarih[32];
} Kayit;

// ─── Prototip Bildirimleri ────────────────────────────────────────────────────

int    db_init           (const char *db_dosya);
int    kayit_ekle        (const char *db_dosya, const char *yazar, const char *not_);
Kayit* kayit_oku         (const char *db_dosya, int id);
Kayit* kayit_hepsini_oku (const char *db_dosya, int *adet);
int    kayit_sil         (const char *db_dosya, int id);

// ─── main ────────────────────────────────────────────────────────────────────

int main(void) {
    const char *DB = "notlar.db";
    char zaman[32];

    db_init(DB);

    int secim;

    while (1) {
        printf("\n╔══════════════════════════════╗\n");
        printf("║        NOT DEFTERİ           ║\n");
        printf("║  %s  ║\n", get_datetime(zaman, sizeof(zaman)));
        printf("╠══════════════════════════════╣\n");
        printf("║  1. Not Ekle                 ║\n");
        printf("║  2. Not Görüntüle (ID ile)   ║\n");
        printf("║  3. Tüm Notları Görüntüle    ║\n");
        printf("║  4. Not Sil                  ║\n");
        printf("║  0. Çıkış                    ║\n");
        printf("╚══════════════════════════════╝\n");
        printf("Seçim: ");
        scanf("%d", &secim);
        getchar(); // buffer temizle

        switch (secim) {

            case 1: {
                char yazar[128];
                char not_[512];

                printf("Yazar: ");
                fgets(yazar, sizeof(yazar), stdin);
                yazar[strcspn(yazar, "\n")] = '\0'; // \n temizle

                printf("Not  : ");
                fgets(not_, sizeof(not_), stdin);
                not_[strcspn(not_, "\n")] = '\0';

                int yeni_id = kayit_ekle(DB, yazar, not_);
                if (yeni_id != -1)
                    printf("✓ Kayıt eklendi (ID: %d)\n", yeni_id);
                else
                    printf("✗ Kayıt eklenemedi!\n");
                break;
            }

            case 2: {
                int id;
                printf("Görüntülenecek kayıt ID: ");
                scanf("%d", &id);
                getchar();

                Kayit *k = kayit_oku(DB, id);
                if (k) {
                    printf("\n┌─────────────────────────────\n");
                    printf("│ ID    : %d\n",   k->id);
                    printf("│ Yazar : %s\n",   k->yazar);
                    printf("│ Not   : %s\n",   k->not_);
                    printf("│ Tarih : %s\n",   k->tarih);
                    printf("└─────────────────────────────\n");
                    free(k);
                } else {
                    printf("✗ ID=%d bulunamadı.\n", id);
                }
                break;
            }

            case 3: {
                int adet = 0;
                Kayit *liste = kayit_hepsini_oku(DB, &adet);

                if (adet == 0) {
                    printf("Henüz kayıt yok.\n");
                } else {
                    printf("\n┌─────────────────────────────\n");
                    for (int i = 0; i < adet; i++) {
                        printf("│ [%d] %s  →  %s\n",
                            liste[i].id,
                            liste[i].yazar,
                            liste[i].not_);
                        printf("│      %s\n", liste[i].tarih);
                        if (i < adet - 1)
                            printf("├─────────────────────────────\n");
                    }
                    printf("└─────────────────────────────\n");
                    printf("Toplam: %d kayıt\n", adet);
                }
                free(liste);
                break;
            }

            case 4: {
                int id;
                printf("Silinecek kayıt ID: ");
                scanf("%d", &id);
                getchar();

                // Önce göster
                Kayit *k = kayit_oku(DB, id);
                if (!k) {
                    printf("✗ ID=%d bulunamadı.\n", id);
                    break;
                }
                printf("Silinecek → [%d] %s: %s\n", k->id, k->yazar, k->not_);
                free(k);

                printf("Emin misiniz? (e/h): ");
                char onay = getchar();
                getchar();

                if (onay == 'e' || onay == 'E') {
                    int sonuc = kayit_sil(DB, id);
                    printf(sonuc ? "✓ Kayıt silindi.\n" : "✗ Silinemedi!\n");
                } else {
                    printf("İptal edildi.\n");
                }
                break;
            }

            case 0:
                printf("Çıkılıyor...\n");
                return 0;

            default:
                printf("✗ Geçersiz seçim!\n");
                break;
        }
    }
}

// ─── db_init ─────────────────────────────────────────────────────────────────

int db_init(const char *db_dosya) {
    sqlite3 *db;
    char *hata = NULL;

    if (sqlite3_open(db_dosya, &db) != SQLITE_OK) {
        fprintf(stderr, "DB açılamadı: %s\n", sqlite3_errmsg(db));
        return -1;
    }

    const char *sql =
        "CREATE TABLE IF NOT EXISTS notlar ("
        "  id    INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  yazar TEXT    NOT NULL,"
        "  not_  TEXT    NOT NULL,"
        "  tarih TEXT    DEFAULT (datetime('now','localtime'))"
        ");";

    if (sqlite3_exec(db, sql, NULL, NULL, &hata) != SQLITE_OK) {
        fprintf(stderr, "Tablo oluşturulamadı: %s\n", hata);
        sqlite3_free(hata);
        sqlite3_close(db);
        return -1;
    }

    sqlite3_close(db);
    return 0;
}

// ─── kayit_ekle ──────────────────────────────────────────────────────────────

int kayit_ekle(const char *db_dosya, const char *yazar, const char *not_) {
    sqlite3      *db;
    sqlite3_stmt *stmt;

    if (sqlite3_open(db_dosya, &db) != SQLITE_OK) return -1;

    const char *sql = "INSERT INTO notlar (yazar, not_) VALUES (?, ?);";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return -1;
    }

    sqlite3_bind_text(stmt, 1, yazar, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, not_,  -1, SQLITE_STATIC);

    int sonuc   = sqlite3_step(stmt);
    int yeni_id = (sonuc == SQLITE_DONE) ? (int)sqlite3_last_insert_rowid(db) : -1;

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return yeni_id;
}

// ─── kayit_oku ───────────────────────────────────────────────────────────────

Kayit* kayit_oku(const char *db_dosya, int id) {
    sqlite3      *db;
    sqlite3_stmt *stmt;

    if (sqlite3_open(db_dosya, &db) != SQLITE_OK) return NULL;

    const char *sql =
        "SELECT id, yazar, not_, tarih FROM notlar WHERE id = ?;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return NULL;
    }

    sqlite3_bind_int(stmt, 1, id);

    Kayit *kayit = NULL;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        kayit = malloc(sizeof(Kayit));
        kayit->id = sqlite3_column_int(stmt, 0);
        strncpy(kayit->yazar, (const char*)sqlite3_column_text(stmt, 1), sizeof(kayit->yazar) - 1);
        strncpy(kayit->not_,  (const char*)sqlite3_column_text(stmt, 2), sizeof(kayit->not_)  - 1);
        strncpy(kayit->tarih, (const char*)sqlite3_column_text(stmt, 3), sizeof(kayit->tarih) - 1);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return kayit;
}

// ─── kayit_hepsini_oku ───────────────────────────────────────────────────────

Kayit* kayit_hepsini_oku(const char *db_dosya, int *adet) {
    sqlite3      *db;
    sqlite3_stmt *stmt;
    *adet = 0;

    if (sqlite3_open(db_dosya, &db) != SQLITE_OK) return NULL;

    const char *sql =
        "SELECT id, yazar, not_, tarih FROM notlar ORDER BY id;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return NULL;
    }

    int kapasite = 8;
    Kayit *liste = malloc(kapasite * sizeof(Kayit));

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (*adet >= kapasite) {
            kapasite *= 2;
            liste = realloc(liste, kapasite * sizeof(Kayit));
        }
        Kayit *k = &liste[*adet];
        k->id = sqlite3_column_int(stmt, 0);
        strncpy(k->yazar, (const char*)sqlite3_column_text(stmt, 1), sizeof(k->yazar) - 1);
        strncpy(k->not_,  (const char*)sqlite3_column_text(stmt, 2), sizeof(k->not_)  - 1);
        strncpy(k->tarih, (const char*)sqlite3_column_text(stmt, 3), sizeof(k->tarih) - 1);
        (*adet)++;
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return liste;
}

// ─── kayit_sil ───────────────────────────────────────────────────────────────

int kayit_sil(const char *db_dosya, int id) {
    sqlite3      *db;
    sqlite3_stmt *stmt;

    if (sqlite3_open(db_dosya, &db) != SQLITE_OK) return -1;

    const char *sql = "DELETE FROM notlar WHERE id = ?;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return -1;
    }

    sqlite3_bind_int(stmt, 1, id);
    sqlite3_step(stmt);

    int etkilenen = sqlite3_changes(db);

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return etkilenen;
}

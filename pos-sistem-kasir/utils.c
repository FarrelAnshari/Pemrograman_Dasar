/*
 * ============================================================================
 * POS SISTEM KASIR & INVENTORI - IMPLEMENTASI UTILITAS UMUM
 * ============================================================================
 */

#include "utils.h"
#include "pos_types.h"
#include <string.h>
#include <time.h>

void bersihkanBuffer(void) {
    int ch = 0;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void bacaString(char *tujuan, int ukuran) {
    size_t len = 0;
    if (ukuran <= 0 || tujuan == NULL) {
        return;
    }
    if (fgets(tujuan, ukuran, stdin) != NULL) {
        len = strlen(tujuan);
        if (len > 0 && tujuan[len - 1] == '\n') {
            tujuan[len - 1] = '\0';
        } else {
            bersihkanBuffer();
        }
    } else {
        tujuan[0] = '\0';
    }
}

int inputIntRange(const char *prompt, int minVal, int maxVal) {
    int nilai = minVal - 1;
    do {
        printf("%s", prompt);
        if (scanf("%d", &nilai) != 1) {
            bersihkanBuffer();
            printf("[Peringatan] Input harus berupa bilangan bulat.\n");
            nilai = minVal - 1;
            continue;
        }
        bersihkanBuffer();
        if (nilai < minVal || nilai > maxVal) {
            printf("[Peringatan] Nilai harus berada di antara %d dan %d.\n", minVal, maxVal);
        }
    } while (nilai < minVal || nilai > maxVal);

    return nilai;
}

double inputDoubleMin(const char *prompt, double minVal) {
    double nilai = minVal - 1.0;
    do {
        printf("%s", prompt);
        if (scanf("%lf", &nilai) != 1) {
            bersihkanBuffer();
            printf("[Peringatan] Input harus berupa angka.\n");
            nilai = minVal - 1.0;
            continue;
        }
        bersihkanBuffer();
        if (nilai < minVal) {
            printf("[Peringatan] Nilai minimal adalah %.2f.\n", minVal);
        }
    } while (nilai < minVal);

    return nilai;
}

/* Fungsi hash DJB2 untuk indeks SKU Hash Table dan hash password sederhana */
unsigned long hashDJB2(const char *str) {
    unsigned long hash = 5381UL;
    unsigned char c = 0;

    if (str == NULL) {
        return hash;
    }

    while (*str != '\0') {
        c = (unsigned char)(*str);
        hash = ((hash << 5) + hash) + (unsigned long)c;
        str++;
    }
    return hash;
}

void dapatkanWaktuSekarang(char *buffer, int ukuran) {
    time_t sekarang = time(NULL);
    struct tm *infoWaktu = localtime(&sekarang);

    if (buffer == NULL || ukuran <= 0) {
        return;
    }

    if (infoWaktu != NULL) {
        strftime(buffer, (size_t)ukuran, "%Y-%m-%d %H:%M:%S", infoWaktu);
    } else {
        strncpy(buffer, "1970-01-01 00:00:00", (size_t)(ukuran - 1));
        buffer[ukuran - 1] = '\0';
    }
}

const char *namaKategori(int kategori) {
    switch ((enum KategoriProduk)kategori) {
        case KAT_MAKANAN:
            return "Makanan";
        case KAT_MINUMAN:
            return "Minuman";
        case KAT_ELEKTRONIK:
            return "Elektronik";
        case KAT_ATK:
            return "ATK";
        default:
            return "Lainnya";
    }
}

const char *namaRole(int role) {
    switch ((enum UserRole)role) {
        case ROLE_ADMIN:
            return "ADMIN";
        case ROLE_KASIR:
            return "KASIR";
        default:
            return "UNKNOWN";
    }
}

/* Tulis field CSV sesuai RFC-4180 serta cegah CSV formula injection di Excel */
void tulisFieldCSV(FILE *fp, const char *teks) {
    int i = 0;
    if (fp == NULL || teks == NULL) {
        return;
    }

    fputc('"', fp);
    if (teks[0] == '=' || teks[0] == '+' || teks[0] == '-' || teks[0] == '@') {
        fputc('\'', fp);
    }
    for (i = 0; teks[i] != '\0'; i++) {
        if (teks[i] == '"') {
            fputc('"', fp);
        }
        fputc(teks[i], fp);
    }
    fputc('"', fp);
}

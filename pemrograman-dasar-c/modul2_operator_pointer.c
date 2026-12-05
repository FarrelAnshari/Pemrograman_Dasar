/*
 * ============================================================================
 * MODUL 2: CONSTANTS, OPERATORS, BOOLEANS, STRING, POINTER
 * Evolusi dari Modul 1
 * Tema   : Sistem Manajemen Akademik & Nilai Mahasiswa
 * Bahasa : C (C99/C11)
 * ============================================================================
 */

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

/* [Modul 2] Constants menggunakan #define untuk bobot penilaian */
#define BOBOT_TUGAS 0.20f
#define BOBOT_UTS   0.35f
#define BOBOT_UAS   0.45f

int main(void) {
    /* [Modul 2] Constants menggunakan keyword const */
    const float BATAS_LULUS     = 60.0f;
    const float BATAS_UAS_MIN   = 50.0f;
    const float BONUS_KEAKTIFAN = 2.0f;

    /* [Modul 1] Variabel data mahasiswa yang konsisten */
    char nama[50];
    char nim[20];
    int semester = 1;
    float nilaiTugas = 0.0f;
    float nilaiUTS = 0.0f;
    float nilaiUAS = 0.0f;
    float nilaiAkhir = 0.0f;

    /* [Modul 2] Variabel tambahan untuk operasi string, boolean, dan pointer */
    char namaSalinan[50];
    char labelIdentitas[100];
    bool isNimValid = false;
    bool isLulus = false;
    float *ptrNilai = &nilaiAkhir;
    size_t panjangNama = 0;
    size_t len = 0;
    int ch = 0;

    printf("============================================================\n");
    printf("   SISTEM MANAJEMEN AKADEMIK & NILAI MAHASISWA - MODUL 2    \n");
    printf("   Konsep: Constants, Operators, Booleans, String, Pointer  \n");
    printf("============================================================\n\n");

    printf("Masukkan Nama Mahasiswa : ");
    if (fgets(nama, sizeof(nama), stdin) != NULL) {
        len = strlen(nama);
        if (len > 0 && nama[len - 1] == '\n') {
            nama[len - 1] = '\0';
        } else {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }
    } else {
        nama[0] = '\0';
    }

    printf("Masukkan NIM            : ");
    if (fgets(nim, sizeof(nim), stdin) != NULL) {
        len = strlen(nim);
        if (len > 0 && nim[len - 1] == '\n') {
            nim[len - 1] = '\0';
        } else {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }
    } else {
        nim[0] = '\0';
    }

    /* [Modul 2] Validasi NIM tidak kosong menggunakan strcmp() */
    if (strcmp(nim, "") == 0) {
        isNimValid = false;
        printf("[Peringatan] NIM kosong! Disetel sementara ke 'BELUM_DIISI'.\n");
        strcpy(nim, "BELUM_DIISI");
    } else {
        isNimValid = true;
    }

    /* [Modul 2] Operasi string: strcpy(), strlen(), dan strcat() */
    strcpy(namaSalinan, nama);
    panjangNama = strlen(namaSalinan);

    strcpy(labelIdentitas, "MHS - ");
    strcat(labelIdentitas, namaSalinan);
    strcat(labelIdentitas, " (");
    strcat(labelIdentitas, nim);
    strcat(labelIdentitas, ")");

    printf("Masukkan Semester (1-14): ");
    if (scanf("%d", &semester) != 1) {
        semester = 1;
    }
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    printf("Masukkan Nilai Tugas (0-100): ");
    if (scanf("%f", &nilaiTugas) != 1) {
        nilaiTugas = 0.0f;
    }
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    printf("Masukkan Nilai UTS   (0-100): ");
    if (scanf("%f", &nilaiUTS) != 1) {
        nilaiUTS = 0.0f;
    }
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    printf("Masukkan Nilai UAS   (0-100): ");
    if (scanf("%f", &nilaiUAS) != 1) {
        nilaiUAS = 0.0f;
    }
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    /* [Modul 2] Operator aritmatika dengan konstanta bobot */
    nilaiAkhir = (nilaiTugas * BOBOT_TUGAS) + (nilaiUTS * BOBOT_UTS) + (nilaiUAS * BOBOT_UAS);

    /* [Modul 2] Boolean dan operator relasional/logika */
    isLulus = (nilaiAkhir >= BATAS_LULUS && nilaiUAS >= BATAS_UAS_MIN);

    printf("\n============================================================\n");
    printf("               PROFIL, STRING & EVALUASI POINTER            \n");
    printf("============================================================\n");
    printf("Label Identitas     : %s\n", labelIdentitas);
    printf("Nama Salinan        : %s (%lu karakter)\n", namaSalinan, (unsigned long)panjangNama);
    printf("NIM Valid           : %s\n", isNimValid ? "Ya" : "Tidak");
    printf("Semester            : %d\n", semester);
    printf("------------------------------------------------------------\n");
    printf("Nilai Awal (Akhir)  : %.2f\n", nilaiAkhir);
    printf("Status Kelulusan    : %s\n", isLulus ? "LULUS" : "TIDAK LULUS");
    printf("------------------------------------------------------------\n");

    /* [Modul 2] Pointer: akses nilai dan alamat memori */
    printf("Nilai via Pointer (*ptrNilai) : %.2f\n", *ptrNilai);
    printf("Alamat variabel &nilaiAkhir   : %p\n", (void *)&nilaiAkhir);
    printf("Alamat disimpan di ptrNilai   : %p\n", (void *)ptrNilai);

    /* [Modul 2] Simulasi bonus keaktifan (+2.0) via dereference pointer */
    if (*ptrNilai + BONUS_KEAKTIFAN <= 100.0f) {
        *ptrNilai += BONUS_KEAKTIFAN;
        printf("[Bonus] +%.2f poin keaktifan ditambahkan via pointer.\n", BONUS_KEAKTIFAN);
    } else if (*ptrNilai < 100.0f) {
        *ptrNilai = 100.0f;
        printf("[Bonus] Nilai disesuaikan maksimal menjadi 100.00 via pointer.\n");
    } else {
        printf("[Bonus] Nilai sudah maksimal (100.00), bonus tidak ditambahkan.\n");
    }

    /* Evaluasi ulang kelulusan setelah bonus keaktifan */
    isLulus = (nilaiAkhir >= BATAS_LULUS && nilaiUAS >= BATAS_UAS_MIN);

    printf("------------------------------------------------------------\n");
    printf("Nilai Akhir (Setelah Bonus)   : %.2f\n", nilaiAkhir);
    printf("Status Kelulusan Akhir        : %s\n", isLulus ? "LULUS" : "TIDAK LULUS");
    printf("============================================================\n");

    return 0;
}

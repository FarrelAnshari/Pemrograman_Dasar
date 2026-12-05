/*
 * ============================================================================
 * MODUL 1: SYNTAX, COMMENTS, VARIABLES, DATA TYPES, INPUT/OUTPUT
 * Tema   : Sistem Manajemen Akademik & Nilai Mahasiswa
 * Bahasa : C (C99/C11)
 * ============================================================================
 */

#include <stdio.h>
#include <string.h>

int main(void) {
    /* [Modul 1] Deklarasi variabel dengan tipe data char[], int, dan float */
    char nama[50];
    char nim[20];
    int semester = 1;
    float nilaiTugas = 0.0f;
    float nilaiUTS = 0.0f;
    float nilaiUAS = 0.0f;
    float nilaiAkhir = 0.0f;

    size_t panjang = 0;
    int ch = 0;

    /* [Modul 1] Output header pengenalan program menggunakan printf() */
    printf("============================================================\n");
    printf("   SISTEM MANAJEMEN AKADEMIK & NILAI MAHASISWA - MODUL 1    \n");
    printf("   Konsep: Syntax, Variables, Data Types & Basic I/O        \n");
    printf("============================================================\n\n");

    /* [Modul 1] Input string aman menggunakan fgets() + pembersihan newline */
    printf("Masukkan Nama Mahasiswa : ");
    if (fgets(nama, sizeof(nama), stdin) != NULL) {
        panjang = strlen(nama);
        if (panjang > 0 && nama[panjang - 1] == '\n') {
            nama[panjang - 1] = '\0';
        } else {
            /* Bersihkan sisa karakter jika input melebihi ukuran buffer */
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }
    } else {
        nama[0] = '\0';
    }

    printf("Masukkan NIM            : ");
    if (fgets(nim, sizeof(nim), stdin) != NULL) {
        panjang = strlen(nim);
        if (panjang > 0 && nim[panjang - 1] == '\n') {
            nim[panjang - 1] = '\0';
        } else {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }
    } else {
        nim[0] = '\0';
    }

    /* [Modul 1] Input angka dengan scanf() dan pembersihan input buffer */
    printf("Masukkan Semester (1-14): ");
    if (scanf("%d", &semester) != 1) {
        semester = 1;
        printf("[Info] Input semester tidak valid, menggunakan default: 1\n");
    }
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    printf("Masukkan Nilai Tugas (0-100): ");
    if (scanf("%f", &nilaiTugas) != 1) {
        nilaiTugas = 0.0f;
        printf("[Info] Input nilai tugas tidak valid, disetel ke 0.00\n");
    }
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    printf("Masukkan Nilai UTS   (0-100): ");
    if (scanf("%f", &nilaiUTS) != 1) {
        nilaiUTS = 0.0f;
        printf("[Info] Input nilai UTS tidak valid, disetel ke 0.00\n");
    }
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    printf("Masukkan Nilai UAS   (0-100): ");
    if (scanf("%f", &nilaiUAS) != 1) {
        nilaiUAS = 0.0f;
        printf("[Info] Input nilai UAS tidak valid, disetel ke 0.00\n");
    }
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    /* [Modul 1] Perhitungan Nilai Akhir dengan operator aritmatika */
    nilaiAkhir = (nilaiTugas * 0.20f) + (nilaiUTS * 0.35f) + (nilaiUAS * 0.45f);

    /* [Modul 1] Tampilkan ringkasan profil mahasiswa dan nilai akhir (%.2f) */
    printf("\n============================================================\n");
    printf("               RINGKASAN PROFIL & NILAI MAHASISWA           \n");
    printf("============================================================\n");
    printf("Nama Mahasiswa : %s\n", nama);
    printf("NIM            : %s\n", nim);
    printf("Semester       : %d\n", semester);
    printf("------------------------------------------------------------\n");
    printf("Nilai Tugas (20%%) : %.2f\n", nilaiTugas);
    printf("Nilai UTS   (35%%) : %.2f\n", nilaiUTS);
    printf("Nilai UAS   (45%%) : %.2f\n", nilaiUAS);
    printf("------------------------------------------------------------\n");
    printf("Nilai Akhir       : %.2f\n", nilaiAkhir);
    printf("============================================================\n");

    return 0;
}

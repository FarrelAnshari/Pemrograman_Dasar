/*
 * ============================================================================
 * MODUL 3: MEMORY ADDRESS, IF-ELSE, NESTED IF, SWITCH, ENUM
 * Evolusi dari Modul 2
 * Tema   : Sistem Manajemen Akademik & Nilai Mahasiswa
 * Bahasa : C (C99/C11)
 * ============================================================================
 */

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define BOBOT_TUGAS 0.20f
#define BOBOT_UTS   0.35f
#define BOBOT_UAS   0.45f

/* [Modul 3] Enum untuk pilihan Program Studi dan Status Beasiswa */
enum ProgramStudi {
    INFORMATIKA = 1,
    SISTEM_INFORMASI,
    TEKNIK_ELEKTRO
};

enum StatusBeasiswa {
    NON_BEASISWA = 0,
    BEASISWA_PRESTASI = 1
};

int main(void) {
    const float BATAS_LULUS     = 60.0f;
    const float BATAS_UAS_MIN   = 50.0f;
    const float BONUS_KEAKTIFAN = 2.0f;
    const float PERSEN_DISKON   = 0.10f;

    /* [Modul 1 & 2] Variabel data mahasiswa konsisten */
    char nama[50];
    char nim[20];
    char namaSalinan[50];
    char labelIdentitas[100];
    int semester = 1;
    float nilaiTugas = 0.0f;
    float nilaiUTS = 0.0f;
    float nilaiUAS = 0.0f;
    float nilaiAkhir = 0.0f;
    float *ptrNilai = &nilaiAkhir;
    bool isLulus = false;

    /* [Modul 3] Variabel untuk enum, kondisi, grade, dan pembayaran UKT */
    int pilihanProdi = 1;
    int pilihanBeasiswa = 0;
    enum ProgramStudi prodi = INFORMATIKA;
    enum StatusBeasiswa statusBeasiswa = NON_BEASISWA;
    char namaProdi[40];
    char grade = 'E';
    float uktDasar = 0.0f;
    float potonganUKT = 0.0f;
    float totalUKT = 0.0f;
    float pembayaranUKT = 0.0f;

    size_t len = 0;
    int ch = 0;

    printf("============================================================\n");
    printf("   SISTEM MANAJEMEN AKADEMIK & NILAI MAHASISWA - MODUL 3    \n");
    printf("   Konsep: Memory Address, If-Else, Nested If, Switch, Enum \n");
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

    if (strcmp(nim, "") == 0) {
        strcpy(nim, "BELUM_DIISI");
    }

    strcpy(namaSalinan, nama);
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

    /* [Modul 3] Pemilihan Program Studi berbasis Enum */
    printf("\nPilih Program Studi:\n");
    printf("  1. Teknik Informatika (UKT Dasar Rp 5.000.000)\n");
    printf("  2. Sistem Informasi   (UKT Dasar Rp 4.500.000)\n");
    printf("  3. Teknik Elektro     (UKT Dasar Rp 5.200.000)\n");
    printf("Pilihan Prodi (1-3): ");
    if (scanf("%d", &pilihanProdi) != 1) {
        pilihanProdi = INFORMATIKA;
    }
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
    prodi = (enum ProgramStudi)pilihanProdi;

    /* [Modul 3] Switch-case untuk menentukan nama prodi dan biaya UKT dasar */
    switch (prodi) {
        case INFORMATIKA:
            strcpy(namaProdi, "Teknik Informatika");
            uktDasar = 5000000.0f;
            break;
        case SISTEM_INFORMASI:
            strcpy(namaProdi, "Sistem Informasi");
            uktDasar = 4500000.0f;
            break;
        case TEKNIK_ELEKTRO:
            strcpy(namaProdi, "Teknik Elektro");
            uktDasar = 5200000.0f;
            break;
        default:
            strcpy(namaProdi, "Teknik Informatika (Default)");
            uktDasar = 5000000.0f;
            printf("[Info] Pilihan prodi tidak dikenal, disetel ke Teknik Informatika.\n");
            break;
    }

    printf("\nStatus Pengajuan Beasiswa Prestasi:\n");
    printf("  0. Non-Beasiswa\n");
    printf("  1. Beasiswa Prestasi\n");
    printf("Pilihan Status (0/1): ");
    if (scanf("%d", &pilihanBeasiswa) != 1) {
        pilihanBeasiswa = NON_BEASISWA;
    }
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
    statusBeasiswa = (pilihanBeasiswa == BEASISWA_PRESTASI) ? BEASISWA_PRESTASI : NON_BEASISWA;

    printf("\nMasukkan Nilai Tugas (0-100): ");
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

    /* Hitung nilai akhir + bonus pointer dari Modul 2 */
    nilaiAkhir = (nilaiTugas * BOBOT_TUGAS) + (nilaiUTS * BOBOT_UTS) + (nilaiUAS * BOBOT_UAS);
    if (*ptrNilai + BONUS_KEAKTIFAN <= 100.0f) {
        *ptrNilai += BONUS_KEAKTIFAN;
    } else if (*ptrNilai < 100.0f) {
        *ptrNilai = 100.0f;
    }

    isLulus = (nilaiAkhir >= BATAS_LULUS && nilaiUAS >= BATAS_UAS_MIN);

    /* [Modul 3] If - Else If - Else untuk konversi nilaiAkhir ke Grade */
    if (nilaiAkhir >= 85.0f) {
        grade = 'A';
    } else if (nilaiAkhir >= 75.0f) {
        grade = 'B';
    } else if (nilaiAkhir >= 60.0f) {
        grade = 'C';
    } else if (nilaiAkhir >= 50.0f) {
        grade = 'D';
    } else {
        grade = 'E';
    }

    /* [Modul 3] Nested If untuk kelayakan potongan UKT 10% */
    if (isLulus) {
        if (statusBeasiswa == BEASISWA_PRESTASI || nilaiAkhir >= 85.0f) {
            potonganUKT = uktDasar * PERSEN_DISKON;
        } else {
            potonganUKT = 0.0f;
        }
    } else {
        potonganUKT = 0.0f;
    }

    totalUKT = uktDasar - potonganUKT;

    printf("\n============================================================\n");
    printf("             HASIL EVALUASI AKADEMIK & TAGIHAN UKT          \n");
    printf("============================================================\n");
    printf("Identitas      : %s\n", labelIdentitas);
    printf("Program Studi  : %s\n", namaProdi);
    printf("Semester       : %d\n", semester);
    printf("Nilai Akhir    : %.2f (Grade: %c)\n", nilaiAkhir, grade);
    printf("Status Lulus   : %s\n", isLulus ? "LULUS" : "TIDAK LULUS");
    printf("------------------------------------------------------------\n");
    printf("UKT Dasar      : Rp %.2f\n", uktDasar);
    printf("Potongan (10%%) : Rp %.2f\n", potonganUKT);
    printf("Total Tagihan  : Rp %.2f\n", totalUKT);
    printf("------------------------------------------------------------\n");

    /* [Modul 3] Menampilkan alamat memori (%p) variabel totalUKT dan nilaiAkhir */
    printf("Alamat Memori nilaiAkhir : %p\n", (void *)&nilaiAkhir);
    printf("Alamat Memori totalUKT   : %p\n", (void *)&totalUKT);
    printf("============================================================\n\n");

    /* [Modul 3] Input pembayaran UKT & penanganan 3 kondisi */
    printf("Masukkan Jumlah Pembayaran UKT (Rp): ");
    if (scanf("%f", &pembayaranUKT) != 1) {
        pembayaranUKT = 0.0f;
    }
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    if (pembayaranUKT > totalUKT) {
        printf("[Lunas] Pembayaran berhasil! Kembalian Anda: Rp %.2f\n",
               pembayaranUKT - totalUKT);
    } else if (pembayaranUKT < totalUKT) {
        printf("[Kurang] Pembayaran belum mencukupi! Kurang: Rp %.2f\n",
               totalUKT - pembayaranUKT);
    } else {
        printf("[Lunas] Uang pas. Terima kasih telah melunasi pembayaran UKT!\n");
    }

    return 0;
}

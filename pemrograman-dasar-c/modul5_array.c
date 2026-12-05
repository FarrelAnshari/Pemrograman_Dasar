/*
 * ============================================================================
 * MODUL 5: ARRAY 1D, ARRAY 2D/MULTIDIMENSI, POINTER ARRAY, SORTING
 * Evolusi dari Modul 4
 * Tema   : Sistem Manajemen Akademik & Nilai Mahasiswa
 * Bahasa : C (C99/C11)
 * ============================================================================
 */

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define MAX_MAHASISWA 50
#define JUMLAH_MATKUL 3

int main(void) {
    /* [Modul 5] Array 1D untuk nama mata kuliah, rata-rata mahasiswa & matkul */
    const char *namaMatkul[JUMLAH_MATKUL] = {
        "Matematika",
        "Fisika",
        "Pemrograman Dasar"
    };

    /* [Modul 5] Array 2D (char & float) untuk menyimpan data banyak mahasiswa */
    char nama[MAX_MAHASISWA][50];
    char nim[MAX_MAHASISWA][20];
    float nilai[MAX_MAHASISWA][JUMLAH_MATKUL];
    float rataMahasiswa[MAX_MAHASISWA];
    float rataMatkul[JUMLAH_MATKUL];

    /* [Modul 5] Pointer ke array 2D untuk akses dan pembaruan nilai */
    float (*ptrNilai)[JUMLAH_MATKUL] = nilai;
    float *ptrBaris = NULL;

    int jumlahMahasiswa = 0;
    int pilihanMenu = 0;
    int idxMhs = 0;
    int idxMatkul = 0;
    float nilaiBaru = 0.0f;
    float totalKelas = 0.0f;
    float rataKelas = 0.0f;
    char grade = 'E';

    char tempNama[50];
    char tempNim[20];
    float tempNilai = 0.0f;
    float tempRata = 0.0f;

    int i = 0;
    int j = 0;
    int k = 0;
    size_t len = 0;
    int ch = 0;

    printf("================================================================================\n");
    printf("          SISTEM MANAJEMEN AKADEMIK & NILAI MAHASISWA - MODUL 5                 \n");
    printf("          Konsep: Array 1D/2D, Loop Array, Pointer Array & Sorting              \n");
    printf("================================================================================\n\n");

    /* Input jumlah mahasiswa (1 - 50) */
    do {
        printf("Masukkan jumlah mahasiswa (1-%d): ", MAX_MAHASISWA);
        if (scanf("%d", &jumlahMahasiswa) != 1) {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            printf("[Peringatan] Input harus berupa angka.\n");
            jumlahMahasiswa = 0;
            continue;
        }
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        if (jumlahMahasiswa < 1 || jumlahMahasiswa > MAX_MAHASISWA) {
            printf("[Peringatan] Jumlah mahasiswa harus antara 1 dan %d.\n", MAX_MAHASISWA);
        }
    } while (jumlahMahasiswa < 1 || jumlahMahasiswa > MAX_MAHASISWA);

    /* [Modul 5] Loop pengisian array 2D nama, NIM, dan nilai 3 mata kuliah */
    for (i = 0; i < jumlahMahasiswa; i++) {
        printf("\n--- Data Mahasiswa ke-%d ---\n", i + 1);

        do {
            printf("NIM            : ");
            if (fgets(nim[i], sizeof(nim[i]), stdin) != NULL) {
                len = strlen(nim[i]);
                if (len > 0 && nim[i][len - 1] == '\n') {
                    nim[i][len - 1] = '\0';
                } else {
                    while ((ch = getchar()) != '\n' && ch != EOF) {
                    }
                }
            } else {
                nim[i][0] = '\0';
            }
            if (strcmp(nim[i], "") == 0) {
                printf("[Peringatan] NIM tidak boleh kosong.\n");
            }
        } while (strcmp(nim[i], "") == 0);

        do {
            printf("Nama Mahasiswa : ");
            if (fgets(nama[i], sizeof(nama[i]), stdin) != NULL) {
                len = strlen(nama[i]);
                if (len > 0 && nama[i][len - 1] == '\n') {
                    nama[i][len - 1] = '\0';
                } else {
                    while ((ch = getchar()) != '\n' && ch != EOF) {
                    }
                }
            } else {
                nama[i][0] = '\0';
            }
            if (strcmp(nama[i], "") == 0) {
                printf("[Peringatan] Nama tidak boleh kosong.\n");
            }
        } while (strcmp(nama[i], "") == 0);

        rataMahasiswa[i] = 0.0f;
        for (j = 0; j < JUMLAH_MATKUL; j++) {
            do {
                printf("Nilai %-17s (0-100): ", namaMatkul[j]);
                if (scanf("%f", &nilai[i][j]) != 1) {
                    while ((ch = getchar()) != '\n' && ch != EOF) {
                    }
                    printf("[Peringatan] Input harus berupa angka.\n");
                    nilai[i][j] = -1.0f;
                    continue;
                }
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }
                if (nilai[i][j] < 0.0f || nilai[i][j] > 100.0f) {
                    printf("[Peringatan] Nilai harus berada di rentang 0 - 100.\n");
                }
            } while (nilai[i][j] < 0.0f || nilai[i][j] > 100.0f);

            rataMahasiswa[i] += nilai[i][j];
        }
        rataMahasiswa[i] /= (float)JUMLAH_MATKUL;
    }

    do {
        printf("\n--- MENU AKADEMIK MODUL 5 ---\n");
        printf("1. Tampilkan Tabel Nilai & Statistik Kelas\n");
        printf("2. Update Nilai Ujian Mahasiswa (Pointer Array)\n");
        printf("3. Urutkan Daftar Mahasiswa A-Z (Sorting)\n");
        printf("4. Keluar\n");
        printf("Pilih menu (1-4): ");

        if (scanf("%d", &pilihanMenu) != 1) {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            printf("[Peringatan] Input menu harus berupa angka (1-4).\n");
            pilihanMenu = 0;
            continue;
        }
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }

        switch (pilihanMenu) {
            case 1: {
                /* Hitung rata-rata per mata kuliah & keseluruhan kelas */
                totalKelas = 0.0f;
                for (j = 0; j < JUMLAH_MATKUL; j++) {
                    rataMatkul[j] = 0.0f;
                    for (i = 0; i < jumlahMahasiswa; i++) {
                        rataMatkul[j] += ptrNilai[i][j];
                    }
                    rataMatkul[j] /= (float)jumlahMahasiswa;
                }

                printf("\n==========================================================================================\n");
                printf("%-3s | %-15s | %-20s | %6s | %6s | %6s | %7s | %s\n",
                       "No", "NIM", "Nama Mahasiswa", "Mat", "Fis", "PemDas", "Rata2", "Grade");
                printf("------------------------------------------------------------------------------------------\n");

                for (i = 0; i < jumlahMahasiswa; i++) {
                    if (rataMahasiswa[i] >= 85.0f) {
                        grade = 'A';
                    } else if (rataMahasiswa[i] >= 75.0f) {
                        grade = 'B';
                    } else if (rataMahasiswa[i] >= 60.0f) {
                        grade = 'C';
                    } else if (rataMahasiswa[i] >= 50.0f) {
                        grade = 'D';
                    } else {
                        grade = 'E';
                    }

                    printf("%-3d | %-15s | %-20s | %6.2f | %6.2f | %6.2f | %7.2f |   %c\n",
                           i + 1, nim[i], nama[i],
                           nilai[i][0], nilai[i][1], nilai[i][2],
                           rataMahasiswa[i], grade);
                    totalKelas += rataMahasiswa[i];
                }

                rataKelas = totalKelas / (float)jumlahMahasiswa;
                printf("------------------------------------------------------------------------------------------\n");
                printf("%-44s | %6.2f | %6.2f | %6.2f | %7.2f |\n",
                       "Rata-Rata Per Matkul & Kelas",
                       rataMatkul[0], rataMatkul[1], rataMatkul[2], rataKelas);
                printf("==========================================================================================\n");
                break;
            }

            case 2: {
                /* [Modul 5] Tampilkan daftar SEBELUM update, lalu update via pointer ke array */
                printf("\n[Daftar Nilai SEBELUM Pembaruan]\n");
                printf("%-3s | %-15s | %-20s | %6s | %6s | %6s | %7s\n",
                       "No", "NIM", "Nama Mahasiswa", "Mat", "Fis", "PemDas", "Rata2");
                printf("--------------------------------------------------------------------------------\n");
                for (i = 0; i < jumlahMahasiswa; i++) {
                    printf("%-3d | %-15s | %-20s | %6.2f | %6.2f | %6.2f | %7.2f\n",
                           i + 1, nim[i], nama[i],
                           ptrNilai[i][0], ptrNilai[i][1], ptrNilai[i][2],
                           rataMahasiswa[i]);
                }

                printf("\nPilih nomor mahasiswa yang akan diupdate (1-%d): ", jumlahMahasiswa);
                if (scanf("%d", &idxMhs) != 1) {
                    while ((ch = getchar()) != '\n' && ch != EOF) {
                    }
                    printf("[Peringatan] Input nomor mahasiswa tidak valid.\n");
                    break;
                }
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }

                if (idxMhs < 1 || idxMhs > jumlahMahasiswa) {
                    printf("[Peringatan] Nomor mahasiswa di luar jangkauan.\n");
                    break;
                }
                idxMhs--; /* Konversi ke indeks 0-based */

                printf("Pilih mata kuliah:\n");
                printf("  1. %s\n  2. %s\n  3. %s\n",
                       namaMatkul[0], namaMatkul[1], namaMatkul[2]);
                printf("Pilihan (1-3): ");
                if (scanf("%d", &idxMatkul) != 1) {
                    while ((ch = getchar()) != '\n' && ch != EOF) {
                    }
                    printf("[Peringatan] Input mata kuliah tidak valid.\n");
                    break;
                }
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }

                if (idxMatkul < 1 || idxMatkul > JUMLAH_MATKUL) {
                    printf("[Peringatan] Pilihan mata kuliah tidak valid.\n");
                    break;
                }
                idxMatkul--;

                printf("Masukkan nilai baru untuk %s - %s (0-100): ",
                       nama[idxMhs], namaMatkul[idxMatkul]);
                if (scanf("%f", &nilaiBaru) != 1) {
                    while ((ch = getchar()) != '\n' && ch != EOF) {
                    }
                    printf("[Peringatan] Input nilai tidak valid.\n");
                    break;
                }
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }

                if (nilaiBaru < 0.0f || nilaiBaru > 100.0f) {
                    printf("[Peringatan] Nilai harus antara 0 dan 100.\n");
                    break;
                }

                /* Update & hitung ulang rata-rata menggunakan pointer ke array */
                ptrNilai[idxMhs][idxMatkul] = nilaiBaru;
                ptrBaris = *(ptrNilai + idxMhs);
                rataMahasiswa[idxMhs] = 0.0f;
                for (j = 0; j < JUMLAH_MATKUL; j++) {
                    rataMahasiswa[idxMhs] += *(ptrBaris + j);
                }
                rataMahasiswa[idxMhs] /= (float)JUMLAH_MATKUL;

                printf("\n[Daftar Nilai SESUDAH Pembaruan via Pointer]\n");
                printf("%-3s | %-15s | %-20s | %6s | %6s | %6s | %7s\n",
                       "No", "NIM", "Nama Mahasiswa", "Mat", "Fis", "PemDas", "Rata2");
                printf("--------------------------------------------------------------------------------\n");
                for (i = 0; i < jumlahMahasiswa; i++) {
                    printf("%-3d | %-15s | %-20s | %6.2f | %6.2f | %6.2f | %7.2f\n",
                           i + 1, nim[i], nama[i],
                           ptrNilai[i][0], ptrNilai[i][1], ptrNilai[i][2],
                           rataMahasiswa[i]);
                }
                break;
            }

            case 3: {
                /* [Modul 5] Tampilkan SEBELUM sorting, urutkan A-Z dengan strcmp/strcpy */
                printf("\n[Daftar Mahasiswa SEBELUM Pengurutan A-Z]\n");
                for (i = 0; i < jumlahMahasiswa; i++) {
                    printf("  %d. %-20s (NIM: %-12s | Rata-rata: %.2f)\n",
                           i + 1, nama[i], nim[i], rataMahasiswa[i]);
                }

                /* Bubble Sort ascending berdasarkan nama */
                for (i = 0; i < jumlahMahasiswa - 1; i++) {
                    for (j = 0; j < jumlahMahasiswa - 1 - i; j++) {
                        if (strcmp(nama[j], nama[j + 1]) > 0) {
                            /* Tukar nama */
                            strcpy(tempNama, nama[j]);
                            strcpy(nama[j], nama[j + 1]);
                            strcpy(nama[j + 1], tempNama);

                            /* Tukar NIM */
                            strcpy(tempNim, nim[j]);
                            strcpy(nim[j], nim[j + 1]);
                            strcpy(nim[j + 1], tempNim);

                            /* Tukar seluruh kolom nilai */
                            for (k = 0; k < JUMLAH_MATKUL; k++) {
                                tempNilai = nilai[j][k];
                                nilai[j][k] = nilai[j + 1][k];
                                nilai[j + 1][k] = tempNilai;
                            }

                            /* Tukar rata-rata mahasiswa */
                            tempRata = rataMahasiswa[j];
                            rataMahasiswa[j] = rataMahasiswa[j + 1];
                            rataMahasiswa[j + 1] = tempRata;
                        }
                    }
                }

                printf("\n[Daftar Mahasiswa SESUDAH Pengurutan A-Z]\n");
                for (i = 0; i < jumlahMahasiswa; i++) {
                    printf("  %d. %-20s (NIM: %-12s | Rata-rata: %.2f)\n",
                           i + 1, nama[i], nim[i], rataMahasiswa[i]);
                }
                break;
            }

            case 4:
                printf("\nTerima kasih telah menggunakan Sistem Akademik Modul 5.\n");
                break;

            default:
                printf("[Peringatan] Pilihan tidak valid. Silakan pilih 1-4.\n");
                break;
        }
    } while (pilihanMenu != 4);

    return 0;
}

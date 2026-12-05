/*
 * ============================================================================
 * MODUL 4: WHILE, DO-WHILE, FOR, NESTED LOOP, BREAK, CONTINUE
 * Evolusi dari Modul 3
 * Tema   : Sistem Manajemen Akademik & Nilai Mahasiswa
 * Bahasa : C (C99/C11)
 * ============================================================================
 */

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

int main(void) {
    const float BATAS_LULUS = 60.0f;

    /* [Modul 1-3] Variabel data mahasiswa & statistik kelas */
    char nama[50];
    int pilihanMenu = 0;
    int jumlahValid = 0;
    int jumlahLulus = 0;
    float nilaiInput = 0.0f;
    float totalNilai = 0.0f;
    float rataRataKelas = 0.0f;
    char grade = 'E';

    int i = 0;
    int j = 0;
    size_t len = 0;
    int ch = 0;
    bool isDuplikat = false;

    printf("============================================================\n");
    printf("   SISTEM MANAJEMEN AKADEMIK & NILAI MAHASISWA - MODUL 4    \n");
    printf("   Konsep: While, Do-While, For, Nested Loop, Break/Continue\n");
    printf("============================================================\n");

    /* [Modul 4] Do-While sebagai loop menu utama program */
    do {
        printf("\n--- MENU UTAMA AKADEMIK (SESI KELAS) ---\n");
        printf("1. Input Data Mahasiswa (Batch Nilai)\n");
        printf("2. Cek Karakter Unik Nama Mahasiswa\n");
        printf("3. Lihat Ringkasan Kelas\n");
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
                /* [Modul 4] While loop dengan sentinel negatif (break) dan skip > 100 (continue) */
                printf("\n[Input Batch Nilai Mahasiswa]\n");
                printf("Masukkan nilai akhir mahasiswa (0-100).\n");
                printf("Masukkan angka negatif (misal -1) untuk berhenti.\n\n");

                while (1) {
                    printf("Nilai Mahasiswa ke-%d: ", jumlahValid + 1);
                    if (scanf("%f", &nilaiInput) != 1) {
                        while ((ch = getchar()) != '\n' && ch != EOF) {
                        }
                        printf("[Peringatan] Input bukan angka, silakan ulangi.\n");
                        continue;
                    }
                    while ((ch = getchar()) != '\n' && ch != EOF) {
                    }

                    /* Sentinel negatif -> hentikan input dengan break */
                    if (nilaiInput < 0.0f) {
                        printf("[Info] Sentinel negatif terdeteksi. Input batch dihentikan.\n");
                        break;
                    }

                    /* Nilai > 100 -> lewati dengan pesan peringatan menggunakan continue */
                    if (nilaiInput > 100.0f) {
                        printf("[Peringatan] Nilai %.2f melebihi 100! Data dilewati.\n", nilaiInput);
                        continue;
                    }

                    /* Konversi grade (Modul 3) */
                    if (nilaiInput >= 85.0f) {
                        grade = 'A';
                    } else if (nilaiInput >= 75.0f) {
                        grade = 'B';
                    } else if (nilaiInput >= 60.0f) {
                        grade = 'C';
                    } else if (nilaiInput >= 50.0f) {
                        grade = 'D';
                    } else {
                        grade = 'E';
                    }

                    jumlahValid++;
                    totalNilai += nilaiInput;
                    if (nilaiInput >= BATAS_LULUS) {
                        jumlahLulus++;
                    }

                    printf("  -> Tersimpan! Nilai: %.2f | Grade: %c | Status: %s\n",
                           nilaiInput, grade,
                           (nilaiInput >= BATAS_LULUS) ? "LULUS" : "TIDAK LULUS");
                }
                break;
            }

            case 2: {
                /* [Modul 4] Nested for loop + break & continue untuk karakter unik nama */
                printf("\n[Cek Karakter Unik Nama Mahasiswa]\n");
                printf("Masukkan Nama Mahasiswa: ");
                if (fgets(nama, sizeof(nama), stdin) != NULL) {
                    len = strlen(nama);
                    if (len > 0 && nama[len - 1] == '\n') {
                        nama[len - 1] = '\0';
                        len--;
                    } else {
                        while ((ch = getchar()) != '\n' && ch != EOF) {
                        }
                    }
                } else {
                    nama[0] = '\0';
                    len = 0;
                }

                if (len == 0) {
                    printf("[Peringatan] Nama tidak boleh kosong.\n");
                    break;
                }

                printf("Karakter unik dari \"%s\": ", nama);
                for (i = 0; nama[i] != '\0'; i++) {
                    /* Lewati spasi menggunakan continue */
                    if (nama[i] == ' ') {
                        continue;
                    }

                    isDuplikat = false;
                    for (j = 0; j < i; j++) {
                        if (nama[j] == nama[i]) {
                            isDuplikat = true;
                            break;
                        }
                    }

                    if (isDuplikat) {
                        continue;
                    }

                    printf("%c ", nama[i]);
                }
                printf("\n");
                break;
            }

            case 3: {
                /* [Modul 4] Ringkasan jumlah mahasiswa valid, total, dan rata-rata kelas */
                printf("\n============================================================\n");
                printf("                     RINGKASAN NILAI KELAS                  \n");
                printf("============================================================\n");
                if (jumlahValid == 0) {
                    printf("Belum ada data nilai mahasiswa yang diinput pada sesi ini.\n");
                } else {
                    rataRataKelas = totalNilai / (float)jumlahValid;
                    printf("Jumlah Mahasiswa Valid : %d\n", jumlahValid);
                    printf("Jumlah Mahasiswa Lulus : %d\n", jumlahLulus);
                    printf("Total Nilai Kelas      : %.2f\n", totalNilai);
                    printf("Rata-Rata Nilai Kelas  : %.2f\n", rataRataKelas);
                }
                printf("============================================================\n");
                break;
            }

            case 4:
                printf("\nTerima kasih telah menggunakan Sistem Akademik Modul 4.\n");
                break;

            default:
                printf("[Peringatan] Pilihan tidak tersedia. Silakan pilih 1-4.\n");
                break;
        }
    } while (pilihanMenu != 4);

    return 0;
}

/*
 * ============================================================================
 * MODUL 6: FUNCTIONS, REKURSIF, FILE HANDLING CRUD
 * Evolusi Terpadu dari Modul 1 - Modul 5
 * Tema   : Sistem Manajemen Akademik & Nilai Mahasiswa
 * Bahasa : C (C99/C11)
 * ============================================================================
 */

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define MAX_MAHASISWA 50
#define JUMLAH_MATKUL 3
#define NAMA_FILE     "data_mahasiswa.txt"

/* [Modul 3] Enum Program Studi */
enum ProgramStudi {
    INFORMATIKA = 1,
    SISTEM_INFORMASI,
    TEKNIK_ELEKTRO
};

/* Prototipe Fungsi Helper Input & Validasi */
void bersihkanBuffer(void);
void bacaString(char tujuan[], int ukuran);
bool mengandungPemisah(const char *teks);
const char *getNamaProdi(int prodi);
int inputProdiValid(void);
float inputNilaiValid(const char *namaMatkul);

/* [Modul 6] Prototipe Fungsi Void */
void tampilHeader(void);
void tampilMenu(void);
void tampilSemuaData(char nim[][20], char nama[][50], int prodi[],
                     float nilai[][JUMLAH_MATKUL], float nilaiAkhir[],
                     char grade[], int jumlah);

/* [Modul 6] Prototipe Fungsi dengan Return Value */
float hitungNilaiAkhir(float mat, float fis, float pd);
char tentukanGrade(float nilaiAkhir);
bool cekNimUnik(char nimList[][20], int jumlah, const char *nimCari);
int cariIndeksByNim(char nimList[][20], int jumlah, const char *nimCari);

/* [Modul 6] Prototipe Fungsi dengan Parameter Array */
void urutkanMahasiswa(char nim[][20], char nama[][50], int prodi[],
                      float nilai[][JUMLAH_MATKUL], float nilaiAkhir[],
                      char grade[], int jumlah);
void hitungRataRataMatkul(float nilai[][JUMLAH_MATKUL], int jumlah,
                          float rataMatkul[JUMLAH_MATKUL]);

/* [Modul 6] Prototipe Fungsi Rekursif */
unsigned long hitungFaktorial(int n);
unsigned long hitungFibonacci(int n);

/* [Modul 6] Prototipe Fungsi File Handling & Operasi CRUD */
int muatDataDariFile(char nim[][20], char nama[][50], int prodi[],
                     float nilai[][JUMLAH_MATKUL], float nilaiAkhir[],
                     char grade[]);
bool simpanSemuaDataKeFile(char nim[][20], char nama[][50], int prodi[],
                           float nilai[][JUMLAH_MATKUL], float nilaiAkhir[],
                           char grade[], int jumlah);
void tambahDataMahasiswa(void);
void lihatDataMahasiswa(bool urutkanAbjad);
void perbaruiDataMahasiswa(void);
void hapusDataMahasiswa(void);
void menuUtilitasRekursif(void);

int main(void) {
    int pilihanMenu = 0;

    tampilHeader();

    /* [Modul 4 & 6] Loop menu utama berbasis do-while dan fungsi modular */
    do {
        tampilMenu();
        if (scanf("%d", &pilihanMenu) != 1) {
            bersihkanBuffer();
            printf("[Peringatan] Input menu harus berupa angka (1-7).\n");
            pilihanMenu = 0;
            continue;
        }
        bersihkanBuffer();

        switch (pilihanMenu) {
            case 1:
                tambahDataMahasiswa();
                break;
            case 2:
                lihatDataMahasiswa(false);
                break;
            case 3:
                lihatDataMahasiswa(true);
                break;
            case 4:
                perbaruiDataMahasiswa();
                break;
            case 5:
                hapusDataMahasiswa();
                break;
            case 6:
                menuUtilitasRekursif();
                break;
            case 7:
                printf("\nTerima kasih telah menggunakan Sistem Manajemen Akademik (Modul 6).\n");
                break;
            default:
                printf("[Peringatan] Pilihan tidak valid. Silakan pilih 1-7.\n");
                break;
        }
    } while (pilihanMenu != 7);

    return 0;
}

/* ======================== IMPLEMENTASI HELPER ======================== */

void bersihkanBuffer(void) {
    int ch = 0;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void bacaString(char tujuan[], int ukuran) {
    size_t len = 0;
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

bool mengandungPemisah(const char *teks) {
    return strchr(teks, '|') != NULL;
}

const char *getNamaProdi(int prodi) {
    switch ((enum ProgramStudi)prodi) {
        case INFORMATIKA:
            return "Informatika";
        case SISTEM_INFORMASI:
            return "Sistem Info";
        case TEKNIK_ELEKTRO:
            return "T. Elektro";
        default:
            return "Lainnya";
    }
}

int inputProdiValid(void) {
    int prodi = 0;
    do {
        printf("Pilih Program Studi:\n");
        printf("  1. Teknik Informatika\n");
        printf("  2. Sistem Informasi\n");
        printf("  3. Teknik Elektro\n");
        printf("Pilihan Prodi (1-3): ");
        if (scanf("%d", &prodi) != 1) {
            bersihkanBuffer();
            printf("[Peringatan] Input prodi harus angka 1-3.\n");
            prodi = 0;
            continue;
        }
        bersihkanBuffer();
        if (prodi < INFORMATIKA || prodi > TEKNIK_ELEKTRO) {
            printf("[Peringatan] Pilihan prodi harus antara 1 dan 3.\n");
        }
    } while (prodi < INFORMATIKA || prodi > TEKNIK_ELEKTRO);

    return prodi;
}

float inputNilaiValid(const char *namaMatkul) {
    float nilai = -1.0f;
    do {
        printf("Nilai %-17s (0-100): ", namaMatkul);
        if (scanf("%f", &nilai) != 1) {
            bersihkanBuffer();
            printf("[Peringatan] Input nilai harus berupa angka.\n");
            nilai = -1.0f;
            continue;
        }
        bersihkanBuffer();
        if (nilai < 0.0f || nilai > 100.0f) {
            printf("[Peringatan] Nilai harus berada di rentang 0 - 100.\n");
        }
    } while (nilai < 0.0f || nilai > 100.0f);

    return nilai;
}

/* ======================== FUNGSI VOID (MODUL 6) ======================== */

void tampilHeader(void) {
    printf("================================================================================\n");
    printf("          SISTEM MANAJEMEN AKADEMIK & NILAI MAHASISWA - MODUL 6                 \n");
    printf("          Konsep: Modular Functions, Rekursif & File Handling CRUD              \n");
    printf("================================================================================\n");
}

void tampilMenu(void) {
    printf("\n--- MENU UTAMA CRUD & AKADEMIK ---\n");
    printf("1. Create - Tambah Data Mahasiswa\n");
    printf("2. Read   - Tampilkan Semua Data Mahasiswa\n");
    printf("3. Read   - Urutkan & Tampilkan Data Mahasiswa (A-Z)\n");
    printf("4. Update - Perbarui Data Mahasiswa (berdasarkan NIM)\n");
    printf("5. Delete - Hapus Data Mahasiswa (berdasarkan NIM)\n");
    printf("6. Utilitas Matematika (Rekursif: Faktorial & Fibonacci)\n");
    printf("7. Keluar\n");
    printf("Pilih menu (1-7): ");
}

void tampilSemuaData(char nim[][20], char nama[][50], int prodi[],
                     float nilai[][JUMLAH_MATKUL], float nilaiAkhir[],
                     char grade[], int jumlah) {
    float rataMatkul[JUMLAH_MATKUL];
    float totalAkhir = 0.0f;
    float rataKelas = 0.0f;
    int i = 0;

    hitungRataRataMatkul(nilai, jumlah, rataMatkul);

    printf("\n========================================================================================================\n");
    printf("%-3s | %-15s | %-20s | %-12s | %6s | %6s | %6s | %7s | %s\n",
           "No", "NIM", "Nama Mahasiswa", "Prodi", "Mat", "Fis", "PemDas", "Akhir", "Grade");
    printf("--------------------------------------------------------------------------------------------------------\n");

    for (i = 0; i < jumlah; i++) {
        printf("%-3d | %-15s | %-20s | %-12s | %6.2f | %6.2f | %6.2f | %7.2f |   %c\n",
               i + 1, nim[i], nama[i], getNamaProdi(prodi[i]),
               nilai[i][0], nilai[i][1], nilai[i][2],
               nilaiAkhir[i], grade[i]);
        totalAkhir += nilaiAkhir[i];
    }

    rataKelas = totalAkhir / (float)jumlah;
    printf("--------------------------------------------------------------------------------------------------------\n");
    printf("%-59s | %6.2f | %6.2f | %6.2f | %7.2f |\n",
           "Rata-Rata Per Mata Kuliah & Keseluruhan Kelas",
           rataMatkul[0], rataMatkul[1], rataMatkul[2], rataKelas);
    printf("========================================================================================================\n");
}

/* ==================== FUNGSI RETURN VALUE (MODUL 6) ==================== */

float hitungNilaiAkhir(float mat, float fis, float pd) {
    return (mat + fis + pd) / (float)JUMLAH_MATKUL;
}

char tentukanGrade(float nilaiAkhir) {
    if (nilaiAkhir >= 85.0f) {
        return 'A';
    } else if (nilaiAkhir >= 75.0f) {
        return 'B';
    } else if (nilaiAkhir >= 60.0f) {
        return 'C';
    } else if (nilaiAkhir >= 50.0f) {
        return 'D';
    }
    return 'E';
}

/* Mengembalikan true jika nimCari BELUM terdaftar (unik), false jika duplikat */
bool cekNimUnik(char nimList[][20], int jumlah, const char *nimCari) {
    int i = 0;
    for (i = 0; i < jumlah; i++) {
        if (strcmp(nimList[i], nimCari) == 0) {
            return false;
        }
    }
    return true;
}

int cariIndeksByNim(char nimList[][20], int jumlah, const char *nimCari) {
    int i = 0;
    for (i = 0; i < jumlah; i++) {
        if (strcmp(nimList[i], nimCari) == 0) {
            return i;
        }
    }
    return -1;
}

/* =================== FUNGSI PARAMETER ARRAY (MODUL 6) =================== */

void urutkanMahasiswa(char nim[][20], char nama[][50], int prodi[],
                      float nilai[][JUMLAH_MATKUL], float nilaiAkhir[],
                      char grade[], int jumlah) {
    char tempNim[20];
    char tempNama[50];
    int tempProdi = 0;
    float tempNilai = 0.0f;
    float tempAkhir = 0.0f;
    char tempGrade = 'E';
    int i = 0;
    int j = 0;
    int k = 0;

    for (i = 0; i < jumlah - 1; i++) {
        for (j = 0; j < jumlah - 1 - i; j++) {
            if (strcmp(nama[j], nama[j + 1]) > 0) {
                strcpy(tempNim, nim[j]);
                strcpy(nim[j], nim[j + 1]);
                strcpy(nim[j + 1], tempNim);

                strcpy(tempNama, nama[j]);
                strcpy(nama[j], nama[j + 1]);
                strcpy(nama[j + 1], tempNama);

                tempProdi = prodi[j];
                prodi[j] = prodi[j + 1];
                prodi[j + 1] = tempProdi;

                for (k = 0; k < JUMLAH_MATKUL; k++) {
                    tempNilai = nilai[j][k];
                    nilai[j][k] = nilai[j + 1][k];
                    nilai[j + 1][k] = tempNilai;
                }

                tempAkhir = nilaiAkhir[j];
                nilaiAkhir[j] = nilaiAkhir[j + 1];
                nilaiAkhir[j + 1] = tempAkhir;

                tempGrade = grade[j];
                grade[j] = grade[j + 1];
                grade[j + 1] = tempGrade;
            }
        }
    }
}

void hitungRataRataMatkul(float nilai[][JUMLAH_MATKUL], int jumlah,
                          float rataMatkul[JUMLAH_MATKUL]) {
    int i = 0;
    int j = 0;

    for (j = 0; j < JUMLAH_MATKUL; j++) {
        rataMatkul[j] = 0.0f;
        if (jumlah > 0) {
            for (i = 0; i < jumlah; i++) {
                rataMatkul[j] += nilai[i][j];
            }
            rataMatkul[j] /= (float)jumlah;
        }
    }
}

/* ====================== FUNGSI REKURSIF (MODUL 6) ====================== */

unsigned long hitungFaktorial(int n) {
    if (n <= 1) {
        return 1UL;
    }
    return (unsigned long)n * hitungFaktorial(n - 1);
}

unsigned long hitungFibonacci(int n) {
    if (n <= 0) {
        return 0UL;
    }
    if (n == 1) {
        return 1UL;
    }
    return hitungFibonacci(n - 1) + hitungFibonacci(n - 2);
}

/* =================== FILE HANDLING & CRUD (MODUL 6) =================== */

int muatDataDariFile(char nim[][20], char nama[][50], int prodi[],
                     float nilai[][JUMLAH_MATKUL], float nilaiAkhir[],
                     char grade[]) {
    FILE *fp = fopen(NAMA_FILE, "r");
    char baris[256];
    int count = 0;

    if (fp == NULL) {
        /* File belum dibuat atau tidak dapat dibuka dalam mode baca */
        return 0;
    }

    while (count < MAX_MAHASISWA && fgets(baris, sizeof(baris), fp) != NULL) {
        if (baris[0] == '\n' || baris[0] == '\r' || baris[0] == '\0') {
            continue;
        }
        if (sscanf(baris, "%19[^|]|%49[^|]|%d|%f|%f|%f|%f|%c",
                   nim[count], nama[count], &prodi[count],
                   &nilai[count][0], &nilai[count][1], &nilai[count][2],
                   &nilaiAkhir[count], &grade[count]) == 8) {
            count++;
        }
    }

    fclose(fp);
    return count;
}

bool simpanSemuaDataKeFile(char nim[][20], char nama[][50], int prodi[],
                           float nilai[][JUMLAH_MATKUL], float nilaiAkhir[],
                           char grade[], int jumlah) {
    FILE *fp = fopen(NAMA_FILE, "w");
    int i = 0;

    if (fp == NULL) {
        printf("[Error] Gagal membuka file %s untuk menyimpan data.\n", NAMA_FILE);
        return false;
    }

    for (i = 0; i < jumlah; i++) {
        fprintf(fp, "%s|%s|%d|%.2f|%.2f|%.2f|%.2f|%c\n",
                nim[i], nama[i], prodi[i],
                nilai[i][0], nilai[i][1], nilai[i][2],
                nilaiAkhir[i], grade[i]);
    }

    fclose(fp);
    return true;
}

void tambahDataMahasiswa(void) {
    char nimList[MAX_MAHASISWA][20];
    char namaList[MAX_MAHASISWA][50];
    int prodiList[MAX_MAHASISWA];
    float nilaiList[MAX_MAHASISWA][JUMLAH_MATKUL];
    float akhirList[MAX_MAHASISWA];
    char gradeList[MAX_MAHASISWA];

    char nimBaru[20];
    char namaBaru[50];
    int prodiBaru = INFORMATIKA;
    float mat = 0.0f;
    float fis = 0.0f;
    float pd = 0.0f;
    float akhirBaru = 0.0f;
    char gradeBaru = 'E';
    int jumlah = 0;
    FILE *fp = NULL;

    jumlah = muatDataDariFile(nimList, namaList, prodiList,
                              nilaiList, akhirList, gradeList);

    if (jumlah >= MAX_MAHASISWA) {
        printf("[Peringatan] Kapasitas penyimpanan penuh (%d mahasiswa).\n", MAX_MAHASISWA);
        return;
    }

    printf("\n[CREATE - TAMBAH DATA MAHASISWA]\n");

    /* Validasi NIM tidak kosong, tidak mengandung '|', dan harus unik */
    while (1) {
        printf("Masukkan NIM            : ");
        bacaString(nimBaru, sizeof(nimBaru));

        if (strcmp(nimBaru, "") == 0) {
            printf("[Peringatan] NIM tidak boleh kosong.\n");
            continue;
        }
        if (mengandungPemisah(nimBaru)) {
            printf("[Peringatan] NIM tidak boleh mengandung karakter '|'.\n");
            continue;
        }
        if (!cekNimUnik(nimList, jumlah, nimBaru)) {
            printf("NIM SUDAH TERDAFTAR! Silakan masukkan NIM lain.\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Masukkan Nama Mahasiswa : ");
        bacaString(namaBaru, sizeof(namaBaru));
        if (strcmp(namaBaru, "") == 0) {
            printf("[Peringatan] Nama tidak boleh kosong.\n");
            continue;
        }
        if (mengandungPemisah(namaBaru)) {
            printf("[Peringatan] Nama tidak boleh mengandung karakter '|'.\n");
            continue;
        }
        break;
    }

    prodiBaru = inputProdiValid();
    mat = inputNilaiValid("Matematika");
    fis = inputNilaiValid("Fisika");
    pd = inputNilaiValid("Pemrograman Dasar");

    akhirBaru = hitungNilaiAkhir(mat, fis, pd);
    gradeBaru = tentukanGrade(akhirBaru);

    fp = fopen(NAMA_FILE, "a");
    if (fp == NULL) {
        printf("[Error] Gagal membuka file %s untuk menambah data.\n", NAMA_FILE);
        return;
    }

    fprintf(fp, "%s|%s|%d|%.2f|%.2f|%.2f|%.2f|%c\n",
            nimBaru, namaBaru, prodiBaru, mat, fis, pd, akhirBaru, gradeBaru);
    fclose(fp);

    printf("[Sukses] Data mahasiswa %s (%s) berhasil disimpan ke %s!\n",
           namaBaru, nimBaru, NAMA_FILE);
    printf("         Nilai Akhir: %.2f | Grade: %c\n", akhirBaru, gradeBaru);
}

void lihatDataMahasiswa(bool urutkanAbjad) {
    char nimList[MAX_MAHASISWA][20];
    char namaList[MAX_MAHASISWA][50];
    int prodiList[MAX_MAHASISWA];
    float nilaiList[MAX_MAHASISWA][JUMLAH_MATKUL];
    float akhirList[MAX_MAHASISWA];
    char gradeList[MAX_MAHASISWA];
    int jumlah = 0;

    jumlah = muatDataDariFile(nimList, namaList, prodiList,
                              nilaiList, akhirList, gradeList);

    if (jumlah == 0) {
        printf("\n[Info] File %s belum ada atau belum memiliki data mahasiswa.\n", NAMA_FILE);
        return;
    }

    if (urutkanAbjad) {
        urutkanMahasiswa(nimList, namaList, prodiList,
                         nilaiList, akhirList, gradeList, jumlah);
        printf("\n[READ - DATA MAHASISWA TERURUT A-Z]");
    } else {
        printf("\n[READ - SELURUH DATA MAHASISWA]");
    }

    tampilSemuaData(nimList, namaList, prodiList,
                    nilaiList, akhirList, gradeList, jumlah);
}

void perbaruiDataMahasiswa(void) {
    char nimList[MAX_MAHASISWA][20];
    char namaList[MAX_MAHASISWA][50];
    int prodiList[MAX_MAHASISWA];
    float nilaiList[MAX_MAHASISWA][JUMLAH_MATKUL];
    float akhirList[MAX_MAHASISWA];
    char gradeList[MAX_MAHASISWA];

    char nimCari[20];
    char namaBaru[50];
    int jumlah = 0;
    int idx = -1;

    jumlah = muatDataDariFile(nimList, namaList, prodiList,
                              nilaiList, akhirList, gradeList);

    if (jumlah == 0) {
        printf("\n[Info] File %s belum ada atau kosong. Tidak ada data untuk diperbarui.\n", NAMA_FILE);
        return;
    }

    printf("\n[UPDATE - PERBARUI DATA MAHASISWA]\n");
    printf("Masukkan NIM mahasiswa yang ingin diperbarui: ");
    bacaString(nimCari, sizeof(nimCari));

    idx = cariIndeksByNim(nimList, jumlah, nimCari);
    if (idx == -1) {
        printf("[Error] Data dengan NIM '%s' tidak ditemukan.\n", nimCari);
        return;
    }

    printf("\nData saat ini:\n");
    printf("  NIM   : %s\n", nimList[idx]);
    printf("  Nama  : %s\n", namaList[idx]);
    printf("  Prodi : %s\n", getNamaProdi(prodiList[idx]));
    printf("  Nilai : Mat %.2f | Fis %.2f | PemDas %.2f | Akhir %.2f (%c)\n\n",
           nilaiList[idx][0], nilaiList[idx][1], nilaiList[idx][2],
           akhirList[idx], gradeList[idx]);

    while (1) {
        printf("Masukkan Nama Baru      : ");
        bacaString(namaBaru, sizeof(namaBaru));
        if (strcmp(namaBaru, "") == 0) {
            printf("[Peringatan] Nama tidak boleh kosong.\n");
            continue;
        }
        if (mengandungPemisah(namaBaru)) {
            printf("[Peringatan] Nama tidak boleh mengandung karakter '|'.\n");
            continue;
        }
        break;
    }
    strcpy(namaList[idx], namaBaru);

    prodiList[idx] = inputProdiValid();
    nilaiList[idx][0] = inputNilaiValid("Matematika");
    nilaiList[idx][1] = inputNilaiValid("Fisika");
    nilaiList[idx][2] = inputNilaiValid("Pemrograman Dasar");

    akhirList[idx] = hitungNilaiAkhir(nilaiList[idx][0], nilaiList[idx][1], nilaiList[idx][2]);
    gradeList[idx] = tentukanGrade(akhirList[idx]);

    if (simpanSemuaDataKeFile(nimList, namaList, prodiList,
                              nilaiList, akhirList, gradeList, jumlah)) {
        printf("[Sukses] Data mahasiswa NIM %s berhasil diperbarui!\n", nimList[idx]);
    }
}

void hapusDataMahasiswa(void) {
    char nimList[MAX_MAHASISWA][20];
    char namaList[MAX_MAHASISWA][50];
    int prodiList[MAX_MAHASISWA];
    float nilaiList[MAX_MAHASISWA][JUMLAH_MATKUL];
    float akhirList[MAX_MAHASISWA];
    char gradeList[MAX_MAHASISWA];

    char nimCari[20];
    int jumlah = 0;
    int idx = -1;
    int i = 0;
    int j = 0;

    jumlah = muatDataDariFile(nimList, namaList, prodiList,
                              nilaiList, akhirList, gradeList);

    if (jumlah == 0) {
        printf("\n[Info] File %s belum ada atau kosong. Tidak ada data untuk dihapus.\n", NAMA_FILE);
        return;
    }

    printf("\n[DELETE - HAPUS DATA MAHASISWA]\n");
    printf("Masukkan NIM mahasiswa yang ingin dihapus: ");
    bacaString(nimCari, sizeof(nimCari));

    idx = cariIndeksByNim(nimList, jumlah, nimCari);
    if (idx == -1) {
        printf("[Error] Data dengan NIM '%s' tidak ditemukan.\n", nimCari);
        return;
    }

    printf("[Info] Menghapus data: %s (NIM: %s)...\n", namaList[idx], nimList[idx]);

    for (i = idx; i < jumlah - 1; i++) {
        strcpy(nimList[i], nimList[i + 1]);
        strcpy(namaList[i], namaList[i + 1]);
        prodiList[i] = prodiList[i + 1];
        for (j = 0; j < JUMLAH_MATKUL; j++) {
            nilaiList[i][j] = nilaiList[i + 1][j];
        }
        akhirList[i] = akhirList[i + 1];
        gradeList[i] = gradeList[i + 1];
    }
    jumlah--;

    if (simpanSemuaDataKeFile(nimList, namaList, prodiList,
                              nilaiList, akhirList, gradeList, jumlah)) {
        printf("[Sukses] Data mahasiswa berhasil dihapus dari %s.\n", NAMA_FILE);
    }
}

void menuUtilitasRekursif(void) {
    int subPilihan = 0;
    int n = 0;
    int i = 0;

    printf("\n--- UTILITAS MATEMATIKA (FUNGSI REKURSIF) ---\n");
    printf("1. Hitung Faktorial (n!)\n");
    printf("2. Tampilkan Deret Fibonacci\n");
    printf("Pilih utilitas (1-2): ");

    if (scanf("%d", &subPilihan) != 1) {
        bersihkanBuffer();
        printf("[Peringatan] Input pilihan tidak valid.\n");
        return;
    }
    bersihkanBuffer();

    if (subPilihan == 1) {
        printf("Masukkan bilangan bulat n (0-12): ");
        if (scanf("%d", &n) != 1) {
            bersihkanBuffer();
            printf("[Peringatan] Input harus berupa bilangan bulat.\n");
            return;
        }
        bersihkanBuffer();

        if (n < 0 || n > 12) {
            printf("[Peringatan] Nilai n harus antara 0 dan 12 agar tidak overflow.\n");
            return;
        }
        printf("Hasil %d! (rekursif) = %lu\n", n, hitungFaktorial(n));
    } else if (subPilihan == 2) {
        printf("Masukkan jumlah suku Fibonacci (1-35): ");
        if (scanf("%d", &n) != 1) {
            bersihkanBuffer();
            printf("[Peringatan] Input harus berupa bilangan bulat.\n");
            return;
        }
        bersihkanBuffer();

        if (n < 1 || n > 35) {
            printf("[Peringatan] Jumlah suku harus antara 1 dan 35.\n");
            return;
        }
        printf("Deret Fibonacci (%d suku): ", n);
        for (i = 0; i < n; i++) {
            printf("%lu ", hitungFibonacci(i));
        }
        printf("\n");
    } else {
        printf("[Peringatan] Pilihan utilitas tidak valid.\n");
    }
}

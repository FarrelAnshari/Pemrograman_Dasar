/*
 * ============================================================================
 * POS SISTEM KASIR & INVENTORI - AUTENTIKASI LOGIN & ROLE-BASED ACCESS (RBAC)
 * ============================================================================
 */

#include "auth.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool simpanUsersKeBinary(const User *users, int jumlah, const char *filename) {
    FILE *fp = NULL;
    unsigned long magic = MAGIC_USERS;

    if (users == NULL || jumlah <= 0 || filename == NULL) {
        return false;
    }

    fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("[Error] Gagal membuka %s untuk menyimpan data user.\n", filename);
        return false;
    }

    if (fwrite(&magic, sizeof(unsigned long), 1, fp) != 1 ||
        fwrite(&jumlah, sizeof(int), 1, fp) != 1 ||
        fwrite(users, sizeof(User), (size_t)jumlah, fp) != (size_t)jumlah) {
        printf("[Error] Gagal menulis data user ke %s.\n", filename);
        fclose(fp);
        return false;
    }

    fclose(fp);
    return true;
}

int muatUsersDariBinary(User **usersOut, const char *filename) {
    FILE *fp = NULL;
    unsigned long magic = 0UL;
    int jumlah = 0;
    User *daftar = NULL;

    if (usersOut == NULL || filename == NULL) {
        return 0;
    }
    *usersOut = NULL;

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        /* Buat 2 akun default (admin & kasir) pada file binary pertama kali */
        jumlah = 2;
        daftar = (User *)malloc((size_t)jumlah * sizeof(User));
        if (daftar == NULL) {
            printf("[Error] Alokasi memori gagal untuk akun default.\n");
            return 0;
        }
        memset(daftar, 0, (size_t)jumlah * sizeof(User));

        strcpy(daftar[0].username, "admin");
        daftar[0].passwordHash = hashDJB2("admin123");
        daftar[0].role = ROLE_ADMIN;
        daftar[0].aktif = 1;

        strcpy(daftar[1].username, "kasir");
        daftar[1].passwordHash = hashDJB2("kasir123");
        daftar[1].role = ROLE_KASIR;
        daftar[1].aktif = 1;

        simpanUsersKeBinary(daftar, jumlah, filename);
        *usersOut = daftar;
        return jumlah;
    }

    if (fread(&magic, sizeof(unsigned long), 1, fp) != 1 ||
        fread(&jumlah, sizeof(int), 1, fp) != 1 ||
        magic != MAGIC_USERS || jumlah <= 0 || jumlah > 500) {
        printf("[Peringatan] File %s tidak valid.\n", filename);
        fclose(fp);
        return 0;
    }

    daftar = (User *)malloc((size_t)jumlah * sizeof(User));
    if (daftar == NULL) {
        printf("[Error] Alokasi memori gagal saat memuat user.\n");
        fclose(fp);
        return 0;
    }

    if (fread(daftar, sizeof(User), (size_t)jumlah, fp) != (size_t)jumlah) {
        printf("[Peringatan] Data user pada %s tidak lengkap.\n", filename);
        free(daftar);
        fclose(fp);
        return 0;
    }

    fclose(fp);
    *usersOut = daftar;
    return jumlah;
}

bool prosesLogin(User *userAktif) {
    User *daftar = NULL;
    int jumlah = 0;
    int percobaan = 0;
    int i = 0;
    char inputUser[30];
    char inputPass[40];
    unsigned long passHash = 0UL;
    bool ketemu = false;

    if (userAktif == NULL) {
        return false;
    }

    jumlah = muatUsersDariBinary(&daftar, FILE_USERS);
    if (jumlah <= 0 || daftar == NULL) {
        printf("[Error] Tidak ada akun yang dapat digunakan untuk login.\n");
        return false;
    }

    printf("\n==================== LOGIN SISTEM POS ====================\n");
    printf("Akun Default -> admin/admin123 (Admin) | kasir/kasir123 (Kasir)\n");
    printf("==========================================================\n");

    for (percobaan = 1; percobaan <= MAX_LOGIN_ATTEMPTS; percobaan++) {
        printf("\nPercobaan Login (%d/%d)\n", percobaan, MAX_LOGIN_ATTEMPTS);
        printf("Username : ");
        bacaString(inputUser, sizeof(inputUser));
        printf("Password : ");
        bacaString(inputPass, sizeof(inputPass));

        passHash = hashDJB2(inputPass);
        ketemu = false;

        for (i = 0; i < jumlah; i++) {
            if (daftar[i].aktif &&
                strcmp(daftar[i].username, inputUser) == 0 &&
                daftar[i].passwordHash == passHash) {
                *userAktif = daftar[i];
                ketemu = true;
                break;
            }
        }

        if (ketemu) {
            printf("\n[Login Berhasil] Selamat datang, %s! (Role: %s)\n",
                   userAktif->username, namaRole(userAktif->role));
            free(daftar);
            return true;
        }

        printf("[Login Gagal] Username atau password salah.\n");
    }

    printf("\n[Keamanan] Batas percobaan login (%d kali) terlampaui. Program keluar.\n",
           MAX_LOGIN_ATTEMPTS);
    free(daftar);
    return false;
}

void menuManajemenUser(const User *userAktif) {
    User *daftar = NULL;
    User *daftarBaru = NULL;
    int jumlah = 0;
    int pilihan = 0;
    int i = 0;
    char usernameBaru[30];
    char passwordBaru[40];
    int roleBaru = ROLE_KASIR;
    bool duplikat = false;

    /* Defense-in-depth RBAC */
    if (userAktif == NULL || userAktif->role != ROLE_ADMIN) {
        printf("[Akses Ditolak] Fitur manajemen user hanya untuk ADMIN.\n");
        return;
    }

    jumlah = muatUsersDariBinary(&daftar, FILE_USERS);
    if (jumlah <= 0 || daftar == NULL) {
        printf("[Error] Gagal memuat daftar user.\n");
        return;
    }

    printf("\n[MANAJEMEN USER & ROLE (RBAC)]\n");
    printf("1. Lihat Daftar Akun\n");
    printf("2. Tambah Akun Kasir / Admin Baru\n");
    pilihan = inputIntRange("Pilihan (1-2): ", 1, 2);

    if (pilihan == 1) {
        printf("\n--------------------------------------------\n");
        printf("%-3s | %-20s | %-8s | %s\n", "No", "Username", "Role", "Status");
        printf("--------------------------------------------\n");
        for (i = 0; i < jumlah; i++) {
            printf("%-3d | %-20s | %-8s | %s\n",
                   i + 1, daftar[i].username, namaRole(daftar[i].role),
                   daftar[i].aktif ? "Aktif" : "Nonaktif");
        }
        printf("--------------------------------------------\n");
        free(daftar);
        return;
    }

    while (1) {
        printf("Masukkan Username Baru : ");
        bacaString(usernameBaru, sizeof(usernameBaru));
        if (strcmp(usernameBaru, "") == 0) {
            printf("[Peringatan] Username tidak boleh kosong.\n");
            continue;
        }
        duplikat = false;
        for (i = 0; i < jumlah; i++) {
            if (strcmp(daftar[i].username, usernameBaru) == 0) {
                duplikat = true;
                break;
            }
        }
        if (duplikat) {
            printf("[Peringatan] Username '%s' sudah terdaftar.\n", usernameBaru);
            continue;
        }
        break;
    }

    while (1) {
        printf("Masukkan Password Baru : ");
        bacaString(passwordBaru, sizeof(passwordBaru));
        if (strlen(passwordBaru) < 4) {
            printf("[Peringatan] Password minimal 4 karakter.\n");
            continue;
        }
        break;
    }

    printf("Pilih Role:\n  1. KASIR\n  2. ADMIN\n");
    roleBaru = inputIntRange("Pilihan Role (1-2): ", ROLE_KASIR, ROLE_ADMIN);

    daftarBaru = (User *)realloc(daftar, (size_t)(jumlah + 1) * sizeof(User));
    if (daftarBaru == NULL) {
        printf("[Error] Gagal mengalokasikan memori untuk user baru.\n");
        free(daftar);
        return;
    }
    daftar = daftarBaru;

    memset(&daftar[jumlah], 0, sizeof(User));
    strncpy(daftar[jumlah].username, usernameBaru, sizeof(daftar[jumlah].username) - 1);
    daftar[jumlah].passwordHash = hashDJB2(passwordBaru);
    daftar[jumlah].role = roleBaru;
    daftar[jumlah].aktif = 1;
    jumlah++;

    if (simpanUsersKeBinary(daftar, jumlah, FILE_USERS)) {
        printf("[Sukses] Akun '%s' dengan role %s berhasil ditambahkan.\n",
               usernameBaru, namaRole(roleBaru));
    }

    free(daftar);
}

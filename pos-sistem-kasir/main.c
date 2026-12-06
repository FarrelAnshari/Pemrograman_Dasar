/*
 * ============================================================================
 * POS SISTEM KASIR & INVENTORI - PROGRAM UTAMA
 * Menggabungkan & Mengembangkan Modul 1-6:
 *   - Struct + malloc/free (alokasi memori dinamis)
 *   - Hash Table + Linked List Separate Chaining (pencarian produk O(1))
 *   - File Binary .dat (fread/fwrite) untuk Produk, User & Transaksi
 *   - Autentikasi Login + Role-Based Access Control (Admin & Kasir)
 *   - Ekspor Laporan Inventori & Transaksi ke CSV (kompatibel Excel)
 * ============================================================================
 */

#include "pos_types.h"
#include "utils.h"
#include "inventory.h"
#include "auth.h"
#include "pos_engine.h"
#include <stdio.h>
#include <string.h>

static void tampilkanBannerUtama(void) {
    printf("================================================================\n");
    printf("       SISTEM KASIR & INVENTORI (POS) - INTEGRASI MODUL 1-6     \n");
    printf("  Arsitektur: Struct, malloc/free, Hash Table, Binary .dat, CSV \n");
    printf("================================================================\n");
}

static void tampilkanMenuUtama(const User *userAktif) {
    bool isAdmin = (userAktif != NULL && userAktif->role == ROLE_ADMIN);

    printf("\n==================== MENU UTAMA POS ====================\n");
    printf("User Aktif: %s | Role: %s\n",
           userAktif != NULL ? userAktif->username : "-",
           userAktif != NULL ? namaRole(userAktif->role) : "-");
    printf("--------------------------------------------------------\n");
    printf(" 1. Transaksi Kasir (POS / Buat Struk)\n");
    printf(" 2. Cari Produk Cepat (Hash Table O(1))\n");
    printf(" 3. Lihat & Urutkan Daftar Inventori\n");
    printf(" 4. Tambah Produk Baru%s\n", isAdmin ? "" : " [Khusus Admin]");
    printf(" 5. Edit Harga / Stok Produk%s\n", isAdmin ? "" : " [Khusus Admin]");
    printf(" 6. Hapus Produk%s\n", isAdmin ? "" : " [Khusus Admin]");
    printf(" 7. Riwayat Transaksi Penjualan\n");
    printf(" 8. Ekspor Laporan ke CSV (Excel)\n");
    printf(" 9. Manajemen User (Kasir/Admin)%s\n", isAdmin ? "" : " [Khusus Admin]");
    printf("10. Ganti Akun (Logout & Login Ulang)\n");
    printf("11. Keluar\n");
    printf("========================================================\n");
}

int main(void) {
    HashTable ht;
    User userAktif;
    int pilihanMenu = 0;
    int modeUrut = 0;

    memset(&userAktif, 0, sizeof(User));
    initHashTable(&ht);

    tampilkanBannerUtama();
    muatInventoriDariBinary(&ht, FILE_PRODUK);

    if (!prosesLogin(&userAktif)) {
        bebaskanHashTable(&ht);
        return 1;
    }

    do {
        tampilkanMenuUtama(&userAktif);
        pilihanMenu = inputIntRange("Pilih menu (1-11): ", 1, 11);

        switch (pilihanMenu) {
            case 1:
                prosesTransaksiPOS(&ht, &userAktif);
                break;

            case 2:
                menuCariProduk(&ht);
                break;

            case 3:
                printf("\nPilih Urutan Tampilan:\n");
                printf("  0. Urutan Hash Table (Asli)\n");
                printf("  1. Urut Nama Produk (A-Z)\n");
                printf("  2. Urut Harga Termurah\n");
                printf("  3. Urut Stok Terendah\n");
                modeUrut = inputIntRange("Pilihan Urut (0-3): ", 0, 3);
                tampilkanSemuaProduk(&ht, modeUrut);
                break;

            case 4:
                if (userAktif.role != ROLE_ADMIN) {
                    printf("[Akses Ditolak] Hanya ADMIN yang dapat menambah produk.\n");
                } else {
                    menuTambahProduk(&ht);
                }
                break;

            case 5:
                if (userAktif.role != ROLE_ADMIN) {
                    printf("[Akses Ditolak] Hanya ADMIN yang dapat mengedit produk.\n");
                } else {
                    menuEditProduk(&ht);
                }
                break;

            case 6:
                if (userAktif.role != ROLE_ADMIN) {
                    printf("[Akses Ditolak] Hanya ADMIN yang dapat menghapus produk.\n");
                } else {
                    menuHapusProduk(&ht);
                }
                break;

            case 7:
                tampilkanRiwayatTransaksi();
                break;

            case 8:
                menuEksporCSV(&ht);
                break;

            case 9:
                menuManajemenUser(&userAktif);
                break;

            case 10:
                printf("\n[Info] Logout dari akun '%s'...\n", userAktif.username);
                if (!prosesLogin(&userAktif)) {
                    pilihanMenu = 11;
                }
                break;

            case 11:
                simpanInventoriKeBinary(&ht, FILE_PRODUK);
                printf("\nData tersimpan aman. Terima kasih telah menggunakan Sistem POS!\n");
                break;

            default:
                printf("[Peringatan] Pilihan tidak valid.\n");
                break;
        }
    } while (pilihanMenu != 11);

    bebaskanHashTable(&ht);
    return 0;
}

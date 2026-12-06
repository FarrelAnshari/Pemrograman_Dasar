/*
 * ============================================================================
 * POS SISTEM KASIR & INVENTORI - DEFINISI TIPE DATA & KONSTANTA
 * Evolusi Terpadu Modul 1-6: Struct, Enum, Hash Table, Linked List & Binary
 * ============================================================================
 */

#ifndef POS_TYPES_H
#define POS_TYPES_H

#include <stdbool.h>

#define HASH_TABLE_SIZE    64
#define PPN_RATE           0.11
#define DISKON_MEMBER_RATE 0.05
#define DISKON_MIN_BELANJA 200000.0
#define MAX_LOGIN_ATTEMPTS 3

#define FILE_PRODUK        "data_produk.dat"
#define FILE_USERS         "data_users.dat"
#define FILE_TRANSAKSI     "data_transaksi.dat"
#define FILE_CSV_INVENTORI "laporan_inventori.csv"
#define FILE_CSV_TRANSAKSI "laporan_transaksi.csv"

#define MAGIC_PRODUK       0x50524F44UL
#define MAGIC_USERS        0x55535253UL

/* [Modul 3] Enum untuk Role Akses (RBAC) dan Kategori Produk */
enum UserRole {
    ROLE_KASIR = 1,
    ROLE_ADMIN = 2
};

enum KategoriProduk {
    KAT_MAKANAN = 1,
    KAT_MINUMAN,
    KAT_ELEKTRONIK,
    KAT_ATK
};

/* Node Linked List untuk bucket Hash Table (disimpan dinamis via malloc/free) */
typedef struct Produk {
    char sku[20];
    char nama[60];
    int kategori;
    double harga;
    int stok;
    struct Produk *next;
} Produk;

/* Record serializable untuk file binary .dat (tanpa pointer mentah) */
typedef struct ProdukRecord {
    char sku[20];
    char nama[60];
    int kategori;
    double harga;
    int stok;
} ProdukRecord;

/* Struktur Hash Table dengan Separate Chaining */
typedef struct HashTable {
    Produk *buckets[HASH_TABLE_SIZE];
    int jumlahProduk;
} HashTable;

/* Struktur Akun Pengguna untuk Login + RBAC */
typedef struct User {
    char username[30];
    unsigned long passwordHash;
    int role;
    int aktif;
} User;

/* Node Linked List dinamis untuk Keranjang Belanja POS */
typedef struct ItemKeranjang {
    char sku[20];
    char nama[60];
    double hargaSatuan;
    int qty;
    double subtotal;
    struct ItemKeranjang *next;
} ItemKeranjang;

/* Record Transaksi Penjualan untuk log binary .dat & ekspor CSV */
typedef struct Transaksi {
    int idTransaksi;
    char tanggal[20];
    char kasir[30];
    int jumlahItem;
    double subtotal;
    double diskon;
    double pajak;
    double totalBayar;
    double uangDibayar;
    double kembalian;
} Transaksi;

#endif /* POS_TYPES_H */

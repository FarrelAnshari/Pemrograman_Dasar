/*
 * ============================================================================
 * POS SISTEM KASIR & INVENTORI - HEADER MANAJEMEN INVENTORI (HASH TABLE)
 * ============================================================================
 */

#ifndef INVENTORY_H
#define INVENTORY_H

#include "pos_types.h"

void initHashTable(HashTable *ht);
void bebaskanHashTable(HashTable *ht);
unsigned int hitungIndeksHash(const char *sku);

Produk *cariProduk(const HashTable *ht, const char *sku);
bool tambahProduk(HashTable *ht, const ProdukRecord *rec);
bool hapusProduk(HashTable *ht, const char *sku);

/* Fungsi rekursif menghitung total nilai aset pada satu bucket linked list */
double hitungNilaiBucketRekursif(const Produk *node);
double hitungTotalNilaiInventori(const HashTable *ht);

/* Helper pengumpulan & pengurutan pointer produk (alokasi dinamis) */
Produk **kumpulkanProduk(const HashTable *ht, int *jumlahOut);
void urutkanDaftarProduk(Produk **daftar, int jumlah, int modeUrut);

/* Penyimpanan permanen file binary (.dat) */
bool simpanInventoriKeBinary(const HashTable *ht, const char *filename);
int muatInventoriDariBinary(HashTable *ht, const char *filename);

/* Antarmuka menu inventori */
void tampilkanSemuaProduk(const HashTable *ht, int modeUrut);
void menuCariProduk(const HashTable *ht);
void menuTambahProduk(HashTable *ht);
void menuEditProduk(HashTable *ht);
void menuHapusProduk(HashTable *ht);

#endif /* INVENTORY_H */

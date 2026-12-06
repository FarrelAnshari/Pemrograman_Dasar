/*
 * ============================================================================
 * POS SISTEM KASIR & INVENTORI - HASH TABLE, LINKED LIST & BINARY (.dat)
 * ============================================================================
 */

#include "inventory.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void initHashTable(HashTable *ht) {
    int i = 0;
    if (ht == NULL) {
        return;
    }
    for (i = 0; i < HASH_TABLE_SIZE; i++) {
        ht->buckets[i] = NULL;
    }
    ht->jumlahProduk = 0;
}

void bebaskanHashTable(HashTable *ht) {
    int i = 0;
    Produk *curr = NULL;
    Produk *nextNode = NULL;

    if (ht == NULL) {
        return;
    }

    for (i = 0; i < HASH_TABLE_SIZE; i++) {
        curr = ht->buckets[i];
        while (curr != NULL) {
            nextNode = curr->next;
            free(curr);
            curr = nextNode;
        }
        ht->buckets[i] = NULL;
    }
    ht->jumlahProduk = 0;
}

unsigned int hitungIndeksHash(const char *sku) {
    return (unsigned int)(hashDJB2(sku) % (unsigned long)HASH_TABLE_SIZE);
}

/* Pencarian O(1) rata-rata pada Hash Table dengan separate chaining */
Produk *cariProduk(const HashTable *ht, const char *sku) {
    unsigned int idx = 0;
    Produk *curr = NULL;

    if (ht == NULL || sku == NULL) {
        return NULL;
    }

    idx = hitungIndeksHash(sku);
    curr = ht->buckets[idx];
    while (curr != NULL) {
        if (strcmp(curr->sku, sku) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

bool tambahProduk(HashTable *ht, const ProdukRecord *rec) {
    unsigned int idx = 0;
    Produk *nodeBaru = NULL;

    if (ht == NULL || rec == NULL || strcmp(rec->sku, "") == 0) {
        return false;
    }
    if (cariProduk(ht, rec->sku) != NULL) {
        return false;
    }

    nodeBaru = (Produk *)malloc(sizeof(Produk));
    if (nodeBaru == NULL) {
        printf("[Error] Alokasi memori malloc gagal untuk produk baru.\n");
        return false;
    }

    strncpy(nodeBaru->sku, rec->sku, sizeof(nodeBaru->sku) - 1);
    nodeBaru->sku[sizeof(nodeBaru->sku) - 1] = '\0';

    strncpy(nodeBaru->nama, rec->nama, sizeof(nodeBaru->nama) - 1);
    nodeBaru->nama[sizeof(nodeBaru->nama) - 1] = '\0';

    nodeBaru->kategori = rec->kategori;
    nodeBaru->harga = rec->harga;
    nodeBaru->stok = rec->stok;

    idx = hitungIndeksHash(nodeBaru->sku);
    nodeBaru->next = ht->buckets[idx];
    ht->buckets[idx] = nodeBaru;
    ht->jumlahProduk++;
    return true;
}

bool hapusProduk(HashTable *ht, const char *sku) {
    unsigned int idx = 0;
    Produk *curr = NULL;
    Produk *prev = NULL;

    if (ht == NULL || sku == NULL) {
        return false;
    }

    idx = hitungIndeksHash(sku);
    curr = ht->buckets[idx];

    while (curr != NULL) {
        if (strcmp(curr->sku, sku) == 0) {
            if (prev == NULL) {
                ht->buckets[idx] = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            ht->jumlahProduk--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

/* [Modul 6] Rekursif menelusuri linked list di satu bucket untuk total aset */
double hitungNilaiBucketRekursif(const Produk *node) {
    if (node == NULL) {
        return 0.0;
    }
    return (node->harga * (double)node->stok) + hitungNilaiBucketRekursif(node->next);
}

double hitungTotalNilaiInventori(const HashTable *ht) {
    double total = 0.0;
    int i = 0;

    if (ht == NULL) {
        return 0.0;
    }
    for (i = 0; i < HASH_TABLE_SIZE; i++) {
        total += hitungNilaiBucketRekursif(ht->buckets[i]);
    }
    return total;
}

/* Kumpulkan seluruh pointer Produk ke array dinamis (pemanggil wajib free()) */
Produk **kumpulkanProduk(const HashTable *ht, int *jumlahOut) {
    Produk **daftar = NULL;
    Produk *curr = NULL;
    int i = 0;
    int idx = 0;

    if (jumlahOut != NULL) {
        *jumlahOut = 0;
    }
    if (ht == NULL || ht->jumlahProduk <= 0) {
        return NULL;
    }

    daftar = (Produk **)malloc((size_t)ht->jumlahProduk * sizeof(Produk *));
    if (daftar == NULL) {
        printf("[Error] Gagal mengalokasikan memori daftar produk.\n");
        return NULL;
    }

    for (i = 0; i < HASH_TABLE_SIZE; i++) {
        curr = ht->buckets[i];
        while (curr != NULL && idx < ht->jumlahProduk) {
            daftar[idx++] = curr;
            curr = curr->next;
        }
    }

    if (jumlahOut != NULL) {
        *jumlahOut = idx;
    }
    return daftar;
}

/* modeUrut: 0 = Tanpa Urut, 1 = Nama A-Z, 2 = Harga Termurah, 3 = Stok Terendah */
void urutkanDaftarProduk(Produk **daftar, int jumlah, int modeUrut) {
    int i = 0;
    int j = 0;
    bool perluTukar = false;
    Produk *temp = NULL;

    if (daftar == NULL || jumlah <= 1 || modeUrut == 0) {
        return;
    }

    for (i = 0; i < jumlah - 1; i++) {
        for (j = 0; j < jumlah - 1 - i; j++) {
            perluTukar = false;
            if (modeUrut == 1) {
                perluTukar = (strcmp(daftar[j]->nama, daftar[j + 1]->nama) > 0);
            } else if (modeUrut == 2) {
                perluTukar = (daftar[j]->harga > daftar[j + 1]->harga);
            } else if (modeUrut == 3) {
                perluTukar = (daftar[j]->stok > daftar[j + 1]->stok);
            }

            if (perluTukar) {
                temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }
}

bool simpanInventoriKeBinary(const HashTable *ht, const char *filename) {
    FILE *fp = NULL;
    unsigned long magic = MAGIC_PRODUK;
    int total = 0;
    int i = 0;
    Produk *curr = NULL;
    ProdukRecord rec;

    if (ht == NULL || filename == NULL) {
        return false;
    }

    fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("[Error] Gagal membuka %s untuk menulis data binary.\n", filename);
        return false;
    }

    total = ht->jumlahProduk;
    if (fwrite(&magic, sizeof(unsigned long), 1, fp) != 1 ||
        fwrite(&total, sizeof(int), 1, fp) != 1) {
        printf("[Error] Gagal menulis header binary %s.\n", filename);
        fclose(fp);
        return false;
    }

    for (i = 0; i < HASH_TABLE_SIZE; i++) {
        curr = ht->buckets[i];
        while (curr != NULL) {
            memset(&rec, 0, sizeof(ProdukRecord));
            strncpy(rec.sku, curr->sku, sizeof(rec.sku) - 1);
            strncpy(rec.nama, curr->nama, sizeof(rec.nama) - 1);
            rec.kategori = curr->kategori;
            rec.harga = curr->harga;
            rec.stok = curr->stok;

            if (fwrite(&rec, sizeof(ProdukRecord), 1, fp) != 1) {
                printf("[Error] Gagal menulis record produk ke %s.\n", filename);
                fclose(fp);
                return false;
            }
            curr = curr->next;
        }
    }

    fclose(fp);
    return true;
}

static void isiDataAwalProduk(HashTable *ht) {
    ProdukRecord sampel[5] = {
        {"MKN001", "Roti Gandum Artisan", KAT_MAKANAN, 22000.0, 25},
        {"MNM001", "Kopi Arabika Kaleng", KAT_MINUMAN, 15000.0, 40},
        {"ELK001", "Kabel USB-C Fast Charge", KAT_ELEKTRONIK, 85000.0, 15},
        {"ATK001", "Buku Catatan A5 Hardcover", KAT_ATK, 35000.0, 30},
        {"MKN002", "Cokelat Hitam 70%", KAT_MAKANAN, 28000.0, 20}
    };
    int i = 0;

    for (i = 0; i < 5; i++) {
        tambahProduk(ht, &sampel[i]);
    }
}

int muatInventoriDariBinary(HashTable *ht, const char *filename) {
    FILE *fp = NULL;
    unsigned long magic = 0UL;
    int jumlah = 0;
    int i = 0;
    ProdukRecord rec;

    if (ht == NULL || filename == NULL) {
        return 0;
    }

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        /* Pertama kali dijalankan: seed data awal & simpan ke file .dat */
        isiDataAwalProduk(ht);
        simpanInventoriKeBinary(ht, filename);
        printf("[Info] File %s belum ada. %d produk sampel awal berhasil dibuat.\n",
               filename, ht->jumlahProduk);
        return ht->jumlahProduk;
    }

    if (fread(&magic, sizeof(unsigned long), 1, fp) != 1 ||
        fread(&jumlah, sizeof(int), 1, fp) != 1 ||
        magic != MAGIC_PRODUK || jumlah < 0) {
        printf("[Peringatan] Format file %s tidak valid atau rusak.\n", filename);
        fclose(fp);
        return 0;
    }

    for (i = 0; i < jumlah; i++) {
        if (fread(&rec, sizeof(ProdukRecord), 1, fp) != 1) {
            break;
        }
        rec.sku[sizeof(rec.sku) - 1] = '\0';
        rec.nama[sizeof(rec.nama) - 1] = '\0';
        tambahProduk(ht, &rec);
    }

    fclose(fp);
    return ht->jumlahProduk;
}

void tampilkanSemuaProduk(const HashTable *ht, int modeUrut) {
    int jumlah = 0;
    Produk **daftar = NULL;
    int i = 0;
    double totalAset = 0.0;

    if (ht == NULL || ht->jumlahProduk == 0) {
        printf("\n[Info] Inventori masih kosong.\n");
        return;
    }

    daftar = kumpulkanProduk(ht, &jumlah);
    if (daftar == NULL) {
        return;
    }

    urutkanDaftarProduk(daftar, jumlah, modeUrut);
    totalAset = hitungTotalNilaiInventori(ht);

    printf("\n================================================================================================\n");
    printf("%-3s | %-10s | %-28s | %-11s | %12s | %6s | %14s\n",
           "No", "SKU", "Nama Produk", "Kategori", "Harga (Rp)", "Stok", "Nilai Aset");
    printf("------------------------------------------------------------------------------------------------\n");

    for (i = 0; i < jumlah; i++) {
        printf("%-3d | %-10s | %-28s | %-11s | %12.2f | %6d | %14.2f\n",
               i + 1,
               daftar[i]->sku,
               daftar[i]->nama,
               namaKategori(daftar[i]->kategori),
               daftar[i]->harga,
               daftar[i]->stok,
               daftar[i]->harga * (double)daftar[i]->stok);
    }

    printf("------------------------------------------------------------------------------------------------\n");
    printf("Total Produk: %d | Hash Table Size: %d buckets | Total Nilai Aset: Rp %.2f\n",
           jumlah, HASH_TABLE_SIZE, totalAset);
    printf("================================================================================================\n");

    free(daftar);
}

void menuCariProduk(const HashTable *ht) {
    char sku[20];
    Produk *p = NULL;
    unsigned int bucket = 0;

    printf("\n[CARI PRODUK CEPAT - HASH TABLE O(1)]\n");
    printf("Masukkan SKU Produk: ");
    bacaString(sku, sizeof(sku));

    if (strcmp(sku, "") == 0) {
        printf("[Peringatan] SKU tidak boleh kosong.\n");
        return;
    }

    bucket = hitungIndeksHash(sku);
    p = cariProduk(ht, sku);

    if (p == NULL) {
        printf("[Info] Produk dengan SKU '%s' tidak ditemukan (Bucket #%u).\n", sku, bucket);
        return;
    }

    printf("\n--- DETAIL PRODUK DITEMUKAN ---\n");
    printf("SKU          : %s\n", p->sku);
    printf("Nama Produk  : %s\n", p->nama);
    printf("Kategori     : %s\n", namaKategori(p->kategori));
    printf("Harga Satuan : Rp %.2f\n", p->harga);
    printf("Stok Tersedia: %d unit\n", p->stok);
    printf("Lokasi Hash  : Bucket #%u | Alamat Memori: %p\n", bucket, (void *)p);
}

void menuTambahProduk(HashTable *ht) {
    ProdukRecord rec;
    memset(&rec, 0, sizeof(ProdukRecord));

    printf("\n[TAMBAH PRODUK BARU KE INVENTORI]\n");
    while (1) {
        printf("Masukkan SKU Unik (misal ELK002) : ");
        bacaString(rec.sku, sizeof(rec.sku));
        if (strcmp(rec.sku, "") == 0) {
            printf("[Peringatan] SKU tidak boleh kosong.\n");
            continue;
        }
        if (cariProduk(ht, rec.sku) != NULL) {
            printf("[Peringatan] SKU '%s' sudah terdaftar! Gunakan SKU lain.\n", rec.sku);
            continue;
        }
        break;
    }

    while (1) {
        printf("Masukkan Nama Produk             : ");
        bacaString(rec.nama, sizeof(rec.nama));
        if (strcmp(rec.nama, "") == 0) {
            printf("[Peringatan] Nama produk tidak boleh kosong.\n");
            continue;
        }
        break;
    }

    printf("Pilih Kategori:\n");
    printf("  1. Makanan\n  2. Minuman\n  3. Elektronik\n  4. ATK\n");
    rec.kategori = inputIntRange("Pilihan Kategori (1-4)         : ", KAT_MAKANAN, KAT_ATK);
    rec.harga = inputDoubleMin("Masukkan Harga Satuan (Rp)       : ", 0.0);
    rec.stok = inputIntRange("Masukkan Stok Awal (0-100000)    : ", 0, 100000);

    if (tambahProduk(ht, &rec)) {
        if (simpanInventoriKeBinary(ht, FILE_PRODUK)) {
            printf("[Sukses] Produk '%s' (%s) berhasil ditambahkan & disimpan ke %s.\n",
                   rec.nama, rec.sku, FILE_PRODUK);
        }
    }
}

void menuEditProduk(HashTable *ht) {
    char sku[20];
    Produk *p = NULL;

    printf("\n[EDIT HARGA / STOK PRODUK]\n");
    printf("Masukkan SKU Produk yang akan diubah: ");
    bacaString(sku, sizeof(sku));

    p = cariProduk(ht, sku);
    if (p == NULL) {
        printf("[Error] Produk dengan SKU '%s' tidak ditemukan.\n", sku);
        return;
    }

    printf("Data saat ini -> Nama: %s | Harga: Rp %.2f | Stok: %d\n",
           p->nama, p->harga, p->stok);

    p->harga = inputDoubleMin("Masukkan Harga Baru (Rp)    : ", 0.0);
    p->stok = inputIntRange("Masukkan Stok Baru (0-100000): ", 0, 100000);

    if (simpanInventoriKeBinary(ht, FILE_PRODUK)) {
        printf("[Sukses] Data produk '%s' (%s) berhasil diperbarui.\n", p->nama, p->sku);
    }
}

void menuHapusProduk(HashTable *ht) {
    char sku[20];
    Produk *p = NULL;
    char konfirmasi[10];

    printf("\n[HAPUS PRODUK DARI INVENTORI]\n");
    printf("Masukkan SKU Produk yang akan dihapus: ");
    bacaString(sku, sizeof(sku));

    p = cariProduk(ht, sku);
    if (p == NULL) {
        printf("[Error] Produk dengan SKU '%s' tidak ditemukan.\n", sku);
        return;
    }

    printf("Yakin ingin menghapus '%s' (%s)? (y/n): ", p->nama, p->sku);
    bacaString(konfirmasi, sizeof(konfirmasi));

    if (konfirmasi[0] != 'y' && konfirmasi[0] != 'Y') {
        printf("[Info] Penghapusan dibatalkan.\n");
        return;
    }

    if (hapusProduk(ht, sku)) {
        if (simpanInventoriKeBinary(ht, FILE_PRODUK)) {
            printf("[Sukses] Produk dengan SKU '%s' berhasil dihapus.\n", sku);
        }
    }
}

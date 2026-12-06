/*
 * ============================================================================
 * POS SISTEM KASIR & INVENTORI - HEADER MESIN KASIR & EKSPOR CSV
 * ============================================================================
 */

#ifndef POS_ENGINE_H
#define POS_ENGINE_H

#include "pos_types.h"

bool tambahKeKeranjang(ItemKeranjang **head, const Produk *prod, int qty);
int cariQtyDiKeranjang(const ItemKeranjang *head, const char *sku);
void bebaskanKeranjang(ItemKeranjang **head);
double hitungSubtotalKeranjangRekursif(const ItemKeranjang *node);
int hitungTotalQtyKeranjang(const ItemKeranjang *head);

int dapatkanIdTransaksiBerikutnya(const char *filename);
bool simpanTransaksiKeBinary(const Transaksi *trx, const char *filename);
void cetakStruk(const Transaksi *trx, const ItemKeranjang *keranjang);

void prosesTransaksiPOS(HashTable *ht, const User *kasir);
void tampilkanRiwayatTransaksi(void);

bool eksporInventoriCSV(const HashTable *ht, const char *filename);
bool eksporTransaksiCSV(const char *filename);
void menuEksporCSV(const HashTable *ht);

#endif /* POS_ENGINE_H */

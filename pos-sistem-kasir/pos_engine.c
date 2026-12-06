/*
 * ============================================================================
 * POS SISTEM KASIR & INVENTORI - MESIN KASIR, LOG BINARY & EKSPOR CSV
 * ============================================================================
 */

#include "pos_engine.h"
#include "inventory.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool tambahKeKeranjang(ItemKeranjang **head, const Produk *prod, int qty) {
    ItemKeranjang *curr = NULL;
    ItemKeranjang *nodeBaru = NULL;

    if (head == NULL || prod == NULL || qty <= 0) {
        return false;
    }

    curr = *head;
    while (curr != NULL) {
        if (strcmp(curr->sku, prod->sku) == 0) {
            curr->qty += qty;
            curr->subtotal = (double)curr->qty * curr->hargaSatuan;
            return true;
        }
        curr = curr->next;
    }

    nodeBaru = (ItemKeranjang *)malloc(sizeof(ItemKeranjang));
    if (nodeBaru == NULL) {
        printf("[Error] Alokasi memori keranjang gagal.\n");
        return false;
    }

    strncpy(nodeBaru->sku, prod->sku, sizeof(nodeBaru->sku) - 1);
    nodeBaru->sku[sizeof(nodeBaru->sku) - 1] = '\0';

    strncpy(nodeBaru->nama, prod->nama, sizeof(nodeBaru->nama) - 1);
    nodeBaru->nama[sizeof(nodeBaru->nama) - 1] = '\0';

    nodeBaru->hargaSatuan = prod->harga;
    nodeBaru->qty = qty;
    nodeBaru->subtotal = (double)qty * prod->harga;
    nodeBaru->next = *head;
    *head = nodeBaru;
    return true;
}

int cariQtyDiKeranjang(const ItemKeranjang *head, const char *sku) {
    const ItemKeranjang *curr = head;
    while (curr != NULL) {
        if (strcmp(curr->sku, sku) == 0) {
            return curr->qty;
        }
        curr = curr->next;
    }
    return 0;
}

void bebaskanKeranjang(ItemKeranjang **head) {
    ItemKeranjang *curr = NULL;
    ItemKeranjang *nextNode = NULL;

    if (head == NULL) {
        return;
    }

    curr = *head;
    while (curr != NULL) {
        nextNode = curr->next;
        free(curr);
        curr = nextNode;
    }
    *head = NULL;
}

/* [Modul 6] Rekursif menghitung subtotal seluruh item di keranjang */
double hitungSubtotalKeranjangRekursif(const ItemKeranjang *node) {
    if (node == NULL) {
        return 0.0;
    }
    return node->subtotal + hitungSubtotalKeranjangRekursif(node->next);
}

int hitungTotalQtyKeranjang(const ItemKeranjang *head) {
    int total = 0;
    const ItemKeranjang *curr = head;
    while (curr != NULL) {
        total += curr->qty;
        curr = curr->next;
    }
    return total;
}

int dapatkanIdTransaksiBerikutnya(const char *filename) {
    FILE *fp = NULL;
    Transaksi trx;
    int count = 0;

    if (filename == NULL) {
        return 1;
    }

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        return 1;
    }

    while (fread(&trx, sizeof(Transaksi), 1, fp) == 1) {
        count++;
    }

    fclose(fp);
    return count + 1;
}

bool simpanTransaksiKeBinary(const Transaksi *trx, const char *filename) {
    FILE *fp = NULL;

    if (trx == NULL || filename == NULL) {
        return false;
    }

    fp = fopen(filename, "ab");
    if (fp == NULL) {
        printf("[Error] Gagal membuka %s untuk menyimpan transaksi.\n", filename);
        return false;
    }

    if (fwrite(trx, sizeof(Transaksi), 1, fp) != 1) {
        printf("[Error] Gagal menulis record transaksi ke %s.\n", filename);
        fclose(fp);
        return false;
    }

    fclose(fp);
    return true;
}

void cetakStruk(const Transaksi *trx, const ItemKeranjang *keranjang) {
    const ItemKeranjang *curr = keranjang;

    if (trx == NULL) {
        return;
    }

    printf("\n========================================================\n");
    printf("               STRUK PEMBAYARAN RESMI POS               \n");
    printf("========================================================\n");
    printf("No. Transaksi : TRX-%04d\n", trx->idTransaksi);
    printf("Tanggal       : %s\n", trx->tanggal);
    printf("Kasir         : %s\n", trx->kasir);
    printf("--------------------------------------------------------\n");
    printf("%-24s %4s %11s %13s\n", "Item", "Qty", "Harga", "Subtotal");
    printf("--------------------------------------------------------\n");

    while (curr != NULL) {
        printf("%-24.24s %4d %11.2f %13.2f\n",
               curr->nama, curr->qty, curr->hargaSatuan, curr->subtotal);
        curr = curr->next;
    }

    printf("--------------------------------------------------------\n");
    printf("Total Item    : %d pcs\n", trx->jumlahItem);
    printf("Subtotal      : Rp %14.2f\n", trx->subtotal);
    printf("Diskon        : Rp %14.2f\n", trx->diskon);
    printf("PPN (11%%)     : Rp %14.2f\n", trx->pajak);
    printf("TOTAL BAYAR   : Rp %14.2f\n", trx->totalBayar);
    printf("Uang Dibayar  : Rp %14.2f\n", trx->uangDibayar);
    printf("Kembalian     : Rp %14.2f\n", trx->kembalian);
    printf("========================================================\n");
    printf("       Terima kasih atas kunjungan Anda!                \n");
    printf("========================================================\n");
}

void prosesTransaksiPOS(HashTable *ht, const User *kasir) {
    ItemKeranjang *keranjang = NULL;
    ItemKeranjang *curr = NULL;
    Produk *prod = NULL;
    Transaksi trx;
    char inputSku[20];
    char inputMember[10];
    int qty = 0;
    int sudahDiKeranjang = 0;
    int sisaStok = 0;
    double subtotal = 0.0;
    double diskon = 0.0;
    double dpp = 0.0;
    double pajak = 0.0;
    double totalBayar = 0.0;
    double uangBayar = 0.0;
    bool isMember = false;
    bool dibatalkan = false;

    if (ht == NULL || kasir == NULL) {
        return;
    }
    if (ht->jumlahProduk == 0) {
        printf("\n[Info] Tidak ada produk di inventori. Tambahkan produk terlebih dahulu.\n");
        return;
    }

    printf("\n==================== TRANSAKSI KASIR (POS) ====================\n");
    printf("Ketik SKU produk untuk menambah ke keranjang.\n");
    printf("Ketik 'SELESAI' untuk lanjut ke pembayaran, atau 'BATAL' untuk batal.\n");

    while (1) {
        printf("\nMasukkan SKU Produk (atau SELESAI/BATAL): ");
        bacaString(inputSku, sizeof(inputSku));

        if (strcmp(inputSku, "SELESAI") == 0 || strcmp(inputSku, "selesai") == 0) {
            break;
        }
        if (strcmp(inputSku, "BATAL") == 0 || strcmp(inputSku, "batal") == 0) {
            printf("[Info] Transaksi dibatalkan.\n");
            bebaskanKeranjang(&keranjang);
            return;
        }

        prod = cariProduk(ht, inputSku);
        if (prod == NULL) {
            printf("[Peringatan] SKU '%s' tidak ditemukan di Hash Table!\n", inputSku);
            continue;
        }

        sudahDiKeranjang = cariQtyDiKeranjang(keranjang, prod->sku);
        sisaStok = prod->stok - sudahDiKeranjang;

        if (sisaStok <= 0) {
            printf("[Peringatan] Stok '%s' habis atau sudah seluruhnya di keranjang.\n", prod->nama);
            continue;
        }

        printf("Produk: %s | Harga: Rp %.2f | Stok tersisa: %d\n",
               prod->nama, prod->harga, sisaStok);
        qty = inputIntRange("Masukkan Jumlah Beli (0 untuk batal item): ", 0, sisaStok);
        if (qty == 0) {
            continue;
        }

        if (tambahKeKeranjang(&keranjang, prod, qty)) {
            printf("[+] %dx %s ditambahkan ke keranjang.\n", qty, prod->nama);
        }
    }

    if (keranjang == NULL) {
        printf("[Info] Keranjang masih kosong. Tidak ada transaksi diproses.\n");
        return;
    }

    subtotal = hitungSubtotalKeranjangRekursif(keranjang);

    printf("\nApakah pelanggan memiliki Kartu Member? (y/n): ");
    bacaString(inputMember, sizeof(inputMember));
    isMember = (inputMember[0] == 'y' || inputMember[0] == 'Y');

    /* [Modul 3] Nested If untuk perhitungan diskon Member & minimum belanja */
    if (isMember) {
        if (subtotal >= DISKON_MIN_BELANJA) {
            diskon = subtotal * (DISKON_MEMBER_RATE * 2.0); /* Member + Belanja >= 200rb: 10% */
        } else {
            diskon = subtotal * DISKON_MEMBER_RATE;         /* Member saja: 5% */
        }
    } else {
        if (subtotal >= DISKON_MIN_BELANJA) {
            diskon = subtotal * DISKON_MEMBER_RATE;         /* Non-member belanja >= 200rb: 5% */
        } else {
            diskon = 0.0;
        }
    }

    dpp = subtotal - diskon;
    pajak = dpp * PPN_RATE;
    totalBayar = dpp + pajak;

    printf("\n--- RINGKASAN TAGIHAN ---\n");
    printf("Subtotal      : Rp %.2f\n", subtotal);
    printf("Diskon        : Rp %.2f\n", diskon);
    printf("PPN (11%%)     : Rp %.2f\n", pajak);
    printf("Total Tagihan : Rp %.2f\n", totalBayar);

    /* [Modul 3 & 4] Loop pembayaran menangani uang kurang, lebih, atau pas */
    while (1) {
        printf("Masukkan Uang Dibayar (-1 untuk batalkan transaksi): Rp ");
        if (scanf("%lf", &uangBayar) != 1) {
            bersihkanBuffer();
            printf("[Peringatan] Input nominal harus berupa angka.\n");
            continue;
        }
        bersihkanBuffer();

        if (uangBayar < 0.0) {
            dibatalkan = true;
            break;
        }
        if (uangBayar + 0.005 < totalBayar) {
            printf("[Kurang] Uang kurang Rp %.2f! Silakan masukkan nominal yang cukup.\n",
                   totalBayar - uangBayar);
            continue;
        }
        break;
    }

    if (dibatalkan) {
        printf("[Info] Transaksi dibatalkan sebelum pembayaran.\n");
        bebaskanKeranjang(&keranjang);
        return;
    }

    if (uangBayar - totalBayar > 0.005) {
        printf("[Lunas] Kembalian pelanggan: Rp %.2f\n", uangBayar - totalBayar);
    } else {
        uangBayar = totalBayar;
        printf("[Lunas] Uang pas. Terima kasih!\n");
    }

    /* Kurangi stok di Hash Table */
    curr = keranjang;
    while (curr != NULL) {
        prod = cariProduk(ht, curr->sku);
        if (prod != NULL) {
            prod->stok -= curr->qty;
            if (prod->stok < 0) {
                prod->stok = 0;
            }
        }
        curr = curr->next;
    }

    memset(&trx, 0, sizeof(Transaksi));
    trx.idTransaksi = dapatkanIdTransaksiBerikutnya(FILE_TRANSAKSI);
    dapatkanWaktuSekarang(trx.tanggal, sizeof(trx.tanggal));
    strncpy(trx.kasir, kasir->username, sizeof(trx.kasir) - 1);
    trx.jumlahItem = hitungTotalQtyKeranjang(keranjang);
    trx.subtotal = subtotal;
    trx.diskon = diskon;
    trx.pajak = pajak;
    trx.totalBayar = totalBayar;
    trx.uangDibayar = uangBayar;
    trx.kembalian = (uangBayar - totalBayar > 0.005) ? (uangBayar - totalBayar) : 0.0;

    if (!simpanInventoriKeBinary(ht, FILE_PRODUK)) {
        printf("[Peringatan] Gagal memperbarui file inventori %s.\n", FILE_PRODUK);
    }
    if (!simpanTransaksiKeBinary(&trx, FILE_TRANSAKSI)) {
        printf("[Peringatan] Gagal mencatat transaksi ke %s.\n", FILE_TRANSAKSI);
    }
    cetakStruk(&trx, keranjang);
    bebaskanKeranjang(&keranjang);
}

void tampilkanRiwayatTransaksi(void) {
    FILE *fp = fopen(FILE_TRANSAKSI, "rb");
    Transaksi trx;
    int count = 0;
    double totalOmzet = 0.0;

    if (fp == NULL) {
        printf("\n[Info] Belum ada riwayat transaksi (%s belum dibuat).\n", FILE_TRANSAKSI);
        return;
    }

    printf("\n==================================================================================================\n");
    printf("%-8s | %-19s | %-12s | %5s | %12s | %10s | %13s\n",
           "ID Trx", "Tanggal", "Kasir", "Item", "Subtotal", "PPN (11%)", "Total Bayar");
    printf("--------------------------------------------------------------------------------------------------\n");

    while (fread(&trx, sizeof(Transaksi), 1, fp) == 1) {
        printf("TRX-%04d | %-19s | %-12s | %5d | %12.2f | %10.2f | %13.2f\n",
               trx.idTransaksi, trx.tanggal, trx.kasir, trx.jumlahItem,
               trx.subtotal, trx.pajak, trx.totalBayar);
        totalOmzet += trx.totalBayar;
        count++;
    }

    fclose(fp);

    if (count == 0) {
        printf("Belum ada transaksi tercatat.\n");
    } else {
        printf("--------------------------------------------------------------------------------------------------\n");
        printf("Total Transaksi: %d | Total Omzet Penjualan: Rp %.2f\n", count, totalOmzet);
    }
    printf("==================================================================================================\n");
}

bool eksporInventoriCSV(const HashTable *ht, const char *filename) {
    FILE *fp = NULL;
    Produk **daftar = NULL;
    int jumlah = 0;
    int i = 0;

    if (ht == NULL || filename == NULL) {
        return false;
    }

    fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("[Error] Gagal membuat file CSV %s.\n", filename);
        return false;
    }

    /* UTF-8 BOM agar Microsoft Excel langsung membaca karakter & kolom dengan benar */
    fprintf(fp, "\xEF\xBB\xBF");
    fprintf(fp, "SKU,Nama_Produk,Kategori,Harga,Stok,Total_Nilai\n");

    daftar = kumpulkanProduk(ht, &jumlah);
    if (daftar != NULL) {
        urutkanDaftarProduk(daftar, jumlah, 1);
        for (i = 0; i < jumlah; i++) {
            tulisFieldCSV(fp, daftar[i]->sku);
            fputc(',', fp);
            tulisFieldCSV(fp, daftar[i]->nama);
            fputc(',', fp);
            tulisFieldCSV(fp, namaKategori(daftar[i]->kategori));
            fprintf(fp, ",%.2f,%d,%.2f\n",
                    daftar[i]->harga,
                    daftar[i]->stok,
                    daftar[i]->harga * (double)daftar[i]->stok);
        }
        free(daftar);
    }

    fclose(fp);
    printf("[Sukses] Laporan inventori berhasil diekspor ke '%s' (%d produk).\n",
           filename, jumlah);
    return true;
}

bool eksporTransaksiCSV(const char *filename) {
    FILE *fpIn = NULL;
    FILE *fpOut = NULL;
    Transaksi trx;
    int count = 0;

    if (filename == NULL) {
        return false;
    }

    fpOut = fopen(filename, "wb");
    if (fpOut == NULL) {
        printf("[Error] Gagal membuat file CSV %s.\n", filename);
        return false;
    }

    fprintf(fpOut, "\xEF\xBB\xBF");
    fprintf(fpOut, "ID_Transaksi,Tanggal,Kasir,Jumlah_Item,Subtotal,Diskon,Pajak_PPN,Total_Bayar,Uang_Dibayar,Kembalian\n");

    fpIn = fopen(FILE_TRANSAKSI, "rb");
    if (fpIn != NULL) {
        while (fread(&trx, sizeof(Transaksi), 1, fpIn) == 1) {
            fprintf(fpOut, "TRX-%04d,", trx.idTransaksi);
            tulisFieldCSV(fpOut, trx.tanggal);
            fputc(',', fpOut);
            tulisFieldCSV(fpOut, trx.kasir);
            fprintf(fpOut, ",%d,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f\n",
                    trx.jumlahItem, trx.subtotal, trx.diskon,
                    trx.pajak, trx.totalBayar, trx.uangDibayar, trx.kembalian);
            count++;
        }
        fclose(fpIn);
    }

    fclose(fpOut);
    printf("[Sukses] Laporan transaksi berhasil diekspor ke '%s' (%d transaksi).\n",
           filename, count);
    return true;
}

void menuEksporCSV(const HashTable *ht) {
    int pilihan = 0;

    printf("\n[EKSPOR LAPORAN KE CSV (KOMPATIBEL EXCEL)]\n");
    printf("1. Ekspor Laporan Inventori (%s)\n", FILE_CSV_INVENTORI);
    printf("2. Ekspor Laporan Transaksi (%s)\n", FILE_CSV_TRANSAKSI);
    printf("3. Ekspor Keduanya\n");
    pilihan = inputIntRange("Pilihan (1-3): ", 1, 3);

    if (pilihan == 1 || pilihan == 3) {
        eksporInventoriCSV(ht, FILE_CSV_INVENTORI);
    }
    if (pilihan == 2 || pilihan == 3) {
        eksporTransaksiCSV(FILE_CSV_TRANSAKSI);
    }
}

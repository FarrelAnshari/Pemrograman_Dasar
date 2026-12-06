/*
 * ============================================================================
 * POS SISTEM KASIR & INVENTORI - HEADER UTILITAS UMUM
 * ============================================================================
 */

#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>

void bersihkanBuffer(void);
void bacaString(char *tujuan, int ukuran);
int inputIntRange(const char *prompt, int minVal, int maxVal);
double inputDoubleMin(const char *prompt, double minVal);

unsigned long hashDJB2(const char *str);
void dapatkanWaktuSekarang(char *buffer, int ukuran);

const char *namaKategori(int kategori);
const char *namaRole(int role);
void tulisFieldCSV(FILE *fp, const char *teks);

#endif /* UTILS_H */

# Sistem Kasir & Inventori (POS) — Integrasi Modul 1–6

Aplikasi terminal **Point of Sale (POS) & Manajemen Inventori** berbasis Bahasa C yang menyatukan seluruh konsep **Modul 1 sampai Modul 6** dan mengembangkannya ke arsitektur backend tingkat lanjut:

- **`struct` + `malloc` / `realloc` / `free`**: Manajemen memori dinamis untuk node produk, keranjang belanja, dan array pengguna tanpa batas statis kaku.
- **Hash Table + Linked List (Separate Chaining)**: Pencarian produk berdasarkan `SKU` dengan kompleksitas rata-rata **O(1)** menggunakan fungsi hash **DJB2**.
- **Penyimpanan Binary (`.dat`)**: Serialisasi terstruktur menggunakan `fopen("rb"/"wb"/"ab")`, `fread`, dan `fwrite` dengan validasi *magic number* (`MAGIC_PRODUK`, `MAGIC_USERS`) tanpa menyimpan pointer mentah.
- **Login + Role-Based Access Control (RBAC)**: Sistem autentikasi dengan batas 3 kali percobaan serta pemisahan hak akses antara **ADMIN** dan **KASIR**.
- **Ekspor Laporan `.csv` (Kompatibel Microsoft Excel)**: Ekspor inventori dan riwayat transaksi dilengkapi UTF-8 BOM (`\xEF\xBB\xBF`), escaping RFC-4180, serta perlindungan *CSV formula injection*.

---

## Pemetaan Evolusi dari Modul 1–6

| Konsep Dasar (Modul 1–6) | Penerapan di Aplikasi POS |
| :--- | :--- |
| **Modul 1 (I/O, Variabel, Tipe Data)** | Input aman berbasis `fgets()` + `scanf()` tervalidasi dan format struk/tabel presisi (`%.2f`). |
| **Modul 2 (Constants, Boolean, String, Pointer)** | Konstanta `PPN_RATE` (11%), `DISKON_MEMBER_RATE` (5%), operasi `strcmp`/`strncpy`, dan pointer node/array dinamis. |
| **Modul 3 (`enum`, `switch-case`, `if-else`, `nested if`, `%p`)** | `enum UserRole`, `enum KategoriProduk`, `nested if` diskon Member + minimum belanja Rp 200.000, serta tampilan alamat memori `%p` pada pencarian produk. |
| **Modul 4 (`do-while`, `while`, `for`, `break`, `continue`)** | Loop menu utama, loop kasir input SKU (`SELESAI`/`BATAL`), dan loop pembayaran (kurang/lebih/pas). |
| **Modul 5 (Array & Sorting)** | Array pointer produk dinamis dengan 3 mode sorting (Nama A–Z, Harga Termurah, Stok Terendah). |
| **Modul 6 (Modular Functions, Rekursif, File CRUD)** | Pemisahan modul `.h`/`.c`, fungsi rekursif penjumlahan aset bucket & subtotal keranjang, serta CRUD binary `.dat`. |

---

## Struktur Direktori

```text
pos-sistem-kasir/
├── pos_types.h    # Konstanta, enum, dan struct (Produk, HashTable, User, ItemKeranjang, Transaksi)
├── utils.h        # Header helper input aman, hash DJB2, waktu, dan CSV
├── utils.c        # Implementasi helper umum
├── inventory.h    # Header Hash Table, linked list inventori & binary I/O
├── inventory.c    # Implementasi Hash Table O(1), rekursi aset, sorting & CRUD produk
├── auth.h         # Header autentikasi login & manajemen user
├── auth.c         # Implementasi login, hash password, RBAC & binary user store
├── pos_engine.h   # Header keranjang belanja, transaksi POS & ekspor CSV
├── pos_engine.c   # Implementasi checkout, struk, log transaksi & ekspor CSV Excel
├── main.c         # Entry point aplikasi & orkestrasi menu berbasis RBAC
└── README.md      # Dokumentasi arsitektur & panduan penggunaan
```

---

## Akun Default & Matriks Hak Akses (RBAC)

Saat pertama kali dijalankan, `data_users.dat` dibuat otomatis dengan dua akun default:

| Username | Password | Role |
| :--- | :--- | :--- |
| `admin` | `admin123` | `ADMIN` |
| `kasir` | `kasir123` | `KASIR` |

### Matriks Hak Akses

| Fitur Menu | `KASIR` | `ADMIN` |
| :--- | :---: | :---: |
| Transaksi Kasir (POS / Buat Struk) | Ya | Ya |
| Cari Produk Cepat (Hash Table O(1)) | Ya | Ya |
| Lihat & Urutkan Daftar Inventori | Ya | Ya |
| Riwayat Transaksi Penjualan | Ya | Ya |
| Ekspor Laporan CSV (Excel) | Ya | Ya |
| Ganti Akun (Logout & Login Ulang) | Ya | Ya |
| Tambah / Edit / Hapus Produk | Tidak | Ya |
| Manajemen User (Lihat / Tambah Akun) | Tidak | Ya |

---

## Cara Kompilasi & Menjalankan

Masuk ke folder `pos-sistem-kasir/`, lalu kompilasi seluruh file `.c` menggunakan `gcc`:

```bash
cd pos-sistem-kasir

# Kompilasi dengan -Wall -Wextra dan standar C99
gcc -Wall -Wextra -std=c99 main.c utils.c inventory.c auth.c pos_engine.c -o pos_app

# Jalankan aplikasi (Linux/macOS)
./pos_app

# Jalankan aplikasi (Windows PowerShell / CMD)
.\pos_app.exe
```

---

## File Data & Ekspor yang Dihasilkan Saat Runtime

1. `data_produk.dat` — Penyimpanan binary seluruh data inventori (berisi magic number `MAGIC_PRODUK`, jumlah produk, dan array `ProdukRecord`; otomatis diisi 5 produk sampel saat pertama kali jalan).
2. `data_users.dat` — Penyimpanan binary akun pengguna beserta hash password DJB2 dan role RBAC.
3. `data_transaksi.dat` — Log append-only binary seluruh transaksi penjualan (`Transaksi`).
4. `laporan_inventori.csv` — Ekspor tabel inventori terurut A–Z siap dibuka di Microsoft Excel.
5. `laporan_transaksi.csv` — Ekspor seluruh riwayat transaksi beserta rincian diskon, PPN 11%, total bayar, dan kembalian.

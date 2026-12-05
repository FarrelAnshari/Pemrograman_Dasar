# Sistem Manajemen Akademik & Nilai Mahasiswa (Bahasa C)

Kumpulan program terstruktur mata kuliah **Pemrograman Dasar** dari **Modul 1 hingga Modul 6** yang dirancang secara bertahap dan saling terhubung dalam satu tema terpadu: **Sistem Manajemen Akademik & Nilai Mahasiswa**.

Seluruh file ditulis mengikuti standar **C99/C11** yang bersih, bebas fungsi *deprecated* seperti `gets()`, menggunakan `fgets()` dengan pembersihan newline dan pengosongan *input buffer* (`stdin`), serta dapat dikompilasi tanpa warning pada `gcc -Wall -Wextra`.

---

## Struktur Folder

```text
pemrograman-dasar-c/
├── modul1_dasar.c
├── modul2_operator_pointer.c
├── modul3_kondisi_enum.c
├── modul4_loop.c
├── modul5_array.c
├── modul6_fungsi_file_crud.c
└── README.md
```

---

## Keterkaitan & Evolusi Antar Modul

| Modul | File | Konsep Utama | Evolusi dalam Tema Sistem Akademik |
| :--- | :--- | :--- | :--- |
| **Modul 1** | `modul1_dasar.c` | Syntax, Comments, Variables, Data Types (`char[]`, `int`, `float`), Basic I/O | Input profil tunggal mahasiswa (`nama`, `nim`, `semester`) dan nilai (`nilaiTugas`, `nilaiUTS`, `nilaiUAS`), lalu menghitung `nilaiAkhir` (`%.2f`). |
| **Modul 2** | `modul2_operator_pointer.c` | Constants (`#define` & `const`), Operators, Booleans (`<stdbool.h>`), String (`<string.h>`), Pointer | Mengganti angka bobot dengan konstanta, memvalidasi NIM (`strcmp`), menyalin & menggabung identitas (`strcpy`, `strlen`, `strcat`), mengevaluasi kelulusan (`bool isLulus`), serta menambah bonus keaktifan `+2.0` melalui dereference pointer (`*ptrNilai`). |
| **Modul 3** | `modul3_kondisi_enum.c` | Memory Address (`%p`), `if-else if-else`, `nested if`, `switch-case`, `enum` | Menambahkan `enum ProgramStudi` & `enum StatusBeasiswa`, menentukan UKT dasar via `switch-case`, konversi grade `A–E` via `if-else if-else`, cek potongan UKT 10% via `nested if`, menampilkan alamat memori `totalUKT` & `nilaiAkhir`, serta menangani pembayaran UKT (lebih/kurang/pas). |
| **Modul 4** | `modul4_loop.c` | `do-while`, `while`, `for`, Nested Loop, `break`, `continue` | Mendukung sesi kelas multi-mahasiswa lewat menu `do-while`, input batch nilai dengan `while` (sentinel negatif `break` & lewati nilai `> 100` dengan `continue`), ringkasan rata-rata kelas, serta pengecekan karakter unik nama mahasiswa menggunakan nested `for`. |
| **Modul 5** | `modul5_array.c` | Array 1D, Array 2D, Loop Array, Pointer ke Array, Sorting (`strcmp`/`strcpy`) | Menyimpan hingga 50 mahasiswa (`nama[50][50]`, `nim[50][20]`, `nilai[50][3]` untuk Matematika, Fisika, Pemrograman Dasar), menampilkan tabel rapi beserta rata-rata mahasiswa/matkul/kelas, update nilai via pointer ke array, dan pengurutan abjad A–Z. |
| **Modul 6** | `modul6_fungsi_file_crud.c` | Modular Functions (`void`, return, array param), Rekursif, File Handling CRUD | Menyatukan seluruh konsep Modul 1–5 menjadi fungsi-fungsi terstruktur dengan penyimpanan permanen di `data_mahasiswa.txt` (Create dengan validasi NIM unik, Read & Read terurut A–Z, Update, Delete) serta sub-menu Utilitas Matematika Rekursif (Faktorial & Fibonacci). |

---

## Cara Kompilasi & Menjalankan

Masuk ke direktori `pemrograman-dasar-c/` terlebih dahulu, lalu kompilasi menggunakan `gcc` dengan flag `-Wall -Wextra` (dan opsional `-std=c99`):

```bash
cd pemrograman-dasar-c

# Modul 1
gcc -Wall -Wextra -std=c99 modul1_dasar.c -o modul1
./modul1

# Modul 2
gcc -Wall -Wextra -std=c99 modul2_operator_pointer.c -o modul2
./modul2

# Modul 3
gcc -Wall -Wextra -std=c99 modul3_kondisi_enum.c -o modul3
./modul3

# Modul 4
gcc -Wall -Wextra -std=c99 modul4_loop.c -o modul4
./modul4

# Modul 5
gcc -Wall -Wextra -std=c99 modul5_array.c -o modul5
./modul5

# Modul 6
gcc -Wall -Wextra -std=c99 modul6_fungsi_file_crud.c -o modul6
./modul6
```

*(Di Windows PowerShell / CMD, jalankan binary output dengan `.\modul1.exe`, `.\modul2.exe`, dst.)*

---

## Format Penyimpanan File (`modul6_fungsi_file_crud.c`)

Data pada Modul 6 disimpan secara persisten di file `data_mahasiswa.txt` (pada direktori kerja saat program dijalankan) menggunakan pemisah pipe (`|`) per baris:

```text
NIM|NAMA|KODE_PRODI|NILAI_MAT|NILAI_FIS|NILAI_PEMDAS|NILAI_AKHIR|GRADE
```

Contoh isi `data_mahasiswa.txt`:

```text
2026001|Andi Pratama|3|90.00|90.00|90.00|90.00|A
```

Keterangan `KODE_PRODI`:
- `1`: Teknik Informatika
- `2`: Sistem Informasi
- `3`: Teknik Elektro

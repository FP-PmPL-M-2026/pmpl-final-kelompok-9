# Finance Manager

Aplikasi pengelola keuangan mahasiswa berbasis CLI, ditulis dalam bahasa C. Data transaksi disimpan di file CSV.

## Anggota
- 5053261003 - Yusuf Abdulloh
- 5053261005 - Muhammad Tanaya Girinata

## Fitur
- Dashboard: total pemasukan, pengeluaran, saldo, dan transaksi terbaru
- Tambah, lihat, ubah, dan hapus transaksi
- Cari dan filter transaksi (tanggal, jenis, kategori)
- Kategori bawaan: pemasukan (Uang Saku, Gaji, Beasiswa, Hadiah, Lainnya) dan pengeluaran (Makanan, Transportasi, Pendidikan, Kos dan Tagihan, Belanja, Hiburan, Kesehatan, Lainnya)
- Laporan periode, ringkasan bulanan, dan rincian pengeluaran per kategori

## Cara Menjalankan
Butuh `gcc` (Linux, atau MinGW di Windows) dan `make`.

```
cd src
make
./finance
```

Di Windows jalankan `finance.exe`. Tanpa `make`, kompilasi manual:

```
gcc -std=c99 -Wall -Wextra -o finance main.c ui.c transaction.c storage.c report.c utils.c
```

Data disimpan di `transactions.csv` pada folder tempat aplikasi dijalankan. File dibuat otomatis saat transaksi pertama ditambahkan. Jalankan aplikasi dari folder yang sama agar data yang sama terbaca.

## Contoh Penggunaan
Ketik nomor menu lalu Enter. Tanggal memakai format `DD-MM-YYYY`, jumlah berupa angka bulat dalam Rupiah, dan kategori dipilih dengan nomor. Input yang salah menampilkan pesan dan aplikasi tidak crash.

```
=== FINANCE MANAGER ===
1. Dashboard
2. Kelola Transaksi
3. Laporan Keuangan
0. Keluar
Pilih menu: 2
Pilih menu: 1
Jenis (1 = Pemasukan, 2 = Pengeluaran): 2
Tanggal (DD-MM-YYYY): 02-12-2026
Kategori Pengeluaran:
  1. Makanan
  2. Transportasi
  ...
  8. Lainnya
Pilih kategori (nomor): 1
Jumlah (Rp): 25000
Keterangan (boleh kosong): Makan siang
Transaksi 1 berhasil ditambahkan.
```

## Struktur Repositori
```
README.md
.gitignore
docs/
  01_plan.md           Plan
  02_requirements.md   Requirements
  03_use_case/         Use case (diagram dan deskripsi)
  04_design.md         Design
  05_testing.md        Testing
  slides.pdf           Presentasi
src/
  main.c               titik masuk program
  ui.c / ui.h          menu dan input
  transaction.c / .h   data transaksi dan operasi CRUD
  storage.c / .h       baca dan tulis CSV
  report.c / .h        dashboard dan laporan
  utils.c / .h         validasi tanggal dan bantuan string
  Makefile             build dengan gcc
```
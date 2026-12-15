# Testing: Finance Manager

### Data awal standar
```csv
id,date,type,category,amount,description
1,01-12-2026,income,Uang Saku,1500000,Kiriman bulanan
2,02-12-2026,expense,Makanan,25000,Makan siang
3,03-12-2026,expense,Transportasi,10000,Ojek
4,05-12-2026,expense,makanan,15000,Malam
5,15-11-2026,expense,Pendidikan,80000,Fotokopi
6,20-11-2026,income,Beasiswa,500000,
```
Kolom Input menandai test yang memakai data standar atau dimulai tanpa data (tanpa file CSV).


## Cakupan Requirement
 
| Requirement | Test | 
|-------------|------|
| FR-001 | T06, T08 |
| FR-002 | T06, T08 |
| FR-003 | T07 |
| FR-004 | T09, T10 |
| FR-005 | T11 |
| FR-006 | T12, T13, T14, T15 |
| FR-007 | T16, T17 |
| FR-008 | T09, T10 |
| FR-009 | T18 |
| FR-010 | T20 |
| FR-011 | T21 |
| FR-012 | T18, T19 |
| FR-013 | T02, T03 |
| FR-014 | T04, T05 |
| NFR-001 | T23 |
| NFR-002 | T22 |
| NFR-003 | T24 |
| NFR-004 | T25 |
| NFR-005 | T01 |

## Test Case
| ID | Req. | Input | Expected | Actual | Result |
|----|------|-------|----------|--------|--------|
| T01 | NFR-005 | Kompilasi di Windows dan Linux | Kompilasi sukses tanpa warning | Kompilasi sukses di Windows dan Linux tanpa warning, file `finance` terbentuk | Pass |
| T02 | FR-013 | Jalankan aplikasi, pilih 0 | Menu utama menampilkan Dashboard, Kelola Transaksi, Laporan Keuangan, Keluar | 1. Dashboard; 2. Kelola Transaksi; 3. Laporan Keuangan; 0. Keluar | Pass |
| T03 | FR-013 | Menu utama > 2, kembali, > 3, kembali | Submenu menampilkan pilihan semua fitur modul | 1. Tambah Transaksi; 2. Daftar Transaksi; 3. Ubah Transaksi; 4. Hapus Transaksi; 5. Cari / Filter Transaksi; 1. Laporan Periode Tertentu; 2. Ringkasan Keuangan Bulanan; 3. Rincian Pengeluaran per Kategori | Pass |
| T04 | FR-014 | Menu utama > 2 > 0 > 3 > 0 > 0 | Pilihan 0 di submenu kembali ke menu utama (menu utama tampil 3 kali) | === FINANCE MANAGER === | Pass |
| T05 | FR-014 | Menu utama > 0 | Aplikasi keluar dengan pesan perpisahan | Terima kasih telah menggunakan Finance Manager. | Pass |
| T06 | FR-001, FR-002 | Dashboard dengan 6 transaksi (data standar) | Total pemasukan Rp 2.000.000, pengeluaran Rp 130.000, saldo Rp 1.870.000 | DASHBOARD KEUANGAN ===; Total Pemasukan     : Rp 2.000.000; Total Pengeluaran   : Rp 130.000; Saldo Saat Ini      : Rp 1.870.000 | Pass |
| T07 | FR-003 | Dashboard dengan 6 transaksi (data standar) | Hanya 5 transaksi terbaru, urut dari tanggal terbaru | urutan sesuai: Malam > Ojek > Makan siang > Kiriman bulanan > Beasiswa | Pass |
| T08 | FR-001, FR-002 | Dashboard tanpa data (tanpa data) | Total bernilai Rp 0 dan pesan belum ada transaksi | Belum ada transaksi.; Saldo Saat Ini      : Rp 0 | Pass |
| T09 | FR-004, FR-008 | Tambah pemasukan: 10-12-2026, kategori 3, 750000, Bulan ini (tanpa data) | Transaksi 1 ditambahkan dengan kategori Beasiswa dan tersimpan di CSV | Transaksi 1 berhasil ditambahkan.; CSV: 1,10-12-2026,income,Beasiswa,750000,Bulan ini | Pass |
| T10 | FR-004, FR-008 | Tambah pengeluaran: kategori 1, tanpa keterangan (tanpa data) | Transaksi pengeluaran tersimpan dengan kategori Makanan dan keterangan kosong | Transaksi 1 berhasil ditambahkan.; CSV: 1,11-12-2026,expense,Makanan,20000, | Pass |
| T11 | FR-005 | Daftar transaksi dengan 6 data (data standar) | Semua transaksi tampil beserta total | Kiriman bulanan; Makan siang; Ojek; Malam; Fotokopi; Beasiswa                   Rp 500.000; Total: 6 transaksi | Pass |
| T12 | FR-006 | Ubah ID 2, hanya jumlah menjadi 30000 (data standar) | Hanya jumlah berubah, isian lain tetap | Transaksi 2 berhasil diubah.; CSV: 2,02-12-2026,expense,Makanan,30000,Makan siang | Pass |
| T13 | FR-006 | Ubah ID 99 (data standar) | Pesan transaksi tidak ditemukan | Transaksi tidak ditemukan. | Pass |
| T14 | FR-006 | Hapus ID 3, konfirmasi y (data standar) | Transaksi dihapus dari CSV | Transaksi 3 berhasil dihapus | Pass |
| T15 | FR-006 | Hapus ID 3, konfirmasi n (data standar) | Dibatalkan, data tetap | Penghapusan dibatalkan.; CSV: 3,03-12-2026,expense,Transportasi,10000,Ojek | Pass |
| T16 | FR-007 | Filter kategori: MAKANAN (huruf besar) (data standar) | 2 transaksi (Makanan dan makanan) | Ditemukan 2 transaksi | Pass |
| T17 | FR-007 | Filter tanggal 01-12-2026 s/d 03-12-2026 (data standar) | 3 transaksi | Ditemukan 3 transaksi | Pass |
| T18 | FR-009, FR-012 | Laporan 01-12-2026 s/d 31-12-2026 (data standar) | Pemasukan Rp 1.500.000, pengeluaran Rp 50.000, selisih Rp 1.450.000 | Total Pemasukan     : Rp 1.500.000; Total Pengeluaran   : Rp 50.000; Selisih             : Rp 1.450.000 | Pass |
| T19 | FR-012 | Laporan 15-11-2026 s/d 15-11-2026 (hanya pengeluaran) (data standar) | Selisih negatif -Rp 80.000 | Selisih             : -Rp 80.000 | Pass |
| T20 | FR-010 | Ringkasan bulan 12 tahun 2026 (data standar) | 4 transaksi, selisih Rp 1.450.000 | Ringkasan Bulan 12-2026 (4 transaksi); Total Pemasukan     : Rp 1.500.000; Total Pengeluaran   : Rp 50.000; Selisih             : Rp 1.450.000 | Pass |
| T21 | FR-011 | Rincian kategori bulan 12 tahun 2026 (data standar) | Makanan (gabungan Makanan dan makanan) Rp 40.000 = 80,0%; Transportasi Rp 10.000 = 20,0% | Rp 40.000    80.0%; 80.0%; 20.0%; Rp 10.000    20.0%; Rp 50.000; urutan sesuai: Makanan > Transportasi | Pass |
| T22 | NFR-002 | Tambah transaksi, tutup aplikasi, buka lagi, lihat daftar (tanpa data) | Transaksi masih ada setelah aplikasi dijalankan ulang | Data dimuat: 1 transaksi dari transactions.csv; Gaji                       Rp 750.000; Total: 1 transaksi | Pass |
| T23 | NFR-001 | 5000 transaksi: dashboard, daftar, laporan periode | Seluruh operasi selesai kurang dari 2 detik | Total: 5000 transaksi; waktu 0.02 detik | Pass |
| T24 | NFR-003 | Tambah transaksi: lihat petunjuk isian (tanpa data) | Prompt menjelaskan pilihan, daftar kategori, dan format tanggal | Jenis (1 = Pemasukan, 2 = Pengeluaran): Tanggal (DD-MM-YYYY): Kategori Pemasukan:; Tanggal (DD-MM-YYYY): Kategori Pemasukan:; Pilih kategori (nomor): Jumlah (Rp): Keterangan (boleh kosong): Transaksi 1 berhasil ditambahkan.; Jumlah (Rp): Keterangan (boleh kosong): Transaksi 1 berhasil ditambahkan.; Keterangan (boleh kosong): Transaksi 1 berhasil ditambahkan. | Pass |
| T25 | NFR-004 | Periksa isi folder src/ | Kode dipisah ke modul main, ui, transaction, storage, report, utils | 6 file .c, 5 file .h, main.c | Pass |

## Summary
- 25 test cases: 25 pass, 0 fail.
- NFR-001: dengan 5000 transaksi, dashboard, daftar, dan laporan selesai kurang dari 2 detik (waktu aktual pada T23).
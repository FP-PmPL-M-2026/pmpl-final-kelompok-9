# Use Cases: Finance Manager

![Use case diagram](use_case_diagram.png)

**Aktor:** Individu yang mencatat keuangannya.
Semua use case berjalan lewat menu CLI. Input yang salah tidak boleh membuat aplikasi crash.

## Pemetaan Use Case ke Requirement

| Use Case | Nama | Requirement |
|----------|------|-------------|
| UC1 | Lihat Dashboard | FR-001, FR-002, FR-003 |
| UC2 | Tambah Transaksi | FR-004, FR-008 |
| UC3 | Lihat Semua Transaksi | FR-005 |
| UC4 | Ubah Transaksi | FR-006, FR-008 |
| UC5 | Hapus Transaksi | FR-006 |
| UC6 | Cari dan Filter Transaksi | FR-007 |
| UC7 | Laporan Periode Tertentu | FR-009, FR-012 |
| UC8 | Ringkasan Keuangan Bulanan | FR-010 |
| UC9 | Rincian Pengeluaran per Kategori | FR-011 |
| UC10 | Navigasi Menu dan Keluar | FR-013, FR-014 |

Semua use case juga berkaitan dengan NFR-002 (data tersimpan di CSV dan tetap ada setelah aplikasi dijalankan ulang) dan NFR-003 (menu dan instruksi jelas).

---

## UC1: Lihat Dashboard
- **Aktor:** Pengguna
- **Requirement:** FR-001, FR-002, FR-003
- **Kondisi awal:** Aplikasi sudah berjalan dan data CSV sudah dimuat.
- **Langkah utama:**
  1. Pengguna memilih menu "Dashboard".
  2. Aplikasi menghitung total pemasukan, total pengeluaran, dan saldo saat ini.
  3. Aplikasi menampilkan total pemasukan, total pengeluaran, dan saldo.
  4. Aplikasi menampilkan beberapa transaksi terbaru.
- **Input salah / kondisi khusus:**
  - Belum ada transaksi: aplikasi menampilkan nilai 0 dan pesan "Belum ada transaksi".

## UC2: Tambah Transaksi
- **Aktor:** Pengguna
- **Requirement:** FR-004, FR-008
- **Langkah utama:**
  1. Pengguna memilih menu "Tambah Transaksi".
  2. Pengguna memilih jenis transaksi (pemasukan atau pengeluaran).
  3. Pengguna memasukkan tanggal (format DD-MM-YYYY).
  4. Aplikasi menampilkan daftar kategori bawaan sesuai jenis (pemasukan atau pengeluaran), pengguna memilih nomor kategori.
  5. Pengguna memasukkan jumlah dan keterangan.
  6. Aplikasi memvalidasi semua input.
  7. Aplikasi menyimpan transaksi ke file CSV.
  8. Aplikasi menampilkan "Transaksi <id> berhasil ditambahkan".
- **Input salah:**
  - Jenis bukan pilihan yang tersedia: "Pilihan tidak valid".
  - Format tanggal salah atau tanggal tidak ada (misal 31-02-2026): "Tanggal tidak valid".
  - Jumlah bukan angka, nol, atau negatif: "Jumlah harus berupa angka lebih dari 0".
  - Nomor kategori kosong, bukan angka, atau di luar daftar: "Pilihan tidak boleh kosong" atau "Pilihan tidak valid, pilih nomor 1 sampai N".

## UC3: Lihat Semua Transaksi
- **Aktor:** Pengguna
- **Requirement:** FR-005
- **Langkah utama:**
  1. Pengguna memilih menu "Daftar Transaksi".
  2. Aplikasi membaca seluruh transaksi yang tersimpan.
  3. Aplikasi menampilkan tabel: ID, tanggal, jenis, kategori, jumlah, keterangan.
- **Input salah / kondisi khusus:**
  - Belum ada transaksi: aplikasi menampilkan "Belum ada transaksi tersimpan".

## UC4: Ubah Transaksi
- **Aktor:** Pengguna
- **Requirement:** FR-006, FR-008
- **Langkah utama:**
  1. Pengguna memilih menu "Ubah Transaksi".
  2. Pengguna memasukkan ID transaksi.
  3. Aplikasi menampilkan data transaksi saat ini.
  4. Pengguna memasukkan data baru (kosongkan input untuk mempertahankan nilai lama). Kategori dipilih dari daftar bawaan sesuai jenis; jika jenis diubah, kategori wajib dipilih ulang.
  5. Aplikasi memvalidasi input, lalu menyimpan perubahan ke CSV.
  6. Aplikasi menampilkan "Transaksi <id> berhasil diubah".
- **Input salah:**
  - ID bukan angka: "Masukkan ID berupa angka".
  - ID tidak ditemukan: "Transaksi tidak ditemukan".
  - Data baru tidak valid (tanggal, kategori, atau jumlah): pesan error sama seperti UC2, data lama tidak berubah.

## UC5: Hapus Transaksi
- **Aktor:** Pengguna
- **Requirement:** FR-006
- **Langkah utama:**
  1. Pengguna memilih menu "Hapus Transaksi".
  2. Pengguna memasukkan ID transaksi.
  3. Aplikasi menampilkan data transaksi dan meminta konfirmasi (y/n).
  4. Pengguna mengonfirmasi dengan "y".
  5. Aplikasi menghapus transaksi dan memperbarui file CSV.
  6. Aplikasi menampilkan "Transaksi <id> berhasil dihapus".
- **Input salah:**
  - ID bukan angka: "Masukkan ID berupa angka".
  - ID tidak ditemukan: "Transaksi tidak ditemukan".
  - Pengguna menjawab "n": penghapusan dibatalkan, data tidak berubah.
  - Jawaban konfirmasi selain y/n: "Pilihan tidak valid".

## UC6: Cari dan Filter Transaksi
- **Aktor:** Pengguna
- **Requirement:** FR-007
- **Langkah utama:**
  1. Pengguna memilih menu "Cari / Filter Transaksi".
  2. Pengguna memilih kriteria: tanggal (rentang), jenis, dan/atau kategori.
  3. Pengguna memasukkan nilai untuk kriteria yang dipilih. Aplikasi menampilkan daftar nama kategori sebagai petunjuk; kategori diketik sebagai nama (tanpa membedakan huruf besar kecil).
  4. Aplikasi menyaring transaksi yang cocok.
  5. Aplikasi menampilkan hasil beserta jumlah transaksi yang cocok.
- **Input salah:**
  - Format tanggal salah atau tanggal awal lebih besar dari tanggal akhir: "Rentang tanggal tidak valid".
  - Tidak ada transaksi yang cocok: "Tidak ada transaksi yang sesuai".

## UC7: Laporan Periode Tertentu
- **Aktor:** Pengguna
- **Requirement:** FR-009, FR-012
- **Langkah utama:**
  1. Pengguna memilih menu "Laporan Periode".
  2. Pengguna memasukkan tanggal awal dan tanggal akhir.
  3. Aplikasi mengambil transaksi dalam periode tersebut.
  4. Aplikasi menampilkan daftar pemasukan dan pengeluaran pada periode itu.
  5. Aplikasi menampilkan total pemasukan, total pengeluaran, dan selisihnya.
- **Input salah:**
  - Format tanggal salah atau tanggal awal lebih besar dari tanggal akhir: "Rentang tanggal tidak valid".
  - Tidak ada transaksi pada periode: aplikasi menampilkan total 0 dan pesan "Tidak ada transaksi pada periode ini".

## UC8: Ringkasan Keuangan Bulanan
- **Aktor:** Pengguna
- **Requirement:** FR-010
- **Langkah utama:**
  1. Pengguna memilih menu "Ringkasan Bulanan".
  2. Pengguna memasukkan bulan dan tahun.
  3. Aplikasi menghitung total pemasukan, total pengeluaran, dan selisih bulan tersebut.
  4. Aplikasi menampilkan ringkasannya.
- **Input salah:**
  - Bulan di luar 1 sampai 12 atau bukan angka: "Bulan tidak valid".
  - Tahun bukan angka: "Tahun tidak valid".
  - Tidak ada transaksi pada bulan itu: aplikasi menampilkan total 0.

## UC9: Rincian Pengeluaran per Kategori
- **Aktor:** Pengguna
- **Requirement:** FR-011
- **Langkah utama:**
  1. Pengguna memilih menu "Rincian per Kategori".
  2. Pengguna memasukkan periode (bulan dan tahun).
  3. Aplikasi mengelompokkan pengeluaran berdasarkan kategori.
  4. Aplikasi menampilkan total tiap kategori beserta persentasenya terhadap total pengeluaran.
- **Input salah:**
  - Bulan atau tahun tidak valid: pesan sama seperti UC8.
  - Tidak ada pengeluaran pada periode: "Tidak ada pengeluaran pada periode ini".

## UC10: Navigasi Menu dan Keluar
- **Aktor:** Pengguna
- **Requirement:** FR-013, FR-014
- **Langkah utama:**
  1. Aplikasi menampilkan menu utama berisi pilihan setiap modul.
  2. Pengguna memilih satu modul dengan memasukkan nomor menu.
  3. Aplikasi menampilkan submenu atau fitur modul tersebut.
  4. Pengguna memilih "Kembali" untuk kembali ke menu sebelumnya.
  5. Pengguna memilih "Keluar" pada menu utama, lalu aplikasi menutup dengan pesan perpisahan.
- **Input salah:**
  - Input bukan angka atau nomor di luar daftar menu: "Pilihan tidak valid, coba lagi".
  - Input kosong: "Pilihan tidak boleh kosong".

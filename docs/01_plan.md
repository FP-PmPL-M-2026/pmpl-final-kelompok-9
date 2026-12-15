# 📋 Project Plan: Finance Manager

> Aplikasi CLI untuk mencatat dan memantau keuangan, ditulis dalam bahasa C.

---

## Aplikasi

**Finance Manager** adalah aplikasi pengelola keuangan berbasis terminal (CLI). Pengguna mencatat pemasukan dan pengeluaran, lalu melihat saldo dan laporan keuangannya. Semua data tersimpan di file CSV.

| Item | Keterangan |
|------|------------|
| Bahasa | C, dikompilasi dengan `gcc` dan `make` |
| Penyimpanan | File CSV (`transactions.csv`) |
| Platform | Linux dan Windows |
| Antarmuka | Menu berbasis nomor di terminal |

---

## Problem dan Users

**Problem:** Banyak individu sering tidak sadar ke mana uang bulanannya habis, karena pemasukan dan pengeluaran kecil tidak dicatat.

**Users:** Individu yang ingin mencatat dan memantau keuangan harian lewat laptop, tanpa perlu aplikasi yang berat.

**Solusi:** Pencatatan cepat lewat menu, kategori bawaan agar input seragam, dan laporan otomatis untuk melihat kondisi keuangan.

---

## Fitur Utama

| Modul | Fitur |
|-------|-------|
| Dashboard | Total pemasukan, total pengeluaran, saldo saat ini, dan transaksi terbaru |
| Kelola Transaksi | Tambah, lihat, ubah, hapus, serta cari dan filter transaksi (tanggal, jenis, kategori) |
| Kategori Bawaan | Pilihan kategori untuk pemasukan dan pengeluaran |
| Laporan Keuangan | Laporan periode tertentu, ringkasan bulanan, rincian pengeluaran per kategori, dan selisih pemasukan dan pengeluaran |
| Navigasi | Menu utama, submenu, tombol kembali, dan keluar |

---

## Metode SDLC

**Waterfall.**

Alasannya:
- Fitur sudah jelas sejak awal dan tidak banyak berubah.
- Waktu pengerjaan hanya 8 hari, jadi setiap tahap cukup dikerjakan satu kali secara berurutan.
- Setiap tahap menghasilkan dokumen atau kode yang dipakai tahap berikutnya (requirement, use case, design, kode, test), sehingga mudah ditelusuri.

```
Plan  ->  Requirements  ->  Use Case  ->  Design  ->  Code  ->  Test  ->  Present
```

---

## Anggota dan Tugas

| Anggota | Tugas utama |
|---------|-------------|
| Yusuf Abdulloh - 003 | Requirements, use case, code (tambah, lihat, cari/filter, dashboard), testing fitur Anggota Nata |
| Muhammad Tanaya Girinata - 005 | desain menu dan struktur modul, code (ubah, hapus, laporan, simpan dan muat CSV), testing fitur Anggota Yusuf |

---

## Jadwal (8 Hari)

| Hari | Tahap | Output | Status |
|:----:|-------|--------|:------:|
| 1 | Plan | `docs/01_plan.md` | ✅ |
| 2-3 | Requirements, Use Case | `docs/02_requirements.md`, `docs/03_use_case/` | ✅ |
| 4 | Design | `docs/04_design.md` | ✅ |
| 5-6 | Code | `src/` (modul `main`, `ui`, `transaction`, `storage`, `report`, `utils`) | ✅ |
| 7 | Test dan perbaikan bug | `docs/05_testing.md` | ✅ |
| 8 | Slide dan persiapan presentasi | `docs/slides.pdf`, `README.md`, `.gitignore` |

---

## Keterkaitan Antar Tahap

Setiap tahap memakai ID yang sama agar mudah ditelusuri.

| Tahap | Penanda |
|-------|---------|
| Requirements | `FR-xxx` dan `NFR-xxx` |
| Use Case | `UC1` sampai `UC10`, masing-masing mencantumkan FR-nya |
| Design | Tabel fungsi yang menunjuk FR dan UC |
| Test | `T01` dan seterusnya, masing-masing mencantumkan requirement yang diuji |

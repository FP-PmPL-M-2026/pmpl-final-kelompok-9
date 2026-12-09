# 📋 Software Requirements

> Daftar kebutuhan fungsional dan non-fungsional untuk aplikasi pengelola keuangan berbasis CLI.

---

## 📑 Daftar Isi

1. [Ringkasan](#ringkasan)
2. [Functional Requirements (FR)](#functional-requirements-fr)
   - [A. Dashboard](#a-dashboard)
   - [B. Transaction Management](#b-transaction-management)
   - [C. Financial Reports](#c-financial-reports)
   - [D. Application Navigation](#d-application-navigation)
3. [Non-Functional Requirements (NFR)](#non-functional-requirements-nfr)

---

## Ringkasan

| Jenis | Jumlah | Rentang ID |
|-------|:------:|:----------:|
| Functional Requirements (FR) | 14 | `FR-001` – `FR-014` |
| Non-Functional Requirements (NFR) | 5 | `NFR-001` – `NFR-005` |
| **Total** | **19** | |

### Peta Modul

| Modul | Cakupan | ID Requirement | Jumlah |
|-------|---------|:--------------:|:------:|
| A. Dashboard | Ringkasan keuangan pengguna | `FR-001` – `FR-003` | 3 |
| B. Transaction Management | Kelola pemasukan dan pengeluaran | `FR-004` – `FR-008` | 5 |
| C. Financial Reports | Laporan keuangan per periode | `FR-009` – `FR-012` | 4 |
| D. Application Navigation | Menu dan navigasi | `FR-013` – `FR-014` | 2 |

---

## Functional Requirements (FR)

### A. Dashboard

| ID | Requirement |
|----|-------------|
| `FR-001` | Sistem dapat menampilkan dashboard keuangan pengguna. |
| `FR-002` | Sistem dapat menampilkan total pemasukan, pengeluaran, dan saldo saat ini. |
| `FR-003` | Sistem dapat menampilkan ringkasan transaksi terbaru. |

### B. Transaction Management

| ID | Requirement |
|----|-------------|
| `FR-004` | Sistem dapat menambahkan transaksi pemasukan dan pengeluaran. |
| `FR-005` | Sistem dapat menampilkan seluruh transaksi yang tersimpan. |
| `FR-006` | Sistem dapat mengubah dan menghapus transaksi. |
| `FR-007` | Sistem dapat mencari dan memfilter transaksi berdasarkan tanggal, jenis, dan kategori. |
| `FR-008` | Sistem dapat menyediakan kategori bawaan untuk transaksi pemasukan dan pengeluaran yang dapat dipilih pengguna. |

### C. Financial Reports

| ID | Requirement |
|----|-------------|
| `FR-009` | Sistem dapat menghasilkan laporan pemasukan dan pengeluaran berdasarkan periode tertentu. |
| `FR-010` | Sistem dapat menampilkan ringkasan keuangan bulanan. |
| `FR-011` | Sistem dapat menampilkan rincian pengeluaran berdasarkan kategori. |
| `FR-012` | Sistem dapat menghitung selisih antara total pemasukan dan pengeluaran dalam suatu periode. |

### D. Application Navigation

| ID | Requirement |
|----|-------------|
| `FR-013` | Sistem dapat menampilkan menu utama dan pilihan navigasi setiap modul. |
| `FR-014` | Sistem dapat menyediakan pilihan untuk kembali ke menu sebelumnya dan keluar dari aplikasi. |

---

## Non-Functional Requirements (NFR)

| ID | Aspek | Keterangan |
|----|-------|------------|
| `NFR-001` | Performance | Operasi umum seperti menambah, mengubah, menghapus, dan menampilkan data harus berjalan dengan responsif. |
| `NFR-002` | Reliability | Data yang telah disimpan harus tetap tersedia setelah aplikasi ditutup dan dijalankan kembali. |
| `NFR-003` | Usability | Antarmuka CLI harus memiliki menu, instruksi, dan informasi yang mudah dipahami. |
| `NFR-004` | Maintainability | Program harus menggunakan *modular programming* dengan pemisahan fungsi berdasarkan tanggung jawabnya. |
| `NFR-005` | Portability | Program dapat dikompilasi dan dijalankan pada Windows dan Linux dengan penyesuaian konfigurasi jika diperlukan. |

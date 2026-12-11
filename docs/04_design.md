# Design: Finance Manager

Bahasa: C. Penyimpanan: file CSV `transactions.csv`.
Semua fungsi mengacu ke requirement di `02_requirements.md` dan use case di `03_use_case/use_cases.md`.

## Struktur Menu

Pengguna memilih menu dengan mengetik nomor, lalu Enter. Pilihan `0` selalu berarti kembali (atau keluar di menu utama).

| Menu | Pilihan | Use Case | Requirement |
|------|---------|----------|-------------|
| Menu Utama | `1` Dashboard, `2` Kelola Transaksi, `3` Laporan Keuangan, `0` Keluar | UC10 | FR-013, FR-014 |
| Dashboard | Menampilkan ringkasan, tekan Enter untuk kembali | UC1 | FR-001, FR-002, FR-003 |
| Kelola Transaksi | `1` Tambah, `2` Daftar, `3` Ubah, `4` Hapus, `5` Cari/Filter, `0` Kembali | UC2 sampai UC6, UC10 | FR-004 sampai FR-007, FR-014 |
| Laporan Keuangan | `1` Laporan Periode, `2` Ringkasan Bulanan, `3` Rincian per Kategori, `0` Kembali | UC7 sampai UC9, UC10 | FR-009 sampai FR-012, FR-014 |

Contoh tampilan menu utama:

```
=== FINANCE MANAGER ===
1. Dashboard
2. Kelola Transaksi
3. Laporan Keuangan
0. Keluar
Pilih menu:
```

## Format Input

| Data | Format | Aturan |
|------|--------|--------|
| Menu | angka | harus ada dalam daftar menu |
| Jenis | `1` = pemasukan, `2` = pengeluaran | selain itu ditolak |
| Tanggal | `DD-MM-YYYY` | harus tanggal kalender yang valid (termasuk tahun kabisat), tahun 1900 sampai 2999 |
| Kategori (tambah dan ubah) | nomor | dipilih dari daftar bawaan sesuai jenis; kosong, bukan angka, atau di luar daftar ditolak |
| Kategori (filter) | teks, maksimal 30 karakter | diketik sebagai nama, tanpa membedakan huruf besar kecil; kosong berarti semua |
| Jumlah | bilangan bulat dalam Rupiah | harus lebih dari 0 |
| Keterangan | teks, maksimal 60 karakter | boleh kosong |
| ID | bilangan bulat positif | harus ada di data |
| Bulan / Tahun | 1 sampai 12 / 4 digit | harus angka |

## Kategori Bawaan

Kategori dipilih dengan mengetik nomor. Daftar yang tampil mengikuti jenis transaksi yang dipilih (FR-008).

| No | Pemasukan | | No | Pengeluaran |
|:--:|-----------|-|:--:|-------------|
| 1 | Uang Saku | | 1 | Makanan |
| 2 | Gaji | | 2 | Transportasi |
| 3 | Beasiswa | | 3 | Pendidikan |
| 4 | Hadiah | | 4 | Kos dan Tagihan |
| 5 | Lainnya | | 5 | Belanja |
| | | | 6 | Hiburan |
| | | | 7 | Kesehatan |
| | | | 8 | Lainnya |

Contoh tampilan saat menambah pengeluaran:

```
Kategori Pengeluaran:
  1. Makanan
  2. Transportasi
  ...
  8. Lainnya
Pilih kategori (nomor): 1
```
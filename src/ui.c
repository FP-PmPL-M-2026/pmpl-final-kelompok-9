#include "ui.h"
#include "report.h"
#include "utils.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_SIZE 256

void read_line(const char *prompt, char *buf, size_t size)
{
    size_t len;

    if (prompt != NULL) {
        printf("%s", prompt);
        fflush(stdout);
    }
    if (fgets(buf, (int)size, stdin) == NULL) {
        printf("\nInput berakhir. Keluar dari aplikasi.\n");
        exit(0);
    }
    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    trim(buf);
}

int ask_choice(const char *prompt, int min, int max)
{
    char buf[INPUT_SIZE];
    long long v;

    for (;;) {
        read_line(prompt, buf, sizeof buf);
        if (buf[0] == '\0') {
            puts("Pilihan tidak boleh kosong.");
            continue;
        }
        if (!parse_digits(buf, &v) || v < min || v > max) {
            puts("Pilihan tidak valid, coba lagi.");
            continue;
        }
        return (int)v;
    }
}

int ask_yes_no(const char *prompt)
{
    char buf[INPUT_SIZE];

    for (;;) {
        read_line(prompt, buf, sizeof buf);
        if (str_ieq(buf, "y"))
            return 1;
        if (str_ieq(buf, "n"))
            return 0;
        puts("Pilihan tidak valid, ketik y atau n.");
    }
}

void pause_enter(void)
{
    char buf[INPUT_SIZE];
    read_line("\nTekan Enter untuk kembali...", buf, sizeof buf);
}

int ask_type(char *out, int allow_empty)
{
    char buf[INPUT_SIZE];

    for (;;) {
        read_line("Jenis (1 = Pemasukan, 2 = Pengeluaran): ", buf, sizeof buf);
        if (buf[0] == '\0') {
            if (allow_empty)
                return 0;
            puts("Pilihan tidak boleh kosong.");
        } else if (strcmp(buf, "1") == 0) {
            strcpy(out, TYPE_INCOME);
            return 1;
        } else if (strcmp(buf, "2") == 0) {
            strcpy(out, TYPE_EXPENSE);
            return 1;
        } else {
            puts("Pilihan tidak valid.");
        }
    }
}

int ask_category(const char *type, char *out, int allow_empty)
{
    char buf[INPUT_SIZE];
    long long v;
    int n, i;
    const char *const *cats = category_list(type, &n);

    printf("Kategori %s:\n", strcmp(type, TYPE_INCOME) == 0 ? "Pemasukan" : "Pengeluaran");
    for (i = 0; i < n; i++)
        printf("  %d. %s\n", i + 1, cats[i]);
    for (;;) {
        read_line("Pilih kategori (nomor): ", buf, sizeof buf);
        if (buf[0] == '\0') {
            if (allow_empty)
                return 0;
            puts("Pilihan tidak boleh kosong.");
            continue;
        }
        if (!parse_digits(buf, &v) || v < 1 || v > n) {
            printf("Pilihan tidak valid, pilih nomor 1 sampai %d.\n", n);
            continue;
        }
        strcpy(out, cats[v - 1]);
        return 1;
    }
}

int ask_date(const char *prompt, char *out, int allow_empty)
{
    char buf[INPUT_SIZE];

    for (;;) {
        read_line(prompt, buf, sizeof buf);
        if (buf[0] == '\0') {
            if (allow_empty)
                return 0;
            puts("Tanggal tidak boleh kosong.");
        } else if (!is_valid_date(buf)) {
            puts("Tanggal tidak valid. Gunakan format DD-MM-YYYY (contoh: 31-12-2026).");
        } else {
            strcpy(out, buf);
            return 1;
        }
    }
}

int ask_amount(const char *prompt, long long *out, int allow_empty)
{
    char buf[INPUT_SIZE];
    long long v;

    for (;;) {
        read_line(prompt, buf, sizeof buf);
        if (buf[0] == '\0' && allow_empty)
            return 0;
        if (!parse_digits(buf, &v) || v < 1) {
            puts("Jumlah harus berupa angka bulat lebih dari 0 (maksimal 12 digit).");
            continue;
        }
        *out = v;
        return 1;
    }
}

int ask_text(const char *prompt, char *out, size_t max_chars, int allow_empty,
             const char *empty_msg)
{
    char buf[INPUT_SIZE];

    for (;;) {
        read_line(prompt, buf, sizeof buf);
        sanitize_text(buf, max_chars);
        if (buf[0] == '\0') {
            if (allow_empty) {
                out[0] = '\0';
                return 0;
            }
            puts(empty_msg);
            continue;
        }
        strcpy(out, buf);
        return 1;
    }
}

void ask_id(const char *prompt, int *out)
{
    char buf[INPUT_SIZE];
    long long v;

    for (;;) {
        read_line(prompt, buf, sizeof buf);
        if (!parse_digits(buf, &v)) {
            puts("Masukkan ID berupa angka.");
            continue;
        }
        *out = (v > INT_MAX) ? 0 : (int)v;
        return;
    }
}

void ask_month_year(int *month, int *year)
{
    char buf[INPUT_SIZE];
    long long v;

    for (;;) {
        read_line("Bulan (1-12): ", buf, sizeof buf);
        if (parse_digits(buf, &v) && v >= 1 && v <= 12) {
            *month = (int)v;
            break;
        }
        puts("Bulan tidak valid (isi angka 1 sampai 12).");
    }
    for (;;) {
        read_line("Tahun (contoh 2026): ", buf, sizeof buf);
        if (parse_digits(buf, &v) && v >= 1900 && v <= 2999) {
            *year = (int)v;
            break;
        }
        puts("Tahun tidak valid (isi 4 digit, contoh 2026).");
    }
}

void show_manage_menu(TransactionList *list)
{
    for (;;) {
        puts("\n--- KELOLA TRANSAKSI ---");
        puts("1. Tambah Transaksi");
        puts("2. Daftar Transaksi");
        puts("3. Ubah Transaksi");
        puts("4. Hapus Transaksi");
        puts("5. Cari / Filter Transaksi");
        puts("0. Kembali");
        switch (ask_choice("Pilih menu: ", 0, 5)) {
        case 1: add_transaction(list); break;
        case 2: list_transactions(list); break;
        case 3: edit_transaction(list); break;
        case 4: delete_transaction(list); break;
        case 5: filter_transactions(list); break;
        case 0: return;
        }
    }
}

void show_report_menu(TransactionList *list)
{
    for (;;) {
        puts("\n--- LAPORAN KEUANGAN ---");
        puts("1. Laporan Periode Tertentu");
        puts("2. Ringkasan Keuangan Bulanan");
        puts("3. Rincian Pengeluaran per Kategori");
        puts("0. Kembali");
        switch (ask_choice("Pilih menu: ", 0, 3)) {
        case 1: period_report(list); break;
        case 2: monthly_summary(list); break;
        case 3: category_breakdown(list); break;
        case 0: return;
        }
    }
}

void show_main_menu(TransactionList *list)
{
    for (;;) {
        puts("\n=== FINANCE MANAGER ===");
        puts("1. Dashboard");
        puts("2. Kelola Transaksi");
        puts("3. Laporan Keuangan");
        puts("0. Keluar");
        switch (ask_choice("Pilih menu: ", 0, 3)) {
        case 1:
            show_dashboard(list);
            pause_enter();
            break;
        case 2: show_manage_menu(list); break;
        case 3: show_report_menu(list); break;
        case 0:
            puts("Terima kasih telah menggunakan Finance Manager.");
            return;
        }
    }
}

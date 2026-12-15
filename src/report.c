#include "report.h"
#include "ui.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_MIN 0L
#define KEY_MAX 99999999L
#define RECENT_COUNT 5

typedef struct {
    char name[MAX_CATEGORY + 1];
    long long total;
} CategoryTotal;

void calc_totals(const TransactionList *list, long from_key, long to_key,
                 long long *income, long long *expense)
{
    int i;
    *income = 0;
    *expense = 0;
    for (i = 0; i < list->count; i++) {
        const Transaction *t = &list->items[i];
        long k = date_key(t->date);
        if (k < from_key || k > to_key)
            continue;
        if (strcmp(t->type, TYPE_INCOME) == 0)
            *income += t->amount;
        else
            *expense += t->amount;
    }
}

static void print_money_line(const char *label, long long value)
{
    char money[40];
    format_rupiah(value, money, sizeof money);
    printf("%-20s: %s\n", label, money);
}

static void print_totals(long long income, long long expense)
{
    print_money_line("Total Pemasukan", income);
    print_money_line("Total Pengeluaran", expense);
    print_money_line("Selisih", income - expense);
}

static int cmp_asc(const void *x, const void *y)
{
    const Transaction *a = x, *b = y;
    long ka = date_key(a->date), kb = date_key(b->date);
    if (ka != kb)
        return ka < kb ? -1 : 1;
    return a->id - b->id;
}

static int cmp_desc(const void *x, const void *y)
{
    return cmp_asc(y, x);
}

static Transaction *collect(const TransactionList *list, long from_key, long to_key, int *n)
{
    Transaction *a = malloc((size_t)(list->count > 0 ? list->count : 1) * sizeof *a);
    int i, c = 0;

    *n = 0;
    if (a == NULL)
        return NULL;
    for (i = 0; i < list->count; i++) {
        long k = date_key(list->items[i].date);
        if (k >= from_key && k <= to_key)
            a[c++] = list->items[i];
    }
    *n = c;
    return a;
}

void show_dashboard(const TransactionList *list)
{
    long long income, expense;
    Transaction *recent;
    int n, i;

    puts("\n=== DASHBOARD KEUANGAN ===");
    calc_totals(list, KEY_MIN, KEY_MAX, &income, &expense);
    print_money_line("Total Pemasukan", income);
    print_money_line("Total Pengeluaran", expense);
    print_money_line("Saldo Saat Ini", income - expense);

    puts("\nTransaksi Terbaru:");
    if (list->count == 0) {
        puts("Belum ada transaksi.");
        return;
    }
    recent = collect(list, KEY_MIN, KEY_MAX, &n);
    if (recent == NULL) {
        puts("Memori tidak cukup untuk menampilkan transaksi terbaru.");
        return;
    }
    qsort(recent, (size_t)n, sizeof *recent, cmp_desc);
    print_transaction_header();
    for (i = 0; i < n && i < RECENT_COUNT; i++)
        print_transaction_row(&recent[i]);
    free(recent);
}

void period_report(const TransactionList *list)
{
    char from[11], to[11];
    long from_key, to_key;
    long long income, expense;
    Transaction *rows;
    int n, i;

    puts("\n--- LAPORAN PERIODE TERTENTU ---");
    ask_date("Tanggal awal (DD-MM-YYYY): ", from, 0);
    ask_date("Tanggal akhir (DD-MM-YYYY): ", to, 0);
    from_key = date_key(from);
    to_key = date_key(to);
    if (from_key > to_key) {
        puts("Rentang tanggal tidak valid (tanggal awal melebihi tanggal akhir).");
        return;
    }

    printf("\nLaporan %s s/d %s\n", from, to);
    rows = collect(list, from_key, to_key, &n);
    if (rows == NULL) {
        puts("Memori tidak cukup untuk membuat laporan.");
        return;
    }
    if (n == 0) {
        puts("Tidak ada transaksi pada periode ini.");
    } else {
        qsort(rows, (size_t)n, sizeof *rows, cmp_asc);
        print_transaction_header();
        for (i = 0; i < n; i++)
            print_transaction_row(&rows[i]);
    }
    free(rows);
    puts("");
    calc_totals(list, from_key, to_key, &income, &expense);
    print_totals(income, expense);
}

void monthly_summary(const TransactionList *list)
{
    int month, year, i, count = 0;
    long from_key, to_key;
    long long income, expense;

    puts("\n--- RINGKASAN KEUANGAN BULANAN ---");
    ask_month_year(&month, &year);
    from_key = (long)year * 10000L + month * 100L + 1;
    to_key = (long)year * 10000L + month * 100L + 31;

    for (i = 0; i < list->count; i++) {
        long k = date_key(list->items[i].date);
        if (k >= from_key && k <= to_key)
            count++;
    }
    calc_totals(list, from_key, to_key, &income, &expense);
    printf("\nRingkasan Bulan %02d-%04d (%d transaksi)\n", month, year, count);
    if (count == 0)
        puts("Tidak ada transaksi pada bulan ini.");
    print_totals(income, expense);
}

static int cmp_category_desc(const void *x, const void *y)
{
    const CategoryTotal *a = x, *b = y;
    if (a->total != b->total)
        return a->total < b->total ? 1 : -1;
    return strcmp(a->name, b->name);
}

void category_breakdown(const TransactionList *list)
{
    int month, year, i, j, n = 0;
    long from_key, to_key;
    long long total = 0;
    CategoryTotal *cats;
    char money[40];

    puts("\n--- RINCIAN PENGELUARAN PER KATEGORI ---");
    ask_month_year(&month, &year);
    from_key = (long)year * 10000L + month * 100L + 1;
    to_key = (long)year * 10000L + month * 100L + 31;

    cats = malloc((size_t)(list->count > 0 ? list->count : 1) * sizeof *cats);
    if (cats == NULL) {
        puts("Memori tidak cukup untuk membuat rincian.");
        return;
    }
    for (i = 0; i < list->count; i++) {
        const Transaction *t = &list->items[i];
        long k = date_key(t->date);
        if (k < from_key || k > to_key || strcmp(t->type, TYPE_EXPENSE) != 0)
            continue;
        for (j = 0; j < n; j++) {
            if (str_ieq(cats[j].name, t->category))
                break;
        }
        if (j == n) {
            strcpy(cats[n].name, t->category);
            cats[n].total = 0;
            n++;
        }
        cats[j].total += t->amount;
        total += t->amount;
    }

    printf("\nRincian Pengeluaran Bulan %02d-%04d\n", month, year);
    if (n == 0) {
        puts("Tidak ada pengeluaran pada periode ini.");
        free(cats);
        return;
    }
    qsort(cats, (size_t)n, sizeof *cats, cmp_category_desc);
    printf("%-22s %16s %8s\n", "Kategori", "Total", "Persen");
    puts("-----------------------------------------------");
    for (i = 0; i < n; i++) {
        format_rupiah(cats[i].total, money, sizeof money);
        printf("%-22.22s %16s %7.1f%%\n", cats[i].name, money,
               (double)cats[i].total * 100.0 / (double)total);
    }
    puts("-----------------------------------------------");
    format_rupiah(total, money, sizeof money);
    printf("%-22s %16s\n", "Total Pengeluaran", money);
    free(cats);
}

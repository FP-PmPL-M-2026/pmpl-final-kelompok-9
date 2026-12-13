#include "transaction.h"
#include "storage.h"
#include "ui.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *const EXPENSE_CATEGORIES[] = {
    "Makanan", "Transportasi", "Pendidikan", "Kos dan Tagihan",
    "Belanja", "Hiburan", "Kesehatan", "Lainnya"
};
static const char *const INCOME_CATEGORIES[] = {
    "Uang Saku", "Gaji", "Beasiswa", "Hadiah", "Lainnya"
};
#define ARRAY_COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))

const char *const *category_list(const char *type, int *count)
{
    if (strcmp(type, TYPE_INCOME) == 0) {
        *count = ARRAY_COUNT(INCOME_CATEGORIES);
        return INCOME_CATEGORIES;
    }
    *count = ARRAY_COUNT(EXPENSE_CATEGORIES);
    return EXPENSE_CATEGORIES;
}

static void print_category_names(const char *label, const char *type)
{
    int n, i;
    const char *const *cats = category_list(type, &n);
    printf("%s: ", label);
    for (i = 0; i < n; i++)
        printf("%s%s", cats[i], i < n - 1 ? ", " : "\n");
}

void print_category_hint(void)
{
    print_category_names("Kategori pemasukan", TYPE_INCOME);
    print_category_names("Kategori pengeluaran", TYPE_EXPENSE);
}

void list_init(TransactionList *list)
{
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
    list->next_id = 1;
}

void list_free(TransactionList *list)
{
    free(list->items);
    list_init(list);
}

int list_append(TransactionList *list, const Transaction *t)
{
    if (list->count == list->capacity) {
        int new_cap = list->capacity ? list->capacity * 2 : 16;
        Transaction *p = realloc(list->items, (size_t)new_cap * sizeof *p);
        if (p == NULL)
            return 0;
        list->items = p;
        list->capacity = new_cap;
    }
    list->items[list->count++] = *t;
    return 1;
}

int find_by_id(const TransactionList *list, int id)
{
    int i;
    for (i = 0; i < list->count; i++) {
        if (list->items[i].id == id)
            return i;
    }
    return -1;
}

void print_transaction_header(void)
{
    printf("%-5s %-10s %-11s %-20s %16s  %s\n", "ID", "Tanggal", "Jenis",
           "Kategori", "Jumlah", "Keterangan");
    puts("---------------------------------------------------------------------------------------");
}

void print_transaction_row(const Transaction *t)
{
    char money[40];
    format_rupiah(t->amount, money, sizeof money);
    printf("%-5d %-10s %-11s %-20.20s %16s  %s\n", t->id, t->date,
           strcmp(t->type, TYPE_INCOME) == 0 ? "Pemasukan" : "Pengeluaran",
           t->category, money, t->description);
}

static void persist(const TransactionList *list)
{
    if (!save_transactions(list))
        printf("PERINGATAN: gagal menyimpan data ke %s.\n", DATA_FILE);
}

void add_transaction(TransactionList *list)
{
    Transaction t;

    puts("\n--- TAMBAH TRANSAKSI ---");
    memset(&t, 0, sizeof t);
    ask_type(t.type, 0);
    ask_date("Tanggal (DD-MM-YYYY): ", t.date, 0);
    ask_category(t.type, t.category, 0);
    ask_amount("Jumlah (Rp): ", &t.amount, 0);
    ask_text("Keterangan (boleh kosong): ", t.description, MAX_DESC, 1, "");

    t.id = list->next_id;
    if (!list_append(list, &t)) {
        puts("Memori tidak cukup, transaksi tidak ditambahkan.");
        return;
    }
    list->next_id++;
    persist(list);
    printf("Transaksi %d berhasil ditambahkan.\n", t.id);
}

void list_transactions(const TransactionList *list)
{
    int i;

    puts("\n--- DAFTAR TRANSAKSI ---");
    if (list->count == 0) {
        puts("Belum ada transaksi tersimpan.");
        return;
    }
    print_transaction_header();
    for (i = 0; i < list->count; i++)
        print_transaction_row(&list->items[i]);
    printf("Total: %d transaksi\n", list->count);
}

void edit_transaction(TransactionList *list)
{
    int id, idx;
    Transaction t;
    char old_type[8];
    char tmp[MAX_DESC + 1];

    puts("\n--- UBAH TRANSAKSI ---");
    ask_id("Masukkan ID transaksi yang diubah: ", &id);
    idx = find_by_id(list, id);
    if (idx < 0) {
        puts("Transaksi tidak ditemukan.");
        return;
    }
    t = list->items[idx];
    strcpy(old_type, t.type);
    print_transaction_header();
    print_transaction_row(&t);
    puts("Kosongkan isian untuk mempertahankan nilai lama.");

    ask_type(t.type, 1);
    ask_date("Tanggal baru (DD-MM-YYYY): ", t.date, 1);
    if (strcmp(old_type, t.type) != 0) {
        puts("Jenis berubah, pilih kategori yang sesuai.");
        ask_category(t.type, t.category, 0);
    } else {
        ask_category(t.type, t.category, 1);
    }
    ask_amount("Jumlah baru (Rp): ", &t.amount, 1);
    if (ask_text("Keterangan baru (ketik - untuk mengosongkan): ", tmp, MAX_DESC, 1, "")) {
        if (strcmp(tmp, "-") == 0)
            t.description[0] = '\0';
        else
            strcpy(t.description, tmp);
    }

    list->items[idx] = t;
    persist(list);
    printf("Transaksi %d berhasil diubah.\n", id);
}

void delete_transaction(TransactionList *list)
{
    int id, idx;

    puts("\n--- HAPUS TRANSAKSI ---");
    ask_id("Masukkan ID transaksi yang dihapus: ", &id);
    idx = find_by_id(list, id);
    if (idx < 0) {
        puts("Transaksi tidak ditemukan.");
        return;
    }
    print_transaction_header();
    print_transaction_row(&list->items[idx]);
    if (!ask_yes_no("Yakin hapus transaksi ini? (y/n): ")) {
        puts("Penghapusan dibatalkan.");
        return;
    }
    memmove(&list->items[idx], &list->items[idx + 1],
            (size_t)(list->count - idx - 1) * sizeof(Transaction));
    list->count--;
    persist(list);
    printf("Transaksi %d berhasil dihapus.\n", id);
}

void filter_transactions(const TransactionList *list)
{
    char from[11] = "", to[11] = "", type[8] = "", category[MAX_CATEGORY + 1] = "";
    long from_key = 0, to_key = 99999999L;
    int has_from, has_to, has_type, has_cat;
    int i, found = 0;

    puts("\n--- CARI / FILTER TRANSAKSI ---");
    puts("Kosongkan isian untuk melewati kriteria.");
    has_from = ask_date("Dari tanggal (DD-MM-YYYY): ", from, 1);
    has_to = ask_date("Sampai tanggal (DD-MM-YYYY): ", to, 1);
    if (has_from)
        from_key = date_key(from);
    if (has_to)
        to_key = date_key(to);
    if (from_key > to_key) {
        puts("Rentang tanggal tidak valid (tanggal awal melebihi tanggal akhir).");
        return;
    }
    has_type = ask_type(type, 1);
    print_category_hint();
    has_cat = ask_text("Kategori (ketik nama, kosongkan untuk semua): ", category, MAX_CATEGORY, 1, "");

    for (i = 0; i < list->count; i++) {
        const Transaction *t = &list->items[i];
        long k = date_key(t->date);
        if (k < from_key || k > to_key)
            continue;
        if (has_type && strcmp(t->type, type) != 0)
            continue;
        if (has_cat && !str_ieq(t->category, category))
            continue;
        if (found == 0)
            print_transaction_header();
        print_transaction_row(t);
        found++;
    }
    if (found == 0)
        puts("Tidak ada transaksi yang sesuai.");
    else
        printf("Ditemukan %d transaksi.\n", found);
}

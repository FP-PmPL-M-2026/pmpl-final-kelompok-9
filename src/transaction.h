#ifndef TRANSACTION_H
#define TRANSACTION_H

#define MAX_CATEGORY 30
#define MAX_DESC 60
#define TYPE_INCOME "income"
#define TYPE_EXPENSE "expense"

typedef struct {
    int id;
    char date[11];
    char type[8];
    char category[MAX_CATEGORY + 1];
    long long amount;
    char description[MAX_DESC + 1];
} Transaction;

typedef struct {
    Transaction *items;
    int count;
    int capacity;
    int next_id;
} TransactionList;

void list_init(TransactionList *list);
void list_free(TransactionList *list);
int list_append(TransactionList *list, const Transaction *t);
int find_by_id(const TransactionList *list, int id);

const char *const *category_list(const char *type, int *count);
void print_category_hint(void);

void print_transaction_header(void);
void print_transaction_row(const Transaction *t);

void add_transaction(TransactionList *list);
void list_transactions(const TransactionList *list);
void edit_transaction(TransactionList *list);
void delete_transaction(TransactionList *list);
void filter_transactions(const TransactionList *list);

#endif

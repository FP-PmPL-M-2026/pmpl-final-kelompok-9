#ifndef STORAGE_H
#define STORAGE_H

#include "transaction.h"

#define DATA_FILE "transactions.csv"

int load_transactions(TransactionList *list);
int save_transactions(const TransactionList *list);

#endif

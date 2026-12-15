#include "storage.h"
#include "transaction.h"
#include "ui.h"

#include <stdio.h>

int main(void)
{
    TransactionList list;
    int loaded;

    list_init(&list);
    loaded = load_transactions(&list);
    printf("Data dimuat: %d transaksi dari %s\n", loaded, DATA_FILE);

    show_main_menu(&list);

    list_free(&list);
    return 0;
}

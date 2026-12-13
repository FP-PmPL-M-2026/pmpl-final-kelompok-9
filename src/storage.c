#include "storage.h"
#include "utils.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

#define LINE_SIZE 512

static int parse_line(char *line, Transaction *t)
{
    char *fields[6];
    char *p = line;
    long long id, amount;
    int i;

    for (i = 0; i < 5; i++) {
        char *comma = strchr(p, ',');
        if (comma == NULL)
            return 0;
        *comma = '\0';
        fields[i] = p;
        p = comma + 1;
    }
    fields[5] = p;

    if (!parse_digits(fields[0], &id) || id < 1 || id > INT_MAX)
        return 0;
    if (!is_valid_date(fields[1]))
        return 0;
    if (strcmp(fields[2], TYPE_INCOME) != 0 && strcmp(fields[2], TYPE_EXPENSE) != 0)
        return 0;
    if (fields[3][0] == '\0' || strlen(fields[3]) > MAX_CATEGORY)
        return 0;
    if (!parse_digits(fields[4], &amount) || amount < 1)
        return 0;
    if (strlen(fields[5]) > MAX_DESC)
        return 0;

    t->id = (int)id;
    strcpy(t->date, fields[1]);
    strcpy(t->type, fields[2]);
    strcpy(t->category, fields[3]);
    t->amount = amount;
    strcpy(t->description, fields[5]);
    return 1;
}

int load_transactions(TransactionList *list)
{
    FILE *fp = fopen(DATA_FILE, "r");
    char line[LINE_SIZE];
    int line_no = 0;

    if (fp == NULL)
        return 0;

    while (fgets(line, sizeof line, fp) != NULL) {
        size_t len = strlen(line);
        Transaction t;
        int too_long = 0;

        line_no++;
        if (len > 0 && line[len - 1] == '\n') {
            line[--len] = '\0';
        } else if (!feof(fp)) {
            int c;
            too_long = 1;
            while ((c = fgetc(fp)) != '\n' && c != EOF)
                ;
        }
        if (len > 0 && line[len - 1] == '\r')
            line[--len] = '\0';

        if (len == 0)
            continue;
        if (line_no == 1 && strncmp(line, "id,", 3) == 0)
            continue;

        if (too_long || !parse_line(line, &t)) {
            printf("PERINGATAN: baris %d di %s rusak dan dilewati.\n", line_no, DATA_FILE);
            continue;
        }
        if (find_by_id(list, t.id) >= 0) {
            printf("PERINGATAN: baris %d memakai ID ganda dan dilewati.\n", line_no);
            continue;
        }
        if (!list_append(list, &t)) {
            printf("PERINGATAN: memori tidak cukup, sisa data tidak dimuat.\n");
            break;
        }
        if (t.id >= list->next_id)
            list->next_id = t.id + 1;
    }
    fclose(fp);
    return list->count;
}

int save_transactions(const TransactionList *list)
{
    FILE *fp = fopen(DATA_FILE, "w");
    int i;

    if (fp == NULL)
        return 0;
    fprintf(fp, "id,date,type,category,amount,description\n");
    for (i = 0; i < list->count; i++) {
        const Transaction *t = &list->items[i];
        fprintf(fp, "%d,%s,%s,%s,%lld,%s\n", t->id, t->date, t->type,
                t->category, t->amount, t->description);
    }
    if (ferror(fp)) {
        fclose(fp);
        return 0;
    }
    return fclose(fp) == 0;
}

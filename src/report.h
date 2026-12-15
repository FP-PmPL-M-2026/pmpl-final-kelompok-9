#ifndef REPORT_H
#define REPORT_H

#include "transaction.h"

void calc_totals(const TransactionList *list, long from_key, long to_key,
                 long long *income, long long *expense);

void show_dashboard(const TransactionList *list);
void period_report(const TransactionList *list);
void monthly_summary(const TransactionList *list);
void category_breakdown(const TransactionList *list);

#endif

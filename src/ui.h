#ifndef UI_H
#define UI_H

#include <stddef.h>
#include "transaction.h"

void read_line(const char *prompt, char *buf, size_t size);
int ask_choice(const char *prompt, int min, int max);
int ask_yes_no(const char *prompt);
void pause_enter(void);

int ask_type(char *out, int allow_empty);
int ask_category(const char *type, char *out, int allow_empty);
int ask_date(const char *prompt, char *out, int allow_empty);
int ask_amount(const char *prompt, long long *out, int allow_empty);
int ask_text(const char *prompt, char *out, size_t max_chars, int allow_empty,
             const char *empty_msg);
void ask_id(const char *prompt, int *out);
void ask_month_year(int *month, int *year);

void show_main_menu(TransactionList *list);
void show_manage_menu(TransactionList *list);
void show_report_menu(TransactionList *list);

#endif

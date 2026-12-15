#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

int days_in_month(int month, int year);
int is_valid_date(const char *s);
long date_key(const char *s);
void trim(char *s);
void sanitize_text(char *s, size_t max_chars);
int str_ieq(const char *a, const char *b);
int parse_digits(const char *s, long long *out);
void format_rupiah(long long value, char *out, size_t size);

#endif

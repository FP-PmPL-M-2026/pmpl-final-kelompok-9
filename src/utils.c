#include "utils.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static int is_leap(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int days_in_month(int month, int year)
{
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12)
        return 0;
    if (month == 2 && is_leap(year))
        return 29;
    return days[month - 1];
}

static int parse_date(const char *s, int *d, int *m, int *y)
{
    int i;
    if (s == NULL || strlen(s) != 10)
        return 0;
    for (i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            if (s[i] != '-')
                return 0;
        } else if (!isdigit((unsigned char)s[i])) {
            return 0;
        }
    }
    *d = (s[0] - '0') * 10 + (s[1] - '0');
    *m = (s[3] - '0') * 10 + (s[4] - '0');
    *y = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    return 1;
}

int is_valid_date(const char *s)
{
    int d, m, y;
    if (!parse_date(s, &d, &m, &y))
        return 0;
    if (y < 1900 || m < 1 || m > 12)
        return 0;
    return d >= 1 && d <= days_in_month(m, y);
}

long date_key(const char *s)
{
    int d, m, y;
    if (!is_valid_date(s))
        return -1;
    parse_date(s, &d, &m, &y);
    return (long)y * 10000L + m * 100L + d;
}

void trim(char *s)
{
    size_t len = strlen(s);
    size_t start = 0;
    while (len > 0 && isspace((unsigned char)s[len - 1]))
        s[--len] = '\0';
    while (s[start] != '\0' && isspace((unsigned char)s[start]))
        start++;
    if (start > 0)
        memmove(s, s + start, strlen(s + start) + 1);
}

void sanitize_text(char *s, size_t max_chars)
{
    size_t i;
    for (i = 0; s[i] != '\0'; i++) {
        if (s[i] == ',' || s[i] == '\n' || s[i] == '\r' || s[i] == '\t')
            s[i] = ' ';
    }
    trim(s);
    if (strlen(s) > max_chars) {
        s[max_chars] = '\0';
        trim(s);
    }
}

int str_ieq(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

int parse_digits(const char *s, long long *out)
{
    size_t i, len = strlen(s);
    long long v = 0;
    if (len == 0 || len > 12)
        return 0;
    for (i = 0; i < len; i++) {
        if (!isdigit((unsigned char)s[i]))
            return 0;
        v = v * 10 + (s[i] - '0');
    }
    *out = v;
    return 1;
}

/* Format angka menjadi Rupiah, contoh: 1500000 -> "Rp 1.500.000" */
void format_rupiah(long long value, char *out, size_t size)
{
    char digits[32];
    char grouped[48];
    size_t len, i, j = 0;
    unsigned long long v = value < 0 ? -(unsigned long long)value
                                     : (unsigned long long)value;

    snprintf(digits, sizeof digits, "%llu", v);
    len = strlen(digits);
    for (i = 0; i < len; i++) {
        if (i > 0 && (len - i) % 3 == 0)
            grouped[j++] = '.';
        grouped[j++] = digits[i];
    }
    grouped[j] = '\0';
    snprintf(out, size, "%sRp %s", value < 0 ? "-" : "", grouped);
}

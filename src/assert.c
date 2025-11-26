#include <nurse.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMPL            \
    switch (op) {       \
    case EQ:            \
        return a == b;  \
    case NE:            \
        return a != b;  \
    case LT:            \
        return a < b;   \
    case LE:            \
        return a <= b;  \
    case GT:            \
        return a > b;   \
    case GE:            \
        return a >= b;  \
    }

bool nurse_cmp_int(int32_t a, int32_t b, enum __nurse_cmp_op op)
{
    IMPL
}

bool nurse_cmp_long(int64_t a, int64_t b, enum __nurse_cmp_op op)
{
    IMPL
}

bool nurse_cmp_uint(uint32_t a, uint32_t b, enum __nurse_cmp_op op)
{
    IMPL
}

bool nurse_cmp_ulong(uint64_t a, uint64_t b, enum __nurse_cmp_op op)
{
    IMPL
}

bool nurse_cmp_double(double a, double b, enum __nurse_cmp_op op)
{
    IMPL
}

bool nurse_cmp_str(const char *a, const char *b, enum __nurse_cmp_op op)
{
    if (a == NULL || b == NULL) return false;

    switch (op) {
        case EQ:
            return strcmp(a, b) == 0;
        case NE:
            return strcmp(a, b) != 0;
        case LT:
            return strcmp(a, b) < 0;
        case LE:
            return strcmp(a, b) <= 0;
        case GT:
            return strcmp(a, b) > 0;
        case GE:
            return strcmp(a, b) >= 0;
    }
}

bool nurse_cmp_ptr(const void *a, const void *b, enum __nurse_cmp_op op)
{
    IMPL
}

static const char *pretty_function(const char *in);

/* nstrtocat - how many strings there are to concat to pass to fmt function */
void nurse_assert(const char *file, const char *function, size_t line,
    bool res, int nstrtocat, ...)
{
    if (res == true) return;

    fprintf(stderr, "\e[31;1massert\e[0m at %s:%ld in %s()\n    ",
        (strrchr(file, '/') + 1), line, pretty_function(function));

    va_list list;
    va_start(list, nstrtocat);

    if (nstrtocat == 1) {
        const char *fmt = va_arg(list, const char *);
        vfprintf(stderr, fmt, list);
    } else {
        const char **strings = malloc(nstrtocat * sizeof(const char*));
        int final_size = 1;

        for (int i = 0; i < nstrtocat; i++) {
            strings[i] = va_arg(list, const char *);
            final_size += strlen(strings[i]);
        }

        char *fmt = calloc(final_size, sizeof(char));
        for (int i = 0; i < nstrtocat; i++)
            strcat(fmt, strings[i]);

        vfprintf(stderr, fmt, list);
    }
    fputs("\n\n", stderr);

    abort();
}

static const char *pretty_function(const char *in)
{
    if (in == strstr(in, "nurse_test_"))
        return in + 11;

    return in;
}

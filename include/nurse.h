#ifndef NURSE_H
#define NURSE_H

#include <stddef.h>
#include <inttypes.h>
#include <stdbool.h>

#define TEST(name) static void nurse_test_##name(void)
#define SUITE(name)                                             \
    static void nurse_suite_##name(struct nurse_ctx *ctx);      \
    static const struct nurse_suite nurse_suite_desc_## name    \
    __attribute__((used, section("nurse_suites"))) = {          \
        .suite_name = #name,                                    \
        .fn = nurse_suite_##name                                \
    };                                                          \
    static void nurse_suite_##name(struct nurse_ctx *ctx)
#define RUN_TEST(name) nurse_run_test(ctx, #name, nurse_test_##name)

/* Asserts */
enum __nurse_cmp_op {
    EQ, NE, LT, LE, GT, GE
};

#define __NURSE_LIST_OF_TYPES   \
    __NURSE_X(int32_t,  int)    \
    __NURSE_X(int64_t,  long)   \
    __NURSE_X(uint32_t, uint)   \
    __NURSE_X(uint64_t, ulong)  \
    __NURSE_X(double,   double) \
    __NURSE_X(const char*, str) \
    __NURSE_X(const void*, ptr)

#define __NURSE_X(type, subname) \
    bool nurse_cmp_##subname(type a, type b, enum __nurse_cmp_op op);

__NURSE_LIST_OF_TYPES
#undef __NURSE_X

#undef __NURSE_LIST_OF_TYPES

#define __NURSE_LIST_OF_TYPES       \
    __NURSE_X(int8_t,   int)        \
    __NURSE_X(int16_t,  int)        \
    __NURSE_X(int32_t,  int)        \
    __NURSE_X(int64_t,  long)       \
    __NURSE_X(uint8_t,  uint)       \
    __NURSE_X(uint16_t, uint)       \
    __NURSE_X(uint32_t, uint)       \
    __NURSE_X(uint64_t, ulong)      \
    __NURSE_X(float,    double)     \
    __NURSE_X(double,   double)     \
    __NURSE_X(const char*,    str)

#define __NURSE_LIST_OF_FORMATS         \
    __NURSE_X_FMT(int8_t,   "%"PRId8)   \
    __NURSE_X_FMT(int16_t,  "%"PRId16)  \
    __NURSE_X_FMT(int32_t,  "%"PRId32)  \
    __NURSE_X_FMT(int64_t,  "%"PRId64)  \
    __NURSE_X_FMT(uint8_t,  "%"PRIu8)   \
    __NURSE_X_FMT(uint16_t, "%"PRIu16)  \
    __NURSE_X_FMT(uint32_t, "%"PRIu32)  \
    __NURSE_X_FMT(uint64_t, "%"PRIu64)  \
    __NURSE_X_FMT(float,    "%f")       \
    __NURSE_X_FMT(double,   "%f")       \
    __NURSE_X_FMT(char*,  "%s")

#define __NURSE_X(type, subname) type: nurse_cmp_##subname,
#define __NURSE_ASSERT_CMP(a, b, op) _Generic((a),  \
        __NURSE_LIST_OF_TYPES                       \
        default: nurse_cmp_ptr                      \
        )(a, b, op)
#define __NURSE_X_FMT(type, fmt) type: fmt,
#define __NURSE_FMT(a) _Generic((a),    \
        __NURSE_LIST_OF_FORMATS         \
        default: "%p"                   \
        )

#define ASSERT_TRUE(expr) \
    nurse_assert(__FILE__, __FUNCTION__, __LINE__, ((expr) == true), 1, \
    "%d is not true", expr)

#define ASSERT_FALSE(expr) \
    nurse_assert(__FILE__, __FUNCTION__, __LINE__, ((expr) == false), 1, \
    "%d is not false", expr)

#define ASSERT_EQ(a, b) do {                                \
    bool res = __NURSE_ASSERT_CMP(a, b, EQ);                \
    const char *fmt = __NURSE_FMT(a);                       \
    nurse_assert(__FILE__, __FUNCTION__, __LINE__, res, 5,  \
    "'", fmt, "' != '", fmt, "'",a , b);                    \
} while (0)

#define ASSERT_NE(a, b) do {                                \
    bool res = __NURSE_ASSERT_CMP(a, b, EQ);                \
    const char *fmt = __NURSE_FMT(a);                       \
    nurse_assert(__FILE__, __FUNCTION__, __LINE__, res, 5,  \
    "'", fmt, "' == '", fmt, "'",a , b);                    \
} while (0)

#define ASSERT_LT(a, b) do {                                \
    bool res = __NURSE_ASSERT_CMP(a, b, EQ);                \
    const char *fmt = __NURSE_FMT(a);                       \
    nurse_assert(__FILE__, __FUNCTION__, __LINE__, res, 5,  \
    "'", fmt, "' > '", fmt, "'",a , b);                     \
} while (0)

#define ASSERT_LE(a, b) do {                                \
    bool res = __NURSE_ASSERT_CMP(a, b, EQ);                \
    const char *fmt = __NURSE_FMT(a);                       \
    nurse_assert(__FILE__, __FUNCTION__, __LINE__, res, 5,  \
    "'", fmt, "' >= '", fmt, "'",a , b);                    \
} while (0)

#define ASSERT_GT(a, b) do {                                \
    bool res = __NURSE_ASSERT_CMP(a, b, EQ);                \
    const char *fmt = __NURSE_FMT(a);                       \
    nurse_assert(__FILE__, __FUNCTION__, __LINE__, res, 5,  \
    "'", fmt, "' < '", fmt, "'",a , b);                     \
} while (0)

#define ASSERT_GE(a, b) do {                                \
    bool res = __NURSE_ASSERT_CMP(a, b, EQ);                \
    const char *fmt = __NURSE_FMT(a);                       \
    nurse_assert(__FILE__, __FUNCTION__, __LINE__, res, 5,  \
    "'", fmt, "' <= '", fmt, "'",a , b);                    \
} while (0)

// #define ASSERT_MEM_EQ(a, b, n)
// #define ASSERT_MEM_NE(a, b, n)

#define ASSERT_NULL(ptr) \
    nurse_assert(__FILE__, __FUNCTION__, __LINE__, ((expr) == NULL), 1, \
    "%p is not NULL", expr)

#define ASSERT_NOT_NULL(ptr) \
    nurse_assert(__FILE__, __FUNCTION__, __LINE__, ((expr) != NULL), 1, \
    "%p is NULL", expr)


/* The rest of API */
struct nurse_ctx;
struct nurse_suite {
    const char *suite_name;
    void (*fn)(struct nurse_ctx *ctx);
};

void nurse_run_test(struct nurse_ctx *ctx, const char *name,
    void (*test_fn)(void));
/* nstrtocat - how many strings there are to concat to pass to fmt function */
void nurse_assert(const char *file, const char *function, size_t line,
    bool res, int nstrtocat, ...);
int main(int argc, char **argv);

#ifndef NURSE_ONLY_CONST

#define test(name) TEST(name)
#define suite(name) SUITE(name)
#define run_test(name) RUN_TEST(name)

/* Asserts */
#define assert_true(expr) ASSERT_TRUE(expr)
#define assert_false(expr) ASSERT_FALSE(expr)
#define assert_eq(a, b) ASSERT_EQ(a, b)
#define assert_ne(a, b) ASSERT_NE(a, b)
#define assert_lt(a, b) ASSERT_LT(a, b)
#define assert_le(a, b) ASSERT_LE(a, b)
#define assert_gt(a, b) ASSERT_GT(a, b)
#define assert_ge(a, b) ASSERT_GE(a, b)
// #define assert_mem_eq(a, b, n) #define ASSERT_MEM_EQ(a, b, n)
// #define assert_mem_ne(a, b, n) #define ASSERT_MEM_NE(a, b, n)
#define assert_null(ptr) ASSERT_NULL(ptr)
#define assert_not_null(ptr) ASSERT_NOT_NULL(ptr)

#endif

#endif

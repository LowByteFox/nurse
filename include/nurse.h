#ifndef NURSE_H
#define NURSE_H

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

struct nurse_ctx;
struct nurse_suite {
    const char *suite_name;
    void (*fn)(struct nurse_ctx *ctx);
};

void nurse_run_test(struct nurse_ctx *ctx, const char *name,
    void (*test_fn)(void));
int main(int argc, char **argv);

#ifndef NURSE_ONLY_CONST

#define test(name) TEST(name)
#define suite(name) SUITE(name)
#define run_test(name) RUN_TEST(name)

#endif

#endif

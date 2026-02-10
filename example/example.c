#include <assert.h>
#include <nurse.h>
#include <stdio.h>
#include <stdlib.h>

TEST(foo) {
    printf("Hello, World!\n");
}

TEST(bar) {
    fprintf(stderr, "owo\n");
    exit(1);
}

TEST(baz) {
    ASSERT_EQ("hello", "world");
    ASSERT_EQ(1, 1);
}

TEST(spam) {
    ASSERT_NE(1, 2);
}

SUITE(abc) {
    RUN_TEST(foo);
    RUN_TEST(baz);
    RUN_TEST(bar);
}

SUITE(fish) {
    RUN_TEST(foo);
    RUN_TEST(bar);
    RUN_TEST(spam);
}

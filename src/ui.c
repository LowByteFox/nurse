#include "runner.h"
#include "signal.h"
#include "ui.h"
#include <nurse.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>

void nurse_ui_handle_suite(const char *name)
{
    int out = printf("Test suite: ");
    out += strlen(name) + 1;
    int max_len = UI_WIDTH - out - 4;

    printf("\e[36;1m%s\e[0m ", name);

    for (int i = 0; i < max_len; i++) {
        putchar(' ');
    }
    printf(" |\n");
}

void nurse_ui_handle_result(struct nurse_ctx *ctx, const char *name,
    struct runner *runner)
{
    int status = get_status(runner->result);
    int max_width = UI_WIDTH - 8;
    int max_len = max_width - 1 - (status == OK ? 3 /* ok */ : 5 /* fail */);
    int len = strlen(name);

    printf("    ");

    if (len > max_len) {
        printf("%*.s", max_len, name);
    } else {
        printf("%s ", name);
        for (int i = 0; i < max_len - len; i++) putchar('.');
    }

    if (status == OK) {
        printf(" \e[32;1mok\e[0m |\n");
    } else {
        printf(" \e[31;1mfail\e[0m |\n");
        if (runner->stdout_buffer.head.buffer != NULL) {
            printf("stdout:\n");
            buffer_print(&runner->stdout_buffer, stderr);
            if (runner->stderr_buffer.head.buffer != NULL) putchar('\n');
        }
        
        if (runner->stderr_buffer.head.buffer != NULL) {
            printf("stderr:\n");
            buffer_print(&runner->stderr_buffer, stderr);
        }
    }
}

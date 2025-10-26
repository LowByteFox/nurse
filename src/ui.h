#ifndef UI_H
#define UI_H

#include <nurse.h>
#include "runner.h"

#define UI_WIDTH 80

void nurse_ui_handle_suite(const char *name);
void nurse_ui_handle_result(struct nurse_ctx *ctx, const char *name,
    struct runner *runner);
void nurse_ui_handle_summary(struct nurse_ctx *ctx);

#endif

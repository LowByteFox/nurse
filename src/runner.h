#ifndef RUNNER_H
#define RUNNER_H

#include "buffer.h"

struct runner {
    void (*fn)(void);
    int result;
    struct buffer stdout_buffer;
    struct buffer stderr_buffer;
};

void runner_run(struct runner *self);

#endif

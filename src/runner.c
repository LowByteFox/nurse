#include <nurse.h>
#include "runner.h"
#include "buffer.h"
#include "signal.h"
#include "ui.h"

#include <stdlib.h>
#include <sys/poll.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

extern const struct nurse_suite __start_nurse_suites[];
extern const struct nurse_suite __stop_nurse_suites[];

struct nurse_ctx {
    int suites_ran, suites_failed;
    int tests_ran, tests_failed;
    int failed;
};

int main(int argc, char **argv)
{
    const struct nurse_suite* s;
    struct nurse_ctx ctx = { 0 };

    for (s = __start_nurse_suites; s < __stop_nurse_suites; s++) {
        nurse_ui_handle_suite(s->suite_name);
        ctx.failed = 0;
        s->fn(&ctx);

        if (ctx.failed)
            ctx.suites_failed++;

        ctx.suites_ran++;
    }

    nurse_ui_handle_summary(&ctx);
}

void nurse_run_test(struct nurse_ctx *ctx, const char *name,
    void (*test_fn)(void))
{
    struct runner runner = { 0 };
    runner.fn = test_fn;

    runner_run(&runner);

    nurse_ui_handle_result(ctx, name, &runner);

    int status = get_status(runner.result);

    if (status != OK) {
        ctx->failed = 1;
        ctx->tests_failed++;
    }

    ctx->tests_ran++;
}

void nurse_ui_handle_summary(struct nurse_ctx *ctx)
{
    printf("\n🦈 nurse summary:\n");
    printf("    Test Suites: ");

    if (ctx->suites_failed > 0) {
        printf("\e[31;1m%d failed\e[0m, ", ctx->suites_failed);
    }

    printf("\e[32;1m%d passed\e[0m, ", ctx->suites_ran - ctx->suites_failed);
    printf("%d total\n", ctx->suites_ran);
    printf("    Tests:       ");

    if (ctx->tests_failed > 0) {
        printf("\e[31;1m%d failed\e[0m, ", ctx->tests_failed);
    }

    printf("\e[32;1m%d passed\e[0m, ", ctx->tests_ran - ctx->tests_failed);
    printf("%d total\n", ctx->tests_ran);
}

void runner_run(struct runner *self)
{
    int stdout_pipe[2], stderr_pipe[2];
    pid_t pid;

    pipe(stdout_pipe);
    pipe(stderr_pipe);

    if ((pid = fork()) == 0) {
        close(stdout_pipe[0]);
        close(stderr_pipe[0]);

        dup2(stdout_pipe[1], STDOUT_FILENO);
        dup2(stderr_pipe[1], STDERR_FILENO);

        self->fn();

        close(stdout_pipe[1]);
        close(stderr_pipe[1]);

        exit(0);
    } else {
        int status;

        close(stdout_pipe[1]);
        close(stderr_pipe[1]);

        struct pollfd fds[2];
        fds[0].fd = stdout_pipe[0];
        fds[0].events = POLLIN;
        fds[1].fd = stderr_pipe[0];
        fds[1].events = POLLIN;

        while (1) {
            int res = poll(fds, 2, -1);

            for (int i = 0; i < 2; i++) {
                if (fds[i].revents & POLLIN) {
                    char *buf = buffer_next(i == 0 ? &self->stdout_buffer :
                        &self->stderr_buffer);


                    int n = read(fds[i].fd, buf, BUFFER_SIZE - 1);
                    buf[n] = 0;
                }
            }

            if (waitpid(pid, &status, WNOHANG) > 0)
                break;
        }

        self->result = status;

        close(stdout_pipe[0]);
        close(stderr_pipe[0]);
    }
}

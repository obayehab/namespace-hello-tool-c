#define _GNU_SOURCE
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <sys/wait.h>
#include "namespace.h"

#define STACK_SIZE (1024 * 1024)

struct child_args {
    const char *hostname;
};

void print_ns_info(const char *label)
{
    const char *names[] = {"uts", "pid", "ipc", "net"};
    char host[64];
    char path[64];
    char link[64];
    ssize_t n;
    int i;

    if (gethostname(host, sizeof(host)) == -1)
        strcpy(host, "unknown");

    printf("  [%s]\n", label);
    printf("    Hostname : %s\n", host);
    printf("    PID      : %d\n", getpid());

    for (i = 0; i < 4; i++) {
        snprintf(path, sizeof(path), "/proc/self/ns/%s", names[i]);
        n = readlink(path, link, sizeof(link) - 1);
        if (n == -1) {
            printf("    %-3s namespace : unavailable\n", names[i]);
            continue;
        }
        link[n] = '\0';
        printf("    %-3s namespace : %s\n", names[i], link);
    }
}

static int child_main(void *arg)
{
    struct child_args *args = (struct child_args *)arg;

    if (args->hostname != NULL) {
        if (sethostname(args->hostname, strlen(args->hostname)) == -1) {
            perror("sethostname");
            return 1;
        }
    }

    printf("\n  Hello from inside the new namespace!\n");
    print_ns_info("INSIDE (child)");
    fflush(stdout);
    return 0;
}

static int run_in_namespace(int flags, const char *new_hostname)
{
    struct child_args args;
    char *stack;
    pid_t pid;
    pid_t waited;
    int status;

    args.hostname = (flags & CLONE_NEWUTS) ? new_hostname : NULL;

    stack = malloc(STACK_SIZE);
    if (stack == NULL) {
        perror("malloc");
        return -1;
    }

    printf("\n  Creating a child in a new namespace...\n");
    fflush(stdout);

    pid = clone(child_main, stack + STACK_SIZE, flags | SIGCHLD, &args);
    if (pid == -1) {
        perror("clone (make sure the program is run with sudo)");
        free(stack);
        return -1;
    }

    do {
        waited = waitpid(pid, &status, 0);
    } while (waited == -1 && errno == EINTR);

    free(stack);

    if (waited == -1) {
        perror("waitpid");
        return -1;
    }

    if (WIFEXITED(status)) {
        if (WEXITSTATUS(status) == 0)
            return 0;

        fprintf(stderr, "Child process exited with status %d.\n",
                WEXITSTATUS(status));
        return -1;
    }

    if (WIFSIGNALED(status)) {
        fprintf(stderr, "Child process was terminated by signal %d.\n",
                WTERMSIG(status));
        return -1;
    }

    fprintf(stderr, "Child process ended unexpectedly.\n");
    return -1;
}

int run_uts_demo(void)
{
    return run_in_namespace(CLONE_NEWUTS, "hello-uts");
}

int run_pid_demo(void)
{
    return run_in_namespace(CLONE_NEWPID, NULL);
}

int run_all_demo(void)
{
    return run_in_namespace(CLONE_NEWUTS | CLONE_NEWPID |
                            CLONE_NEWIPC | CLONE_NEWNET,
                            "hello-all");
}

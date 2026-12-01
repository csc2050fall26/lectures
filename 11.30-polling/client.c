#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define SIZE 80

int main(int argc, char *argv[]) {
    struct addrinfo hints = {0}, *addr;
    int fd;
    char buf[SIZE + 1];

    /* NOTE: This program, the client, will actively attempt to connect to the
     *       server, which requires knowing the address of the device on which
     *       the server is running and the port with which it is associated. */

    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    getaddrinfo(argv[1], argv[2], &hints, &addr);

    fd = socket(addr->ai_family, addr->ai_socktype, addr->ai_protocol);
    connect(fd, addr->ai_addr, addr->ai_addrlen);

    while (fgets(buf, sizeof(char) * SIZE, stdin) != NULL) {
        int i = 0, n = strlen(buf);
        buf[n - 1] = '\0';

        while (i < n) {
            i += write(fd, buf + i, n - i);
        }
    }

    close(fd);
    freeaddrinfo(addr);
    return EXIT_SUCCESS;
}

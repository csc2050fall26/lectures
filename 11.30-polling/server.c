#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include <netdb.h>
#include <poll.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

extern int errno;

#define SIZE 80
#define MAXCLIENTS 16

int main(int argc, char *argv[]) {
    struct addrinfo hints = {0}, *addr;
    int fd, nfd, i;
    struct pollfd clients[MAXCLIENTS + 1];

    /* NOTE: This program, the server, will already be running, passively
     *       waiting for clients to attempt to connect to it. Thus, the server
     *       need not know the clients' addresses ahead of time. */

    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;
    getaddrinfo(NULL, argv[1], &hints, &addr);

    /* NOTE: For simplicity, we assume we will never need to handle more than
     *       16 clients, which means we need an array of 17 descriptors: the
     *       16 client sockets plus the 1 bound and listening socket. */

    fd = socket(addr->ai_family, addr->ai_socktype, addr->ai_protocol);
    bind(fd, addr->ai_addr, addr->ai_addrlen);
    listen(fd, MAXCLIENTS);
    clients[0].fd = fd;
    fcntl(clients[0].fd, F_SETFL, O_NONBLOCK);
    clients[0].events = POLLIN;
    nfd = 1;

    /* NOTE: Since "poll" doesn't know if one of the descriptors is more
     *       important than the others, it just returns the number that are
     *       ready for I/O; we have to search for which those are. */

    while (poll(clients, nfd, nfd > 1 ? -1 : 10000) > 0) {
        for (i = 0; i < nfd; i++) {
            if (clients[i].revents & POLLIN) {
                if (i == 0) {
                    /* NOTE: If the listening socket has input, accept a new
                     *       connection, make its socket non-blocking, and add
                     *       it to the array of polled descriptors. */

                    clients[nfd].fd = accept(fd, NULL, NULL);
                    fcntl(clients[nfd].fd, F_SETFL, O_NONBLOCK);
                    clients[nfd].events = POLLIN;
                    nfd++;
                }
                else {
                    int n;
                    char buf[SIZE + 1];

                    while ((n = read(clients[i].fd, buf, SIZE)) > 0) {
                        buf[n] = '\0';
                        printf("Read \"%s\" from the client socket.\n", buf);
                    }

                    /* NOTE: With the client sockets set to non-blocking, we
                     *       only want to close our socket if "read" actually
                     *       returned EOF. */

                    if (n == 0 || errno != EAGAIN) {
                        close(clients[i].fd);
                        clients[i] = clients[nfd - 1];
                        nfd--;
                    }
                }
            }
        }
    }

    close(fd);
    freeaddrinfo(addr);
    return EXIT_SUCCESS;
}

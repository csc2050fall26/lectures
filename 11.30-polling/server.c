#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include <netdb.h>
#include <poll.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

#define SIZE 80
#define MAXCLIENTS 16

extern int errno;

int main(int argc, char *argv[]) {
    struct addrinfo hints = {0}, *addr;
    int fd, nfd;
    struct pollfd clients[MAXCLIENTS + 1];

    /* NOTE: This program, the server, will already be running, passively
     *       waiting for clients to attempt to connect to it. Thus, the server
     *       need not know the clients' addresses ahead of time. */

    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;
    getaddrinfo(NULL, argv[1], &hints, &addr);

    fd = socket(addr->ai_family, addr->ai_socktype, addr->ai_protocol);
    bind(fd, addr->ai_addr, addr->ai_addrlen);
    listen(fd, MAXCLIENTS);

    /* NOTE: For simplicity, we will handle at most 16 clients, which means we
     *       need to poll an array of 17 descriptors: the 16 sockets connected
     *       to clients plus the 1 bound socket for listening. */

    clients[0].fd = fd;
    fcntl(fd, F_SETFL, O_NONBLOCK);
    clients[0].events = POLLIN;
    nfd = 1;

    /* NOTE: If there are clients connected, "poll" will wait indefinitely for
     *       one of them to provide input, otherwise, it will wait at most 30
     *       seconds before breaking the loop. */

    while (poll(clients, nfd, nfd > 1 ? -1 : 30000) > 0) {
        int i;

        for (i = 0; i < nfd; i++) {
            if (clients[i].revents & POLLIN) {

                /* NOTE: If it's the original listening socket that has input,
                 *       we must accept a new connection: set the new client's
                 *       socket to non-blocking and add it to the array. */

                if (clients[i].fd == fd) {
                    clients[nfd].fd = accept(fd, NULL, NULL);
                    fcntl(clients[nfd].fd, F_SETFL, O_NONBLOCK);
                    clients[nfd].events = POLLIN;
                    nfd++;
                }

                /* NOTE: Else, a client has sent us data; with its socket set
                 *       non-blocking, we don't want to close a connection
                 *       unless the client is actually out of data. */

                else {
                    int n;
                    char buf[SIZE + 1];

                    while ((n = read(clients[i].fd, buf, SIZE)) > 0) {
                        buf[n] = '\0';
                        printf("Read \"%s\" from the client socket.\n", buf);
                    }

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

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
    int fd, nfds, i;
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
    fcntl(fd, F_SETFL, O_NONBLOCK);
    clients[0].events = POLLIN;
    nfds = 1;

    /* NOTE: Since "poll" doesn't know if one of the descriptors is more
     *       important than the others, it just returns the number that are
     *       ready for I/O; we have to search for which those are. */

    while (poll(clients, nfds, nfds > 1 ? -1 : 30000) > 0) {
        for (i = 0; i < nfds; i++) {
            if (clients[i].revents & POLLIN) {

                /* NOTE: If it's the original listening socket that has input,
                 *       we must accept a new connection: set the new client's
                 *       socket to non-blocking and add it to the array. */

                if (clients[i].fd == fd) {
                    clients[nfds].fd = accept(fd, NULL, NULL);
                    fcntl(clients[nfds].fd, F_SETFL, O_NONBLOCK);
                    clients[nfds].events = POLLIN;
                    nfds++;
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
                        clients[i] = clients[nfds - 1];
                        nfds--;
                    }
                }
            }
        }
    }

    close(fd);
    freeaddrinfo(addr);
    return EXIT_SUCCESS;
}

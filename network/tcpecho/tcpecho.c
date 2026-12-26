#include <arpa/inet.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static volatile sig_atomic_t running = 1;

static void handleStop(int sig) {
    (void)sig;
    running = 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <port>\n", argv[0]);
        return 1;
    }

    signal(SIGINT, handleStop);
    signal(SIGTERM, handleStop);

    int port = atoi(argv[1]);
    int listenFd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenFd < 0) {
        perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(listenFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons((unsigned short)port);

    if (bind(listenFd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return 1;
    }
    if (listen(listenFd, 16) < 0) {
        perror("listen");
        return 1;
    }

    fprintf(stderr, "listening on 127.0.0.1:%d\n", port);

    while (running) {
        struct sockaddr_in client;
        socklen_t clientLen = sizeof(client);
        int connFd = accept(listenFd, (struct sockaddr *)&client, &clientLen);
        if (connFd < 0) {
            if (!running) {
                break;
            }
            continue;
        }

        char buf[4096];
        ssize_t n;
        while ((n = read(connFd, buf, sizeof(buf))) > 0) {
            write(connFd, buf, (size_t)n);
        }
        close(connFd);
    }

    close(listenFd);
    return 0;
}

#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

static void knock(const char *host, int port, int delayMs) {
    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    char portStr[8];
    snprintf(portStr, sizeof(portStr), "%d", port);

    if (getaddrinfo(host, portStr, &hints, &res) != 0) {
        fprintf(stderr, "resolve failed for port %d\n", port);
        return;
    }

    int sock = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sock != -1) {
        struct timeval tv = {0, 200000};
        setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
        connect(sock, res->ai_addr, res->ai_addrlen);
        close(sock);
    }
    freeaddrinfo(res);

    printf("knocked port %d\n", port);

    struct timespec ts;
    ts.tv_sec = delayMs / 1000;
    ts.tv_nsec = (delayMs % 1000) * 1000000L;
    nanosleep(&ts, NULL);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: %s <host> <port1,port2,port3,...> [delay-ms]\n", argv[0]);
        return 1;
    }

    const char *host = argv[1];
    int delay = argc > 3 ? atoi(argv[3]) : 200;

    char *ports = strdup(argv[2]);
    char *token = strtok(ports, ",");
    while (token != NULL) {
        knock(host, atoi(token), delay);
        token = strtok(NULL, ",");
    }
    free(ports);

    return 0;
}

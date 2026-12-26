#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static int connectHost(const char *host, const char *port) {
    struct addrinfo hints, *res, *rp;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    if (getaddrinfo(host, port, &hints, &res) != 0) {
        return -1;
    }

    int sock = -1;
    for (rp = res; rp != NULL; rp = rp->ai_next) {
        sock = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sock == -1) {
            continue;
        }
        if (connect(sock, rp->ai_addr, rp->ai_addrlen) == 0) {
            break;
        }
        close(sock);
        sock = -1;
    }
    freeaddrinfo(res);
    return sock;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <host> [port] [path]\n", argv[0]);
        return 1;
    }

    const char *host = argv[1];
    const char *port = argc > 2 ? argv[2] : "80";
    const char *path = argc > 3 ? argv[3] : "/";

    int sock = connectHost(host, port);
    if (sock < 0) {
        fprintf(stderr, "connection failed\n");
        return 1;
    }

    char request[1024];
    snprintf(request, sizeof(request),
             "GET %s HTTP/1.0\r\nHost: %s\r\nConnection: close\r\n\r\n", path, host);
    if (write(sock, request, strlen(request)) < 0) {
        fprintf(stderr, "write failed\n");
        return 1;
    }

    char buf[8192];
    ssize_t n;
    int found = 0;
    while ((n = read(sock, buf, sizeof(buf) - 1)) > 0) {
        buf[n] = '\0';
        char *line = strtok(buf, "\r\n");
        while (line != NULL) {
            if (strncasecmp(line, "Cache-Control:", 14) == 0 ||
                strncasecmp(line, "ETag:", 5) == 0 ||
                strncasecmp(line, "Expires:", 8) == 0 ||
                strncasecmp(line, "Last-Modified:", 14) == 0 ||
                strncasecmp(line, "Vary:", 5) == 0) {
                printf("%s\n", line);
                found = 1;
            }
            if (line[0] == '\0') {
                break;
            }
            line = strtok(NULL, "\r\n");
        }
    }

    if (!found) {
        printf("no cache-related headers observed\n");
    }

    close(sock);
    return 0;
}

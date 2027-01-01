#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/socket.h>
#include <unistd.h>

static int connectHost(const char *host, const char *port) {
    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    if (getaddrinfo(host, port, &hints, &res) != 0) {
        return -1;
    }

    int sock = -1;
    for (struct addrinfo *rp = res; rp != NULL; rp = rp->ai_next) {
        sock = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sock == -1) continue;
        if (connect(sock, rp->ai_addr, rp->ai_addrlen) == 0) break;
        close(sock);
        sock = -1;
    }
    freeaddrinfo(res);
    return sock;
}

static int headerContains(const char *response, const char *header, const char *needle) {
    const char *pos = response;
    size_t headerLen = strlen(header);
    while ((pos = strstr(pos, header)) != NULL) {
        const char *lineEnd = strstr(pos, "\r\n");
        if (!lineEnd) lineEnd = pos + strlen(pos);
        if (needle == NULL) return 1;

        char line[1024];
        size_t len = (size_t)(lineEnd - pos);
        if (len >= sizeof(line)) len = sizeof(line) - 1;
        memcpy(line, pos, len);
        line[len] = '\0';

        if (strcasestr(line, needle)) {
            return 1;
        }
        pos += headerLen;
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <host> [path] [port]\n", argv[0]);
        return 1;
    }

    const char *host = argv[1];
    const char *path = argc > 2 ? argv[2] : "/";
    const char *port = argc > 3 ? argv[3] : "80";

    int sock = connectHost(host, port);
    if (sock < 0) {
        fprintf(stderr, "connection failed\n");
        return 1;
    }

    char request[512];
    snprintf(request, sizeof(request), "GET %s HTTP/1.0\r\nHost: %s\r\nConnection: close\r\n\r\n", path, host);
    if (write(sock, request, strlen(request)) < 0) {
        close(sock);
        return 1;
    }

    char response[16384];
    size_t total = 0;
    ssize_t n;
    while (total < sizeof(response) - 1 && (n = read(sock, response + total, sizeof(response) - total - 1)) > 0) {
        total += (size_t)n;
    }
    response[total] = '\0';
    close(sock);

    int hasXFO = headerContains(response, "X-Frame-Options:", NULL);
    int hasCSPFrameAncestors = headerContains(response, "Content-Security-Policy:", "frame-ancestors");

    printf("X-Frame-Options present: %s\n", hasXFO ? "yes" : "no");
    printf("CSP frame-ancestors present: %s\n", hasCSPFrameAncestors ? "yes" : "no");

    if (!hasXFO && !hasCSPFrameAncestors) {
        printf("verdict: no clickjacking protection detected -- page can likely be framed by any site\n");
    } else {
        printf("verdict: at least one clickjacking protection mechanism is present\n");
    }

    return 0;
}

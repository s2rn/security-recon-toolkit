#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static long doRequest(const char *ip, int port, const char *hostHeader, char *bodyOut, size_t bodyCap) {
    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    char portStr[8];
    snprintf(portStr, sizeof(portStr), "%d", port);

    if (getaddrinfo(ip, portStr, &hints, &res) != 0) {
        return -1;
    }

    int sock = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sock == -1 || connect(sock, res->ai_addr, res->ai_addrlen) != 0) {
        if (sock != -1) close(sock);
        freeaddrinfo(res);
        return -1;
    }
    freeaddrinfo(res);

    char request[512];
    snprintf(request, sizeof(request),
             "GET / HTTP/1.0\r\nHost: %s\r\nConnection: close\r\n\r\n", hostHeader);
    if (write(sock, request, strlen(request)) < 0) {
        close(sock);
        return -1;
    }

    char buf[8192];
    size_t total = 0;
    ssize_t n;
    while ((n = read(sock, buf + total, sizeof(buf) - total - 1)) > 0) {
        total += (size_t)n;
        if (total >= sizeof(buf) - 1) break;
    }
    buf[total] = '\0';
    close(sock);

    int status = 0;
    sscanf(buf, "HTTP/%*d.%*d %d", &status);

    const char *bodyStart = strstr(buf, "\r\n\r\n");
    if (bodyStart) {
        bodyStart += 4;
        strncpy(bodyOut, bodyStart, bodyCap - 1);
        bodyOut[bodyCap - 1] = '\0';
    } else {
        bodyOut[0] = '\0';
    }

    return status;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: %s <ip> <wordlist-of-vhosts> [domain-suffix] [port]\n", argv[0]);
        return 1;
    }

    const char *ip = argv[1];
    const char *wordlist = argv[2];
    const char *suffix = argc > 3 ? argv[3] : "";
    int port = argc > 4 ? atoi(argv[4]) : 80;

    FILE *f = fopen(wordlist, "r");
    if (!f) {
        fprintf(stderr, "cannot open %s\n", wordlist);
        return 1;
    }

    char baselineBody[4096];
    long baselineStatus = doRequest(ip, port, "baseline-nonexistent-vhost-check.invalid", baselineBody, sizeof(baselineBody));
    long baselineLen = (long)strlen(baselineBody);

    char line[256];
    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) == 0) continue;

        char hostHeader[300];
        snprintf(hostHeader, sizeof(hostHeader), "%s%s", line, suffix);

        char body[4096];
        long status = doRequest(ip, port, hostHeader, body, sizeof(body));
        long len = (long)strlen(body);

        if (status != baselineStatus || len != baselineLen) {
            printf("%s -> status=%ld len=%ld (differs from baseline status=%ld len=%ld)\n",
                   hostHeader, status, len, baselineStatus, baselineLen);
        }
    }

    fclose(f);
    return 0;
}

#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static const char *paramNames[] = {
    "next", "url", "redirect", "return", "returnUrl", "return_url",
    "redirect_uri", "continue", "dest", "destination", "goto", NULL
};

static int connectHost(const char *host, const char *port) {
    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    if (getaddrinfo(host, port, &hints, &res) != 0) return -1;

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

static int testParam(const char *host, const char *port, const char *basePath, const char *param, const char *testDomain, char *locationOut, size_t cap) {
    int sock = connectHost(host, port);
    if (sock < 0) return -1;

    char request[1024];
    snprintf(request, sizeof(request),
             "GET %s?%s=https://%s HTTP/1.0\r\nHost: %s\r\nConnection: close\r\n\r\n",
             basePath, param, testDomain, host);
    if (write(sock, request, strlen(request)) < 0) {
        close(sock);
        return -1;
    }

    char response[8192];
    size_t total = 0;
    ssize_t n;
    while (total < sizeof(response) - 1 && (n = read(sock, response + total, sizeof(response) - total - 1)) > 0) {
        total += (size_t)n;
    }
    response[total] = '\0';
    close(sock);

    int status = 0;
    sscanf(response, "HTTP/%*d.%*d %d", &status);

    locationOut[0] = '\0';
    char *loc = strstr(response, "Location:");
    if (loc) {
        loc += 9;
        while (*loc == ' ') loc++;
        char *end = strstr(loc, "\r\n");
        size_t len = end ? (size_t)(end - loc) : strlen(loc);
        if (len >= cap) len = cap - 1;
        memcpy(locationOut, loc, len);
        locationOut[len] = '\0';
    }

    return status;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: %s <host> <path> [port] [test-domain]\n", argv[0]);
        return 1;
    }

    const char *host = argv[1];
    const char *path = argv[2];
    const char *port = argc > 3 ? argv[3] : "80";
    const char *testDomain = argc > 4 ? argv[4] : "evil-redirect-test.example";

    for (int i = 0; paramNames[i]; i++) {
        char location[512];
        int status = testParam(host, port, path, paramNames[i], testDomain, location, sizeof(location));
        if (status < 0) continue;

        int isRedirectToTest = (strstr(location, testDomain) != NULL);
        if (status >= 300 && status < 400) {
            printf("%-14s -> status=%d Location=%s%s\n", paramNames[i], status, location,
                   isRedirectToTest ? "  <-- OPEN REDIRECT (reflects external domain)" : "");
        }
    }

    return 0;
}

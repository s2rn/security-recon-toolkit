#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

static const char *targets[][2] = {
    {"169.254.169.254", "AWS / Azure / most cloud providers (IMDS)"},
    {"100.100.100.200", "Alibaba Cloud metadata endpoint"},
    {"metadata.google.internal", "Google Cloud metadata hostname"},
};

static int tryConnect(const char *host, int port, int timeoutMs) {
    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    char portStr[8];
    snprintf(portStr, sizeof(portStr), "%d", port);

    if (getaddrinfo(host, portStr, &hints, &res) != 0) {
        return 0;
    }

    int sock = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sock == -1) {
        freeaddrinfo(res);
        return 0;
    }

    struct timeval tv;
    tv.tv_sec = timeoutMs / 1000;
    tv.tv_usec = (timeoutMs % 1000) * 1000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));

    int ok = (connect(sock, res->ai_addr, res->ai_addrlen) == 0);
    close(sock);
    freeaddrinfo(res);
    return ok;
}

int main(void) {
    int anyFound = 0;
    size_t n = sizeof(targets) / sizeof(targets[0]);

    for (size_t i = 0; i < n; i++) {
        int reachable = tryConnect(targets[i][0], 80, 500);
        printf("%-28s %-45s %s\n", targets[i][0], targets[i][1], reachable ? "REACHABLE" : "not reachable");
        if (reachable) {
            anyFound = 1;
        }
    }

    if (anyFound) {
        printf("\nnote: a reachable metadata endpoint can be a serious SSRF/credential-theft risk if an application can be tricked into requesting it\n");
    }

    return 0;
}

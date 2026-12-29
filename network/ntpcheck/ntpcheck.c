#include <arpa/inet.h>
#include <netdb.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#define NTP_PACKET_SIZE 48
#define NTP_UNIX_OFFSET 2208988800UL

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <ntp-server> [port]\n", argv[0]);
        return 1;
    }

    const char *host = argv[1];
    const char *port = argc > 2 ? argv[2] : "123";

    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;

    if (getaddrinfo(host, port, &hints, &res) != 0) {
        fprintf(stderr, "resolve failed\n");
        return 1;
    }

    int sock = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sock < 0) {
        fprintf(stderr, "socket failed\n");
        return 1;
    }

    struct timeval tv = {5, 0};
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    unsigned char packet[NTP_PACKET_SIZE];
    memset(packet, 0, sizeof(packet));
    packet[0] = 0x1B;

    if (sendto(sock, packet, sizeof(packet), 0, res->ai_addr, res->ai_addrlen) < 0) {
        fprintf(stderr, "send failed\n");
        close(sock);
        return 1;
    }

    ssize_t n = recvfrom(sock, packet, sizeof(packet), 0, NULL, NULL);
    close(sock);
    freeaddrinfo(res);

    if (n < NTP_PACKET_SIZE) {
        fprintf(stderr, "no valid NTP response received\n");
        return 1;
    }

    int stratum = packet[1];
    uint32_t secs = ((uint32_t)packet[40] << 24) | ((uint32_t)packet[41] << 16) |
                    ((uint32_t)packet[42] << 8) | (uint32_t)packet[43];
    time_t unixTime = (time_t)(secs - NTP_UNIX_OFFSET);

    printf("server: %s\n", host);
    printf("stratum: %d%s\n", stratum, stratum == 0 ? " (kiss-of-death / invalid)" : stratum == 1 ? " (primary reference)" : "");
    printf("server time: %s", ctime(&unixTime));

    time_t localNow = time(NULL);
    long diff = (long)(localNow - unixTime);
    printf("local time:  %s", ctime(&localNow));
    printf("offset from local clock: %ld second(s)\n", diff);

    return 0;
}

#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    FILE *f = fopen("/proc/net/route", "r");
    if (!f) {
        fprintf(stderr, "cannot open /proc/net/route (Linux-only tool)\n");
        return 1;
    }

    char line[512];
    int lineNo = 0;

    printf("%-10s %-16s %-16s %-16s %s\n", "Iface", "Destination", "Gateway", "Mask", "Flags");

    while (fgets(line, sizeof(line), f)) {
        lineNo++;
        if (lineNo == 1) continue;

        char iface[32];
        unsigned int dest, gw, mask, flags;
        if (sscanf(line, "%31s %x %x %x %*d %*d %*d %x",
                   iface, &dest, &gw, &flags, &mask) < 5) {
            continue;
        }

        struct in_addr destAddr, gwAddr, maskAddr;
        destAddr.s_addr = dest;
        gwAddr.s_addr = gw;
        maskAddr.s_addr = mask;

        char destStr[INET_ADDRSTRLEN], gwStr[INET_ADDRSTRLEN], maskStr[INET_ADDRSTRLEN];
        strcpy(destStr, dest == 0 ? "default" : inet_ntoa(destAddr));
        strcpy(gwStr, inet_ntoa(gwAddr));
        strcpy(maskStr, inet_ntoa(maskAddr));

        printf("%-10s %-16s %-16s %-16s 0x%x\n", iface, destStr, gwStr, maskStr, flags);
    }

    fclose(f);
    return 0;
}

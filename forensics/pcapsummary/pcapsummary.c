#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma pack(push, 1)
typedef struct {
    uint32_t magic;
    uint16_t versionMajor;
    uint16_t versionMinor;
    int32_t  thiszone;
    uint32_t sigfigs;
    uint32_t snaplen;
    uint32_t network;
} PcapGlobalHeader;

typedef struct {
    uint32_t tsSec;
    uint32_t tsUsec;
    uint32_t capturedLen;
    uint32_t originalLen;
} PcapRecordHeader;
#pragma pack(pop)

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <file.pcap>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "rb");
    if (!f) {
        fprintf(stderr, "cannot open %s\n", argv[1]);
        return 1;
    }

    PcapGlobalHeader gh;
    if (fread(&gh, sizeof(gh), 1, f) != 1) {
        fprintf(stderr, "file too short for pcap global header\n");
        return 1;
    }

    int swapped = 0;
    if (gh.magic == 0xa1b2c3d4) {
        swapped = 0;
    } else if (gh.magic == 0xd4c3b2a1) {
        swapped = 1;
    } else {
        fprintf(stderr, "not a classic pcap file (magic=0x%08x); pcapng is not supported\n", gh.magic);
        return 1;
    }

    printf("pcap version: %u.%u\n", swapped ? __builtin_bswap16(gh.versionMajor) : gh.versionMajor,
           swapped ? __builtin_bswap16(gh.versionMinor) : gh.versionMinor);
    printf("snaplen: %u\n", swapped ? __builtin_bswap32(gh.snaplen) : gh.snaplen);
    printf("link-layer type: %u\n", swapped ? __builtin_bswap32(gh.network) : gh.network);

    long totalPackets = 0;
    long totalBytes = 0;
    long tcpCount = 0, udpCount = 0, icmpCount = 0, otherCount = 0;
    uint32_t firstTs = 0, lastTs = 0;

    PcapRecordHeader rh;
    while (fread(&rh, sizeof(rh), 1, f) == 1) {
        uint32_t capLen = swapped ? __builtin_bswap32(rh.capturedLen) : rh.capturedLen;
        uint32_t tsSec = swapped ? __builtin_bswap32(rh.tsSec) : rh.tsSec;

        if (totalPackets == 0) firstTs = tsSec;
        lastTs = tsSec;

        unsigned char *packet = malloc(capLen);
        if (fread(packet, 1, capLen, f) != capLen) {
            free(packet);
            break;
        }

        totalPackets++;
        totalBytes += capLen;

        if (capLen >= 34 && packet[12] == 0x08 && packet[13] == 0x00) {
            unsigned char proto = packet[23];
            if (proto == 6) tcpCount++;
            else if (proto == 17) udpCount++;
            else if (proto == 1) icmpCount++;
            else otherCount++;
        } else {
            otherCount++;
        }

        free(packet);
    }

    fclose(f);

    printf("total packets: %ld\n", totalPackets);
    printf("total bytes: %ld\n", totalBytes);
    printf("protocol breakdown: TCP=%ld UDP=%ld ICMP=%ld other=%ld\n", tcpCount, udpCount, icmpCount, otherCount);
    if (totalPackets > 0) {
        printf("capture duration: %u second(s)\n", lastTs - firstTs);
    }

    return 0;
}

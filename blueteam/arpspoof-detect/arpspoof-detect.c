#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 4096
#define MAX_LEN 64

typedef struct {
    char ip[MAX_LEN];
    char mac[MAX_LEN];
} ArpEntry;

static int loadArp(const char *path, ArpEntry *entries, int maxEntries) {
    FILE *f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "cannot open %s\n", path);
        exit(1);
    }

    char line[256];
    int count = 0;
    int lineNo = 0;
    while (fgets(line, sizeof(line), f) && count < maxEntries) {
        lineNo++;
        if (lineNo == 1) continue;

        char ip[MAX_LEN], mac[MAX_LEN];
        if (sscanf(line, "%63s %*s %*s %63s", ip, mac) == 2) {
            snprintf(entries[count].ip, MAX_LEN, "%s", ip);
            snprintf(entries[count].mac, MAX_LEN, "%s", mac);
            count++;
        }
    }
    fclose(f);
    return count;
}

int main(int argc, char **argv) {
    const char *snapshotA = argc > 1 ? argv[1] : "/proc/net/arp";
    const char *snapshotB = argc > 2 ? argv[2] : NULL;

    ArpEntry entriesA[MAX_ENTRIES];
    int countA = loadArp(snapshotA, entriesA, MAX_ENTRIES);

    for (int i = 0; i < countA; i++) {
        for (int j = i + 1; j < countA; j++) {
            if (strcmp(entriesA[i].ip, entriesA[j].ip) == 0 &&
                strcmp(entriesA[i].mac, entriesA[j].mac) != 0) {
                printf("CONFLICT within snapshot: %s seen with both %s and %s\n",
                       entriesA[i].ip, entriesA[i].mac, entriesA[j].mac);
            }
        }
    }

    if (snapshotB) {
        ArpEntry entriesB[MAX_ENTRIES];
        int countB = loadArp(snapshotB, entriesB, MAX_ENTRIES);

        for (int i = 0; i < countA; i++) {
            for (int j = 0; j < countB; j++) {
                if (strcmp(entriesA[i].ip, entriesB[j].ip) == 0 &&
                    strcmp(entriesA[i].mac, entriesB[j].mac) != 0) {
                    printf("CHANGED between snapshots: %s was %s, now %s (possible ARP spoofing)\n",
                           entriesA[i].ip, entriesA[i].mac, entriesB[j].mac);
                }
            }
        }
        printf("compared %d entries (snapshot A) against %d entries (snapshot B)\n", countA, countB);
    } else {
        printf("checked %d entries for same-IP/different-MAC conflicts (single snapshot)\n", countA);
    }

    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const int smallPrimes[] = {
    3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,
    101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,179,181,191,193,197,199
};

static int hexVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static long modSmall(const char *hex, int len, int modBy) {
    long acc = 0;
    for (int i = 0; i < len; i++) {
        int v = hexVal(hex[i]);
        if (v < 0) continue;
        acc = (acc * 16 + v) % modBy;
    }
    return acc;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <modulus-hex> [public-exponent-hex]\n", argv[0]);
        return 1;
    }

    const char *hex = argv[1];
    int len = (int)strlen(hex);
    int bits = len * 4;

    printf("modulus length: %d hex chars (~%d bits)\n", len, bits);
    if (bits < 2048) {
        printf("warning: modulus is shorter than 2048 bits, considered weak by modern standards\n");
    }

    int lastDigit = hexVal(hex[len - 1]);
    if (lastDigit >= 0 && (lastDigit % 2 == 0)) {
        printf("warning: modulus is even -- not a valid RSA modulus (should be product of two odd primes)\n");
    }

    int weakFactor = 0;
    size_t count = sizeof(smallPrimes) / sizeof(smallPrimes[0]);
    for (size_t i = 0; i < count; i++) {
        if (modSmall(hex, len, smallPrimes[i]) == 0) {
            printf("CRITICAL: modulus is divisible by small prime %d -- key is trivially factorable\n", smallPrimes[i]);
            weakFactor = 1;
        }
    }

    if (argc > 2) {
        const char *e = argv[2];
        if (strcmp(e, "1") == 0 || strcmp(e, "01") == 0) {
            printf("CRITICAL: public exponent is 1 -- ciphertext equals plaintext\n");
        } else if (strcmp(e, "3") == 0 || strcmp(e, "03") == 0) {
            printf("note: public exponent is 3 -- check for related low-exponent attacks if no padding is used\n");
        }
    }

    if (!weakFactor) {
        printf("no small-prime factors found among the first %zu primes checked\n", count);
    }

    return 0;
}

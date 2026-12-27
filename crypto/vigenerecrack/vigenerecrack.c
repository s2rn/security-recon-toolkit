#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static double freqEnglish[26] = {
    8.2,1.5,2.8,4.3,12.7,2.2,2.0,6.1,7.0,0.15,0.77,4.0,2.4,
    6.7,7.5,1.9,0.095,6.0,6.3,9.1,2.8,0.98,2.4,0.15,2.0,0.074
};

static int isAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

static int toIndex(char c) {
    return tolower((unsigned char)c) - 'a';
}

static char bestShift(const char *text, int len, int keyLen, int offset) {
    double best = 1e18;
    char bestChar = 'a';
    for (int shift = 0; shift < 26; shift++) {
        int counts[26] = {0};
        int total = 0;
        for (int i = offset; i < len; i += keyLen) {
            if (isAlpha(text[i])) {
                int c = (toIndex(text[i]) - shift + 26) % 26;
                counts[c]++;
                total++;
            }
        }
        if (total == 0) continue;
        double chi = 0;
        for (int i = 0; i < 26; i++) {
            double expected = freqEnglish[i] / 100.0 * total;
            double diff = counts[i] - expected;
            chi += (diff * diff) / (expected > 0 ? expected : 0.01);
        }
        if (chi < best) {
            best = chi;
            bestChar = 'a' + shift;
        }
    }
    return bestChar;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <ciphertext> [max-key-length]\n", argv[0]);
        return 1;
    }

    const char *text = argv[1];
    int len = (int)strlen(text);
    int maxKeyLen = argc > 2 ? atoi(argv[2]) : 12;

    char bestKey[64];
    for (int keyLen = 1; keyLen <= maxKeyLen && keyLen < 64; keyLen++) {
        for (int offset = 0; offset < keyLen; offset++) {
            bestKey[offset] = bestShift(text, len, keyLen, offset);
        }
        bestKey[keyLen] = '\0';
        printf("keylen=%d key=%s\n", keyLen, bestKey);
    }

    return 0;
}

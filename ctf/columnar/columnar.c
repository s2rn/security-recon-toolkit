#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void keyOrder(const char *key, int *order, int keyLen) {
    char sortedKey[256];
    strncpy(sortedKey, key, 255);
    sortedKey[255] = '\0';

    int used[256] = {0};
    for (int rank = 0; rank < keyLen; rank++) {
        int bestIdx = -1;
        char bestChar = 127;
        for (int i = 0; i < keyLen; i++) {
            if (!used[i] && key[i] < bestChar) {
                bestChar = key[i];
                bestIdx = i;
            } else if (!used[i] && key[i] == bestChar && (bestIdx == -1 || i < bestIdx)) {
                bestIdx = i;
            }
        }
        used[bestIdx] = 1;
        order[bestIdx] = rank;
    }
}

static void encode(const char *text, const char *key) {
    int keyLen = (int)strlen(key);
    int textLen = (int)strlen(text);
    int rows = (textLen + keyLen - 1) / keyLen;

    int order[256];
    keyOrder(key, order, keyLen);

    for (int rank = 0; rank < keyLen; rank++) {
        int col = -1;
        for (int i = 0; i < keyLen; i++) {
            if (order[i] == rank) { col = i; break; }
        }
        for (int r = 0; r < rows; r++) {
            int idx = r * keyLen + col;
            if (idx < textLen) {
                putchar(text[idx]);
            } else {
                putchar('x');
            }
        }
    }
    putchar('\n');
}

static void decode(const char *text, const char *key) {
    int keyLen = (int)strlen(key);
    int textLen = (int)strlen(text);
    int rows = (textLen + keyLen - 1) / keyLen;

    int order[256];
    keyOrder(key, order, keyLen);

    char *grid = malloc((size_t)(rows * keyLen));
    int pos = 0;

    for (int rank = 0; rank < keyLen; rank++) {
        int col = -1;
        for (int i = 0; i < keyLen; i++) {
            if (order[i] == rank) { col = i; break; }
        }
        for (int r = 0; r < rows; r++) {
            grid[r * keyLen + col] = text[pos++];
        }
    }

    for (int i = 0; i < textLen; i++) {
        putchar(grid[i]);
    }
    putchar('\n');
    free(grid);
}

int main(int argc, char **argv) {
    if (argc < 4) {
        fprintf(stderr, "usage: %s <encode|decode> <key> <text (no spaces)>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "encode") == 0) {
        encode(argv[3], argv[2]);
    } else if (strcmp(argv[1], "decode") == 0) {
        decode(argv[3], argv[2]);
    } else {
        fprintf(stderr, "mode must be encode or decode\n");
        return 1;
    }

    return 0;
}

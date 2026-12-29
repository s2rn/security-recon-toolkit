#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char grid[5][5];

static void buildGrid(const char *key) {
    int used[26] = {0};
    used['j' - 'a'] = 1;
    int pos = 0;

    for (int i = 0; key[i]; i++) {
        char c = tolower((unsigned char)key[i]);
        if (c < 'a' || c > 'z') continue;
        if (c == 'j') c = 'i';
        int idx = c - 'a';
        if (!used[idx]) {
            used[idx] = 1;
            grid[pos / 5][pos % 5] = c;
            pos++;
        }
    }

    for (int c = 0; c < 26; c++) {
        if (!used[c] && pos < 25) {
            used[c] = 1;
            grid[pos / 5][pos % 5] = 'a' + c;
            pos++;
        }
    }
}

static void findPos(char c, int *row, int *col) {
    if (c == 'j') c = 'i';
    for (int r = 0; r < 5; r++) {
        for (int cc = 0; cc < 5; cc++) {
            if (grid[r][cc] == c) {
                *row = r;
                *col = cc;
                return;
            }
        }
    }
}

static char *prepareDigraphs(const char *text, int *outLen) {
    char clean[1024];
    int n = 0;
    for (int i = 0; text[i] && n < 1000; i++) {
        char c = tolower((unsigned char)text[i]);
        if (c >= 'a' && c <= 'z') {
            clean[n++] = (c == 'j') ? 'i' : c;
        }
    }

    char *out = malloc(2048);
    int outN = 0;
    int i = 0;
    while (i < n) {
        char a = clean[i];
        char b = (i + 1 < n) ? clean[i + 1] : 'x';
        if (a == b) {
            out[outN++] = a;
            out[outN++] = 'x';
            i++;
        } else {
            out[outN++] = a;
            out[outN++] = b;
            i += 2;
        }
    }
    if (outN % 2 != 0) {
        out[outN++] = 'x';
    }
    *outLen = outN;
    return out;
}

static void process(const char *text, int decrypt) {
    int len;
    char *digraphs = prepareDigraphs(text, &len);

    for (int i = 0; i < len; i += 2) {
        int r1 = 0, c1 = 0, r2 = 0, c2 = 0;
        findPos(digraphs[i], &r1, &c1);
        findPos(digraphs[i + 1], &r2, &c2);

        char outA, outB;
        int shift = decrypt ? -1 : 1;

        if (r1 == r2) {
            outA = grid[r1][(c1 + shift + 5) % 5];
            outB = grid[r2][(c2 + shift + 5) % 5];
        } else if (c1 == c2) {
            outA = grid[(r1 + shift + 5) % 5][c1];
            outB = grid[(r2 + shift + 5) % 5][c2];
        } else {
            outA = grid[r1][c2];
            outB = grid[r2][c1];
        }
        putchar(outA);
        putchar(outB);
    }
    putchar('\n');
    free(digraphs);
}

int main(int argc, char **argv) {
    if (argc < 4) {
        fprintf(stderr, "usage: %s <encrypt|decrypt> <key> <text>\n", argv[0]);
        return 1;
    }

    buildGrid(argv[2]);

    if (strcmp(argv[1], "encrypt") == 0) {
        process(argv[3], 0);
    } else if (strcmp(argv[1], "decrypt") == 0) {
        process(argv[3], 1);
    } else {
        fprintf(stderr, "mode must be encrypt or decrypt\n");
        return 1;
    }

    return 0;
}

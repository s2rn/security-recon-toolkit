#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 64

static char dict[MAX_WORDS][MAX_WORD_LEN];
static char dictSig[MAX_WORDS][MAX_WORD_LEN];
static int dictCount = 0;

static void signature(const char *word, char *out) {
    char buf[MAX_WORD_LEN];
    int n = 0;
    for (int i = 0; word[i] && n < MAX_WORD_LEN - 1; i++) {
        if (isalpha((unsigned char)word[i])) {
            buf[n++] = (char)tolower((unsigned char)word[i]);
        }
    }
    buf[n] = '\0';

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (buf[j] > buf[j + 1]) {
                char tmp = buf[j];
                buf[j] = buf[j + 1];
                buf[j + 1] = tmp;
            }
        }
    }
    strcpy(out, buf);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: %s <wordlist-file> <letters-to-anagram>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (!f) {
        fprintf(stderr, "cannot open %s\n", argv[1]);
        return 1;
    }

    char line[MAX_WORD_LEN];
    while (dictCount < MAX_WORDS && fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) == 0) continue;
        snprintf(dict[dictCount], MAX_WORD_LEN, "%s", line);
        signature(line, dictSig[dictCount]);
        dictCount++;
    }
    fclose(f);

    char targetSig[MAX_WORD_LEN];
    signature(argv[2], targetSig);

    int found = 0;
    for (int i = 0; i < dictCount; i++) {
        if (strcmp(dictSig[i], targetSig) == 0) {
            printf("%s\n", dict[i]);
            found++;
        }
    }

    if (!found) {
        printf("no anagrams found in dictionary of %d words\n", dictCount);
    }

    return 0;
}

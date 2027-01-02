#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char s[256];
    int i, j;
} RC4State;

static void rc4Init(RC4State *st, const unsigned char *key, int keyLen) {
    for (int i = 0; i < 256; i++) {
        st->s[i] = (unsigned char)i;
    }

    int j = 0;
    for (int i = 0; i < 256; i++) {
        j = (j + st->s[i] + key[i % keyLen]) & 0xFF;
        unsigned char tmp = st->s[i];
        st->s[i] = st->s[j];
        st->s[j] = tmp;
    }

    st->i = 0;
    st->j = 0;
}

static unsigned char rc4Byte(RC4State *st) {
    st->i = (st->i + 1) & 0xFF;
    st->j = (st->j + st->s[st->i]) & 0xFF;

    unsigned char tmp = st->s[st->i];
    st->s[st->i] = st->s[st->j];
    st->s[st->j] = tmp;

    return st->s[(st->s[st->i] + st->s[st->j]) & 0xFF];
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <key> [--hex]\n", argv[0]);
        fprintf(stderr, "reads data from stdin, XOR-streams it with RC4 keystream, writes to stdout\n");
        fprintf(stderr, "with --hex, prints hex-encoded output instead of raw bytes\n");
        return 1;
    }

    const char *key = argv[1];
    int hexOut = (argc > 2 && strcmp(argv[2], "--hex") == 0);

    RC4State st;
    rc4Init(&st, (const unsigned char *)key, (int)strlen(key));

    int c;
    while ((c = getchar()) != EOF) {
        unsigned char out = (unsigned char)c ^ rc4Byte(&st);
        if (hexOut) {
            printf("%02x", out);
        } else {
            putchar(out);
        }
    }
    if (hexOut) putchar('\n');

    return 0;
}

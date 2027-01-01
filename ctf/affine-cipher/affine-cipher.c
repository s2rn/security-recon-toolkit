#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int gcd(int a, int b) {
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

static int modInverse(int a, int m) {
    a = ((a % m) + m) % m;
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1;
}

static void encrypt(const char *text, int a, int b) {
    if (gcd(a, 26) != 1) {
        fprintf(stderr, "error: 'a' (%d) must be coprime with 26\n", a);
        exit(1);
    }
    for (int i = 0; text[i]; i++) {
        char c = text[i];
        if (isupper((unsigned char)c)) {
            putchar('A' + (a * (c - 'A') + b) % 26);
        } else if (islower((unsigned char)c)) {
            putchar('a' + (a * (c - 'a') + b) % 26);
        } else {
            putchar(c);
        }
    }
    putchar('\n');
}

static void decrypt(const char *text, int a, int b) {
    if (gcd(a, 26) != 1) {
        fprintf(stderr, "error: 'a' (%d) must be coprime with 26\n", a);
        exit(1);
    }
    int aInv = modInverse(a, 26);
    for (int i = 0; text[i]; i++) {
        char c = text[i];
        if (isupper((unsigned char)c)) {
            putchar('A' + ((aInv * ((c - 'A') - b + 26 * b)) % 26 + 26) % 26);
        } else if (islower((unsigned char)c)) {
            putchar('a' + ((aInv * ((c - 'a') - b + 26 * b)) % 26 + 26) % 26);
        } else {
            putchar(c);
        }
    }
    putchar('\n');
}

static void bruteforce(const char *text) {
    for (int a = 1; a < 26; a++) {
        if (gcd(a, 26) != 1) continue;
        int aInv = modInverse(a, 26);
        for (int b = 0; b < 26; b++) {
            printf("a=%2d b=%2d: ", a, b);
            for (int i = 0; text[i]; i++) {
                char c = text[i];
                if (isupper((unsigned char)c)) {
                    putchar('A' + ((aInv * ((c - 'A' - b + 26) % 26)) % 26 + 26) % 26);
                } else if (islower((unsigned char)c)) {
                    putchar('a' + ((aInv * ((c - 'a' - b + 26) % 26)) % 26 + 26) % 26);
                } else {
                    putchar(c);
                }
            }
            putchar('\n');
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage:\n  %s encrypt <a> <b> <text>\n  %s decrypt <a> <b> <text>\n  %s brute <text>\n", argv[0], argv[0], argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "brute") == 0) {
        bruteforce(argv[2]);
        return 0;
    }

    if (argc < 5) {
        fprintf(stderr, "encrypt/decrypt need: <a> <b> <text>\n");
        return 1;
    }

    int a = atoi(argv[2]);
    int b = atoi(argv[3]);

    if (strcmp(argv[1], "encrypt") == 0) {
        encrypt(argv[4], a, b);
    } else if (strcmp(argv[1], "decrypt") == 0) {
        decrypt(argv[4], a, b);
    } else {
        fprintf(stderr, "mode must be encrypt, decrypt, or brute\n");
        return 1;
    }

    return 0;
}

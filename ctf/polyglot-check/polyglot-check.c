#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *name;
    const unsigned char *magic;
    int len;
} Signature;

static const unsigned char sigPNG[] = {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A};
static const unsigned char sigJPEG[] = {0xFF, 0xD8, 0xFF};
static const unsigned char sigGIF[] = {0x47, 0x49, 0x46, 0x38};
static const unsigned char sigPDF[] = {0x25, 0x50, 0x44, 0x46};
static const unsigned char sigZIP[] = {0x50, 0x4B, 0x03, 0x04};
static const unsigned char sigZIPEND[] = {0x50, 0x4B, 0x05, 0x06};
static const unsigned char sigGZIP[] = {0x1F, 0x8B};
static const unsigned char sigELF[] = {0x7F, 0x45, 0x4C, 0x46};
static const unsigned char sigMZ[] = {0x4D, 0x5A};

static Signature signatures[] = {
    {"PNG", sigPNG, 8},
    {"JPEG", sigJPEG, 3},
    {"GIF", sigGIF, 4},
    {"PDF", sigPDF, 4},
    {"ZIP (local file header)", sigZIP, 4},
    {"ZIP (end of central directory)", sigZIPEND, 4},
    {"GZIP", sigGZIP, 2},
    {"ELF executable", sigELF, 4},
    {"MZ/PE executable", sigMZ, 2},
};

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "rb");
    if (!f) {
        fprintf(stderr, "cannot open %s\n", argv[1]);
        return 1;
    }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    unsigned char *data = malloc((size_t)size);
    if (fread(data, 1, (size_t)size, f) != (size_t)size) {
        fprintf(stderr, "short read\n");
        return 1;
    }
    fclose(f);

    int found = 0;
    size_t sigCount = sizeof(signatures) / sizeof(signatures[0]);

    for (long offset = 0; offset < size; offset++) {
        for (size_t s = 0; s < sigCount; s++) {
            Signature *sig = &signatures[s];
            if (offset + sig->len > size) {
                continue;
            }
            if (memcmp(data + offset, sig->magic, (size_t)sig->len) == 0) {
                printf("offset %ld: %s signature\n", offset, sig->name);
                found++;
            }
        }
    }

    if (found == 0) {
        printf("no known file signatures found\n");
    } else if (found > 1) {
        printf("multiple signatures found: possible polyglot file\n");
    }

    free(data);
    return 0;
}

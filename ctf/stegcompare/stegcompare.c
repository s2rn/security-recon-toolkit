#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *readFile(const char *path, long *size) {
    FILE *f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "cannot open %s\n", path);
        exit(1);
    }
    fseek(f, 0, SEEK_END);
    *size = ftell(f);
    fseek(f, 0, SEEK_SET);
    unsigned char *buf = malloc((size_t)*size);
    if (fread(buf, 1, (size_t)*size, f) != (size_t)*size) {
        fprintf(stderr, "short read on %s\n", path);
        exit(1);
    }
    fclose(f);
    return buf;
}

static uint32_t readLE32(const unsigned char *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: %s <a.bmp> <b.bmp>\n", argv[0]);
        return 1;
    }

    long sizeA, sizeB;
    unsigned char *a = readFile(argv[1], &sizeA);
    unsigned char *b = readFile(argv[2], &sizeB);

    if (sizeA < 54 || sizeB < 54 || a[0] != 'B' || a[1] != 'M' || b[0] != 'B' || b[1] != 'M') {
        fprintf(stderr, "both files must be BMP\n");
        return 1;
    }

    uint32_t offsetA = readLE32(a + 10);
    uint32_t offsetB = readLE32(b + 10);

    long pixelsA = sizeA - offsetA;
    long pixelsB = sizeB - offsetB;
    long n = pixelsA < pixelsB ? pixelsA : pixelsB;

    long diffCount = 0;
    long firstDiff = -1;

    for (long i = 0; i < n; i++) {
        if (a[offsetA + i] != b[offsetB + i]) {
            if (firstDiff < 0) {
                firstDiff = i;
            }
            diffCount++;
        }
    }

    printf("compared %ld bytes of pixel data\n", n);
    printf("differing bytes: %ld\n", diffCount);
    if (firstDiff >= 0) {
        printf("first difference at byte offset %ld\n", firstDiff);
    }

    free(a);
    free(b);
    return 0;
}

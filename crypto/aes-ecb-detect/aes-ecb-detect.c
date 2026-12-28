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
        fprintf(stderr, "short read\n");
        exit(1);
    }
    fclose(f);
    return buf;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <ciphertext-file> [block-size, default 16]\n", argv[0]);
        return 1;
    }

    int blockSize = argc > 2 ? atoi(argv[2]) : 16;

    long size;
    unsigned char *data = readFile(argv[1], &size);

    long numBlocks = size / blockSize;
    if (numBlocks < 2) {
        printf("file too short for meaningful block analysis (%ld blocks of %d bytes)\n", numBlocks, blockSize);
        free(data);
        return 0;
    }

    long duplicates = 0;
    for (long i = 0; i < numBlocks; i++) {
        for (long j = i + 1; j < numBlocks; j++) {
            if (memcmp(data + i * blockSize, data + j * blockSize, (size_t)blockSize) == 0) {
                duplicates++;
                printf("duplicate block: block %ld == block %ld\n", i, j);
            }
        }
    }

    printf("total blocks: %ld, duplicate pairs: %ld\n", numBlocks, duplicates);
    if (duplicates > 0) {
        printf("verdict: repeated ciphertext blocks detected -- consistent with ECB mode (same plaintext block -> same ciphertext block)\n");
    } else {
        printf("verdict: no repeated blocks found -- inconclusive, but not showing the classic ECB pattern\n");
    }

    free(data);
    return 0;
}

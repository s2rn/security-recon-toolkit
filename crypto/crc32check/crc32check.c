#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static uint32_t table[256];

static void buildTable(void) {
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t c = i;
        for (int j = 0; j < 8; j++) {
            c = (c & 1) ? (0xEDB88320 ^ (c >> 1)) : (c >> 1);
        }
        table[i] = c;
    }
}

static uint32_t crc32(const unsigned char *data, size_t len) {
    uint32_t crc = 0xFFFFFFFF;
    for (size_t i = 0; i < len; i++) {
        crc = table[(crc ^ data[i]) & 0xFF] ^ (crc >> 8);
    }
    return crc ^ 0xFFFFFFFF;
}

int main(int argc, char **argv) {
    buildTable();

    unsigned char buf[65536];
    size_t total = 0;
    FILE *in = stdin;

    if (argc > 1) {
        in = fopen(argv[1], "rb");
        if (!in) {
            fprintf(stderr, "cannot open %s\n", argv[1]);
            return 1;
        }
    }

    unsigned char *data = malloc(1);
    size_t cap = 1;
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), in)) > 0) {
        unsigned char *grown = realloc(data, cap + n);
        if (!grown) {
            fprintf(stderr, "out of memory\n");
            return 1;
        }
        data = grown;
        for (size_t i = 0; i < n; i++) {
            data[total + i] = buf[i];
        }
        total += n;
        cap += n;
    }

    printf("%08x\n", crc32(data, total));
    free(data);
    if (in != stdin) {
        fclose(in);
    }
    return 0;
}

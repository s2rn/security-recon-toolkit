#include <stdio.h>
#include <stdlib.h>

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
        fprintf(stderr, "usage: %s <blob-file> [output-prefix]\n", argv[0]);
        return 1;
    }

    const char *prefix = argc > 2 ? argv[2] : "carved";

    long size;
    unsigned char *data = readFile(argv[1], &size);

    int found = 0;
    long i = 0;
    while (i + 1 < size) {
        if (data[i] == 0xFF && data[i + 1] == 0xD8 && (i + 2 >= size || data[i + 2] == 0xFF)) {
            long start = i;
            long j = i + 2;
            long end = -1;
            while (j + 1 < size) {
                if (data[j] == 0xFF && data[j + 1] == 0xD9) {
                    end = j + 2;
                    break;
                }
                j++;
            }
            if (end > 0) {
                char outPath[256];
                snprintf(outPath, sizeof(outPath), "%s_%d.jpg", prefix, found);
                FILE *out = fopen(outPath, "wb");
                if (out) {
                    fwrite(data + start, 1, (size_t)(end - start), out);
                    fclose(out);
                    printf("carved %s: offset %ld, size %ld bytes\n", outPath, start, end - start);
                    found++;
                }
                i = end;
                continue;
            }
        }
        i++;
    }

    if (found == 0) {
        printf("no embedded JPEG found\n");
    }

    free(data);
    return 0;
}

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
        fprintf(stderr, "usage: %s <image.jpg>\n", argv[0]);
        return 1;
    }

    long size;
    unsigned char *data = readFile(argv[1], &size);

    if (size < 4 || data[0] != 0xFF || data[1] != 0xD8) {
        fprintf(stderr, "not a JPEG file\n");
        return 1;
    }

    int hasExif = 0;
    int hasGPS = 0;

    for (long i = 2; i + 4 < size; i++) {
        if (data[i] == 0xFF && data[i + 1] == 0xE1) {
            if (i + 10 < size && memcmp(data + i + 4, "Exif", 4) == 0) {
                hasExif = 1;
            }
        }
        if (i + 3 < size && data[i] == 'G' && data[i + 1] == 'P' && data[i + 2] == 'S') {
            hasGPS = 1;
        }
    }

    printf("file: %s\n", argv[1]);
    printf("EXIF segment present: %s\n", hasExif ? "yes" : "no");
    printf("GPS-related tag bytes found: %s\n", hasGPS ? "yes (review manually before sharing)" : "no");

    free(data);
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 20000
#define MAX_LEN 1024

static char oldLines[MAX_LINES][MAX_LEN];
static char newLines[MAX_LINES][MAX_LEN];

static int loadFile(const char *path, char lines[][MAX_LEN]) {
    FILE *f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "cannot open %s\n", path);
        exit(1);
    }
    int count = 0;
    while (count < MAX_LINES && fgets(lines[count], MAX_LEN, f)) {
        size_t len = strlen(lines[count]);
        while (len > 0 && (lines[count][len - 1] == '\n' || lines[count][len - 1] == '\r')) {
            lines[count][--len] = '\0';
        }
        if (len > 0) {
            count++;
        }
    }
    fclose(f);
    return count;
}

static int contains(char lines[][MAX_LEN], int count, const char *target) {
    for (int i = 0; i < count; i++) {
        if (strcmp(lines[i], target) == 0) {
            return 1;
        }
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: %s <old-findings> <new-findings>\n", argv[0]);
        return 1;
    }

    int oldCount = loadFile(argv[1], oldLines);
    int newCount = loadFile(argv[2], newLines);

    printf("fixed:\n");
    for (int i = 0; i < oldCount; i++) {
        if (!contains(newLines, newCount, oldLines[i])) {
            printf("  %s\n", oldLines[i]);
        }
    }

    printf("new:\n");
    for (int i = 0; i < newCount; i++) {
        if (!contains(oldLines, oldCount, newLines[i])) {
            printf("  %s\n", newLines[i]);
        }
    }

    printf("still open:\n");
    for (int i = 0; i < oldCount; i++) {
        if (contains(newLines, newCount, oldLines[i])) {
            printf("  %s\n", oldLines[i]);
        }
    }

    return 0;
}

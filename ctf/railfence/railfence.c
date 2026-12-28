#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void encode(const char *text, int rails) {
    int len = (int)strlen(text);
    char *fence = calloc((size_t)rails * len, 1);
    memset(fence, ' ', (size_t)rails * len);

    int row = 0;
    int dir = 1;
    for (int i = 0; i < len; i++) {
        fence[row * len + i] = text[i];
        if (row == 0) dir = 1;
        else if (row == rails - 1) dir = -1;
        row += dir;
    }

    for (int r = 0; r < rails; r++) {
        for (int i = 0; i < len; i++) {
            if (fence[r * len + i] != ' ') {
                putchar(fence[r * len + i]);
            }
        }
    }
    putchar('\n');
    free(fence);
}

static void decode(const char *text, int rails) {
    int len = (int)strlen(text);
    char *markers = malloc((size_t)len);
    char *result = malloc((size_t)len + 1);

    int row = 0, dir = 1;
    for (int i = 0; i < len; i++) {
        markers[i] = (char)row;
        if (row == 0) dir = 1;
        else if (row == rails - 1) dir = -1;
        row += dir;
    }

    int pos = 0;
    for (int r = 0; r < rails; r++) {
        for (int i = 0; i < len; i++) {
            if (markers[i] == r) {
                result[i] = text[pos++];
            }
        }
    }
    result[len] = '\0';
    printf("%s\n", result);

    free(markers);
    free(result);
}

int main(int argc, char **argv) {
    if (argc < 4) {
        fprintf(stderr, "usage: %s <encode|decode> <text> <rails>\n", argv[0]);
        return 1;
    }

    int rails = atoi(argv[3]);
    if (rails < 2) {
        fprintf(stderr, "rails must be >= 2\n");
        return 1;
    }

    if (strcmp(argv[1], "encode") == 0) {
        encode(argv[2], rails);
    } else if (strcmp(argv[1], "decode") == 0) {
        decode(argv[2], rails);
    } else {
        fprintf(stderr, "mode must be encode or decode\n");
        return 1;
    }

    return 0;
}

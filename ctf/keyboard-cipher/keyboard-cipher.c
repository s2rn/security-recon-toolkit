#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *rows[] = {
    "qwertyuiop",
    "asdfghjkl",
    "zxcvbnm"
};

static int findPos(char c, int *row, int *col) {
    for (int r = 0; r < 3; r++) {
        const char *p = strchr(rows[r], c);
        if (p) {
            *row = r;
            *col = (int)(p - rows[r]);
            return 1;
        }
    }
    return 0;
}

static char shift(char c, int direction) {
    int isUpper = isupper((unsigned char)c);
    char lower = (char)tolower((unsigned char)c);

    int row, col;
    if (!findPos(lower, &row, &col)) {
        return c;
    }

    int newCol = col + direction;
    int len = (int)strlen(rows[row]);
    if (newCol < 0) newCol = len - 1;
    if (newCol >= len) newCol = 0;

    char result = rows[row][newCol];
    return isUpper ? (char)toupper((unsigned char)result) : result;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: %s <encode|decode> <text>\n", argv[0]);
        fprintf(stderr, "shifts each letter one position right (encode) or left (decode) on its QWERTY row\n");
        return 1;
    }

    int direction;
    if (strcmp(argv[1], "encode") == 0) {
        direction = 1;
    } else if (strcmp(argv[1], "decode") == 0) {
        direction = -1;
    } else {
        fprintf(stderr, "mode must be encode or decode\n");
        return 1;
    }

    for (int i = 0; argv[2][i]; i++) {
        putchar(shift(argv[2][i], direction));
    }
    putchar('\n');

    return 0;
}

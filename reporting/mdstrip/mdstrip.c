#include <ctype.h>
#include <stdio.h>
#include <string.h>

static void stripInline(char *line) {
    char out[4096];
    int oi = 0;
    int len = (int)strlen(line);

    for (int i = 0; i < len && oi < (int)sizeof(out) - 1; i++) {
        char c = line[i];

        if ((c == '*' || c == '_') && i + 1 < len) {
            continue;
        }
        if (c == '`') {
            continue;
        }
        if (c == '[') {
            int j = i + 1;
            while (j < len && line[j] != ']') {
                out[oi++] = line[j++];
            }
            i = j;
            while (i < len && line[i] != ')') {
                i++;
            }
            continue;
        }
        out[oi++] = c;
    }
    out[oi] = '\0';
    strcpy(line, out);
}

int main(int argc, char **argv) {
    FILE *in = stdin;
    if (argc > 1) {
        in = fopen(argv[1], "r");
        if (!in) {
            fprintf(stderr, "cannot open %s\n", argv[1]);
            return 1;
        }
    }

    char line[4096];
    while (fgets(line, sizeof(line), in)) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }

        char *p = line;
        while (*p == '#' || *p == ' ') {
            p++;
        }
        memmove(line, p, strlen(p) + 1);

        if (strncmp(line, "- ", 2) == 0 || strncmp(line, "* ", 2) == 0) {
            memmove(line, line + 2, strlen(line + 2) + 1);
            printf("  - ");
        }

        stripInline(line);
        printf("%s\n", line);
    }

    if (in != stdin) {
        fclose(in);
    }
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAPE_SIZE 30000

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <program.bf> [input]\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "rb");
    if (!f) {
        fprintf(stderr, "cannot open %s\n", argv[1]);
        return 1;
    }
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *prog = malloc((size_t)len + 1);
    if (fread(prog, 1, (size_t)len, f) != (size_t)len) {
        fprintf(stderr, "short read\n");
        return 1;
    }
    prog[len] = '\0';
    fclose(f);

    const char *input = argc > 2 ? argv[2] : "";
    size_t inputPos = 0;

    unsigned char tape[TAPE_SIZE];
    memset(tape, 0, sizeof(tape));
    int ptr = 0;

    long jumpTable[TAPE_SIZE];
    long stack[TAPE_SIZE];
    int sp = 0;

    for (long i = 0; i < len; i++) {
        if (prog[i] == '[') {
            stack[sp++] = i;
        } else if (prog[i] == ']') {
            if (sp == 0) {
                fprintf(stderr, "unmatched ] at %ld\n", i);
                return 1;
            }
            long open = stack[--sp];
            jumpTable[open] = i;
            jumpTable[i] = open;
        }
    }
    if (sp != 0) {
        fprintf(stderr, "unmatched [\n");
        return 1;
    }

    for (long pc = 0; pc < len; pc++) {
        switch (prog[pc]) {
            case '>': ptr = (ptr + 1) % TAPE_SIZE; break;
            case '<': ptr = (ptr - 1 + TAPE_SIZE) % TAPE_SIZE; break;
            case '+': tape[ptr]++; break;
            case '-': tape[ptr]--; break;
            case '.': putchar(tape[ptr]); break;
            case ',':
                tape[ptr] = inputPos < strlen(input) ? (unsigned char)input[inputPos++] : 0;
                break;
            case '[':
                if (tape[ptr] == 0) {
                    pc = jumpTable[pc];
                }
                break;
            case ']':
                if (tape[ptr] != 0) {
                    pc = jumpTable[pc];
                }
                break;
        }
    }

    free(prog);
    return 0;
}

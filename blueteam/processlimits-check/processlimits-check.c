#include <stdio.h>
#include <sys/resource.h>

typedef struct {
    int resource;
    const char *name;
    rlim_t recommendedMin;
    const char *note;
} LimitCheck;

static LimitCheck checks[] = {
    {RLIMIT_NOFILE, "open files (nofile)", 4096, "too low can cause denial-of-service under load; too high (unlimited) can mask fd leaks"},
    {RLIMIT_NPROC, "processes (nproc)", 1024, "should be bounded to limit fork-bomb style resource exhaustion"},
    {RLIMIT_CORE, "core dump size (core)", 0, "core dumps can leak sensitive memory contents (secrets, keys) if not disabled or secured"},
    {RLIMIT_STACK, "stack size (stack)", 1024 * 1024, "unusually small stack limits can indicate a hardened/restricted environment"},
};

static void printLimit(rlim_t v) {
    if (v == RLIM_INFINITY) {
        printf("unlimited");
    } else {
        printf("%lu", (unsigned long)v);
    }
}

int main(void) {
    size_t n = sizeof(checks) / sizeof(checks[0]);

    for (size_t i = 0; i < n; i++) {
        struct rlimit rl;
        if (getrlimit(checks[i].resource, &rl) != 0) {
            printf("%-24s: could not read limit\n", checks[i].name);
            continue;
        }

        printf("%-24s soft=", checks[i].name);
        printLimit(rl.rlim_cur);
        printf(" hard=");
        printLimit(rl.rlim_max);
        printf("\n");

        if (checks[i].resource == RLIMIT_CORE) {
            if (rl.rlim_cur != 0) {
                printf("  note: core dumps are enabled -- %s\n", checks[i].note);
            }
        } else if (rl.rlim_cur != RLIM_INFINITY && rl.rlim_cur < checks[i].recommendedMin) {
            printf("  note: soft limit is below a commonly suggested minimum of %lu -- %s\n",
                   (unsigned long)checks[i].recommendedMin, checks[i].note);
        }
    }

    return 0;
}

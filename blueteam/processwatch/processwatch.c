#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static const char *suspiciousDirs[] = {"/tmp/", "/dev/shm/", "/var/tmp/", NULL};

static int readLink(const char *path, char *out, size_t cap) {
    ssize_t n = readlink(path, out, cap - 1);
    if (n < 0) return 0;
    out[n] = '\0';
    return 1;
}

static int readCmdline(const char *path, char *out, size_t cap) {
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    size_t n = fread(out, 1, cap - 1, f);
    fclose(f);
    for (size_t i = 0; i < n; i++) {
        if (out[i] == '\0') out[i] = ' ';
    }
    out[n] = '\0';
    return 1;
}

int main(void) {
    DIR *procDir = opendir("/proc");
    if (!procDir) {
        fprintf(stderr, "cannot open /proc (Linux-only tool)\n");
        return 1;
    }

    struct dirent *entry;
    int flagged = 0;
    int total = 0;

    while ((entry = readdir(procDir)) != NULL) {
        int isPid = 1;
        for (const char *p = entry->d_name; *p; p++) {
            if (*p < '0' || *p > '9') { isPid = 0; break; }
        }
        if (!isPid) continue;
        total++;

        char exePath[300], cmdPath[300], exeTarget[512], cmdline[512];
        snprintf(exePath, sizeof(exePath), "/proc/%s/exe", entry->d_name);
        snprintf(cmdPath, sizeof(cmdPath), "/proc/%s/cmdline", entry->d_name);

        int hasExe = readLink(exePath, exeTarget, sizeof(exeTarget));
        int hasCmd = readCmdline(cmdPath, cmdline, sizeof(cmdline));

        int flag = 0;
        char reason[1024] = "";

        if (hasExe && strstr(exeTarget, "(deleted)")) {
            flag = 1;
            snprintf(reason, sizeof(reason), "running from a deleted binary (%s)", exeTarget);
        } else if (hasExe) {
            for (int i = 0; suspiciousDirs[i]; i++) {
                if (strncmp(exeTarget, suspiciousDirs[i], strlen(suspiciousDirs[i])) == 0) {
                    flag = 1;
                    snprintf(reason, sizeof(reason), "executable located in %s (%s)", suspiciousDirs[i], exeTarget);
                    break;
                }
            }
        }

        if (flag) {
            printf("pid %s: %s\n", entry->d_name, reason);
            if (hasCmd && strlen(cmdline) > 0) {
                printf("  cmdline: %s\n", cmdline);
            }
            flagged++;
        }
    }

    closedir(procDir);
    printf("%d of %d processes flagged\n", flagged, total);
    return 0;
}

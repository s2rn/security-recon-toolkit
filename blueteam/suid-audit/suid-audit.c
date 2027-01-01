#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

static const char *commonSuidWhitelist[] = {
    "/usr/bin/sudo", "/usr/bin/su", "/usr/bin/passwd", "/usr/bin/mount",
    "/usr/bin/umount", "/usr/bin/newgrp", "/usr/bin/gpasswd", "/usr/bin/chsh",
    "/usr/bin/chfn", "/usr/bin/fusermount", "/usr/bin/fusermount3",
    "/usr/lib/openssh/ssh-keysign", "/usr/bin/pkexec", "/usr/bin/mount.cifs",
    NULL,
};

static int isWhitelisted(const char *path) {
    for (int i = 0; commonSuidWhitelist[i]; i++) {
        if (strcmp(path, commonSuidWhitelist[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

static void scanDir(const char *dirPath, int *total, int *flagged) {
    DIR *d = opendir(dirPath);
    if (!d) return;

    struct dirent *entry;
    while ((entry = readdir(d)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;

        char fullPath[1024];
        snprintf(fullPath, sizeof(fullPath), "%s/%s", dirPath, entry->d_name);

        struct stat st;
        if (lstat(fullPath, &st) != 0) continue;

        if (S_ISDIR(st.st_mode)) {
            scanDir(fullPath, total, flagged);
            continue;
        }

        if (!S_ISREG(st.st_mode)) continue;

        if (st.st_mode & (S_ISUID | S_ISGID)) {
            (*total)++;
            const char *kind = (st.st_mode & S_ISUID) && (st.st_mode & S_ISGID) ? "SUID+SGID"
                              : (st.st_mode & S_ISUID) ? "SUID" : "SGID";

            if (!isWhitelisted(fullPath)) {
                printf("[review] %s  %s  owner-uid=%d mode=%o\n", kind, fullPath, st.st_uid, st.st_mode & 07777);
                (*flagged)++;
            }
        }
    }
    closedir(d);
}

int main(int argc, char **argv) {
    const char *root = argc > 1 ? argv[1] : "/usr/bin";

    int total = 0, flagged = 0;
    scanDir(root, &total, &flagged);

    printf("%d SUID/SGID binaries found under %s, %d not on the common whitelist\n", total, root, flagged);
    return 0;
}

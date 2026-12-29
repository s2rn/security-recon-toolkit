#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <elf-file>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "rb");
    if (!f) {
        fprintf(stderr, "cannot open %s\n", argv[1]);
        return 1;
    }

    unsigned char e_ident[16];
    if (fread(e_ident, 1, 16, f) != 16) {
        fprintf(stderr, "file too short\n");
        return 1;
    }

    if (e_ident[0] != 0x7F || e_ident[1] != 'E' || e_ident[2] != 'L' || e_ident[3] != 'F') {
        fprintf(stderr, "not an ELF file\n");
        return 1;
    }

    int is64 = (e_ident[4] == 2);
    int isLittleEndian = (e_ident[5] == 1);

    const char *classNames[] = {"invalid", "ELF32", "ELF64"};
    const char *osNames[] = {
        "System V", "HP-UX", "NetBSD", "Linux", "GNU Hurd", "Solaris",
        "AIX", "IRIX", "FreeBSD", "Tru64", "Novell Modesto", "OpenBSD"
    };
    const char *typeNames[] = {"NONE", "REL (relocatable)", "EXEC (executable)", "DYN (shared object/PIE)", "CORE"};
    const char *machineNames16[] = {
        [0] = "none", [3] = "x86", [40] = "ARM", [62] = "x86-64",
        [183] = "AArch64", [243] = "RISC-V"
    };

    printf("class: %s\n", classNames[e_ident[4] <= 2 ? e_ident[4] : 0]);
    printf("data encoding: %s\n", isLittleEndian ? "little-endian" : "big-endian");
    printf("OS/ABI: %s\n", e_ident[7] < 12 ? osNames[e_ident[7]] : "unknown");

    uint16_t e_type;
    uint16_t e_machine;
    uint64_t e_entry;

    if (is64) {
        unsigned char rest[48];
        if (fread(rest, 1, 48, f) != 48) {
            fprintf(stderr, "file too short for 64-bit header\n");
            return 1;
        }
        e_type = rest[0] | (rest[1] << 8);
        e_machine = rest[2] | (rest[3] << 8);
        memcpy(&e_entry, rest + 8, 8);
    } else {
        unsigned char rest[36];
        if (fread(rest, 1, 36, f) != 36) {
            fprintf(stderr, "file too short for 32-bit header\n");
            return 1;
        }
        e_type = rest[0] | (rest[1] << 8);
        e_machine = rest[2] | (rest[3] << 8);
        uint32_t entry32;
        memcpy(&entry32, rest + 4, 4);
        e_entry = entry32;
    }

    printf("type: %s\n", e_type < 5 ? typeNames[e_type] : "unknown/processor-specific");
    printf("machine: %s\n", (e_machine < 256 && machineNames16[e_machine]) ? machineNames16[e_machine] : "unknown");
    printf("entry point: 0x%lx\n", (unsigned long)e_entry);

    fclose(f);
    return 0;
}

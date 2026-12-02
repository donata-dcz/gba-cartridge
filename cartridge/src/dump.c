/*
** EPITECH PROJECT, 2026
** gba-cartridge
** File description:
** dump.c
*/

#include <stdio.h>
#include <string.h>
#include "cartridge.h"

static const char *valid_str(int ok)
{
    return ok ? "valid" : "invalid";
}

static void print_entry(const gba_header_t *h)
{
    uint32_t target = 0;
    int is_branch = decode_branch(h->entry, &target);

    printf("  ├── entry\n");
    printf("  │   ├── valid: %s\n", valid_str(is_branch));
    printf("  │   ├── raw: 0x%08x\n", h->entry);
    if (is_branch)
        printf("  │   └── opcode: b 0x%x\n", target);
    else
        printf("  │   └── opcode: ??\n");
}

static void print_fields(const gba_header_t *h)
{
    int reserved_ok = is_zero(h->reserved, sizeof(h->reserved))
        && is_zero(h->reserved2, sizeof(h->reserved2));

    printf("  ├── game title: %.12s\n", h->title);
    printf("  ├── game code: %.4s\n", h->game_code);
    printf("  ├── marker code: %.2s\n", h->maker);
    printf("  ├── fixed value: %s (%02xh)\n",
        valid_str(h->fixed == FIXED_VALUE), h->fixed);
    printf("  ├── unit code: %02x\n", h->unit_code);
    printf("  ├── device type: %02xh\n", h->device_type);
    printf("  ├── reserved: %s\n", valid_str(reserved_ok));
    printf("  ├── software_ver: %02xh\n", h->version);
}

static void print_checksum(const gba_header_t *h, uint8_t ours)
{
    printf("  └── checksum:\n");
    printf("      ├── valid: %s\n", valid_str(ours == h->checksum));
    printf("      ├── rom: %02x\n", h->checksum);
    printf("      └── our: %02x\n", ours);
}

int dump_file(const char *path)
{
    uint8_t raw[HEADER_SIZE];
    gba_header_t h;

    if (read_header(path, raw) != 0)
        return 1;
    memcpy(&h, raw, sizeof(h));
    printf("  %s:\n", path);
    print_entry(&h);
    print_fields(&h);
    print_checksum(&h, compute_checksum(raw));
    return 0;
}

/*
** EPITECH PROJECT, 2026
** gba-cartridge
** File description:
** header.c
*/

#include <stdio.h>
#include "cartridge.h"

int read_header(const char *path, uint8_t *raw)
{
    FILE *f = fopen(path, "rb");
    size_t n = 0;

    if (f == NULL) {
        perror(path);
        return 1;
    }
    n = fread(raw, 1, HEADER_SIZE, f);
    fclose(f);
    if (n < HEADER_SIZE) {
        fprintf(stderr, "%s: fichier trop petit (%zu octets)\n", path, n);
        return 1;
    }
    return 0;
}

uint8_t compute_checksum(const uint8_t *raw)
{
    uint8_t chk = 0;
    int i = 0;

    for (i = CHECKSUM_START; i <= CHECKSUM_END; i++)
        chk -= raw[i];
    return (uint8_t)(chk - 0x19);
}

int decode_branch(uint32_t raw, uint32_t *target)
{
    int32_t offset = raw & 0x00FFFFFF;

    if ((raw >> 24) != ARM_BRANCH)
        return 0;
    if (offset & 0x00800000)
        offset -= 0x01000000;
    *target = (uint32_t)(8 + offset * 4);
    return 1;
}

uint32_t encode_branch(uint32_t target)
{
    uint32_t offset = (target - 8) / 4;

    return ((uint32_t)ARM_BRANCH << 24) | (offset & 0x00FFFFFF);
}

int is_zero(const uint8_t *buf, size_t len)
{
    size_t i = 0;

    for (i = 0; i < len; i++)
        if (buf[i] != 0)
            return 0;
    return 1;
}

/*
** EPITECH PROJECT, 2026
** gba-cartridge
** File description:
** rom.c
*/

#include <stdio.h>
#include "cartridge.h"

static int copy_file(FILE *dst, const char *src)
{
    FILE *in = fopen(src, "rb");
    uint8_t buf[4096];
    size_t n = 0;

    if (in == NULL) {
        perror(src);
        return 1;
    }
    n = fread(buf, 1, sizeof(buf), in);
    while (n > 0) {
        fwrite(buf, 1, n, dst);
        n = fread(buf, 1, sizeof(buf), in);
    }
    fclose(in);
    return 0;
}

int write_rom(const gen_args_t *args, const gba_header_t *h)
{
    FILE *out = fopen(args->output, "wb");
    int status = 0;

    if (out == NULL) {
        perror(args->output);
        return 1;
    }
    fwrite(h, 1, sizeof(*h), out);
    status = copy_file(out, args->binary);
    fclose(out);
    if (status != 0)
        remove(args->output);
    return status;
}

/*
** EPITECH PROJECT, 2026
** gba-cartridge
** File description:
** main.c
*/

#include <stdio.h>
#include <string.h>
#include "cartridge.h"

static void usage(const char *prog)
{
    fprintf(stderr, "Usage: %s hdr dump ROM.gba [ROM.gba ...]\n", prog);
    fprintf(stderr, "       %s hdr gen -b BIN -o ROM ", prog);
    fprintf(stderr, "[-n NAME] [-l LOGO_ROM]\n");
}

int main(int argc, char **argv)
{
    int status = 1;

    if (argc >= 2 && strcmp(argv[1], "hdr") == 0)
        status = cmd_hdr(argc - 2, argv + 2);
    else
        usage(argv[0]);
    return status ? 84 : 0;
}

/*
** EPITECH PROJECT, 2026
** gba-cartridge
** File description:
** commands.c
*/

#include <stdio.h>
#include <string.h>
#include "cartridge.h"

int cmd_dump(int argc, char **argv)
{
    int status = 0;
    int i = 0;

    if (argc < 1) {
        fprintf(stderr, "Usage: cartridge hdr dump ROM.gba [ROM.gba ...]\n");
        return 1;
    }
    for (i = 0; i < argc; i++)
        status |= dump_file(argv[i]);
    return status;
}

int cmd_hdr(int argc, char **argv)
{
    if (argc >= 1 && strcmp(argv[0], "dump") == 0)
        return cmd_dump(argc - 1, argv + 1);
    if (argc >= 1 && strcmp(argv[0], "gen") == 0)
        return cmd_gen(argc - 1, argv + 1);
    fprintf(stderr, "Usage: cartridge hdr dump|gen [OPTIONS]\n");
    return 1;
}

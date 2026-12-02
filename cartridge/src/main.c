/*
** EPITECH PROJECT, 2026
** gba-cartridge
** File description:
** main.c
*/

#include <stdio.h>
#include "cartridge.h"

int main(int argc, char **argv)
{
    int status = 0;
    int i = 0;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s ROM.gba [ROM.gba ...]\n", argv[0]);
        return 84;
    }
    for (i = 1; i < argc; i++)
        status |= dump_file(argv[i]);
    return status ? 84 : 0;
}

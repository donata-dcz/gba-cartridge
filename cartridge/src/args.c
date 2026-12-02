/*
** EPITECH PROJECT, 2026
** gba-cartridge
** File description:
** args.c
*/

#include <stdio.h>
#include <string.h>
#include "cartridge.h"

static int match_opt(const char *arg, const char *shrt, const char *lng)
{
    return strcmp(arg, shrt) == 0 || strcmp(arg, lng) == 0;
}

static const char **find_slot(gen_args_t *a, const char *arg)
{
    if (match_opt(arg, "-b", "--binary"))
        return &a->binary;
    if (match_opt(arg, "-o", "--output"))
        return &a->output;
    if (match_opt(arg, "-n", "--name"))
        return &a->name;
    if (match_opt(arg, "-l", "--logo"))
        return &a->logo_rom;
    return NULL;
}

int parse_gen_args(int argc, char **argv, gen_args_t *args)
{
    const char **slot = NULL;
    int i = 0;

    for (i = 0; i < argc; i += 2) {
        slot = find_slot(args, argv[i]);
        if (slot == NULL || i + 1 >= argc) {
            fprintf(stderr, "gen: option invalide: %s\n", argv[i]);
            return 1;
        }
        *slot = argv[i + 1];
    }
    if (args->binary == NULL || args->output == NULL) {
        fprintf(stderr, "gen: -b et -o sont requis\n");
        return 1;
    }
    return 0;
}

void default_name(const char *path, char *buf, size_t size)
{
    const char *base = strrchr(path, '/');
    char *dot = NULL;

    if (base == NULL)
        base = path;
    else
        base++;
    snprintf(buf, size, "%s", base);
    dot = strrchr(buf, '.');
    if (dot != NULL)
        *dot = '\0';
}

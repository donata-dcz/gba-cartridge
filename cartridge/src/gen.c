/*
** EPITECH PROJECT, 2026
** gba-cartridge
** File description:
** gen.c
*/

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "cartridge.h"

static int load_logo(const char *rom, uint8_t *logo)
{
    uint8_t raw[HEADER_SIZE];
    gba_header_t h;

    if (rom == NULL) {
        fprintf(stderr, "attention: pas de logo (-l ROM), logo a zero\n");
        memset(logo, 0, LOGO_SIZE);
        return 0;
    }
    if (read_header(rom, raw) != 0)
        return 1;
    memcpy(&h, raw, sizeof(h));
    memcpy(logo, h.logo, LOGO_SIZE);
    return 0;
}

static void set_title(char *dst, const char *src)
{
    size_t i = 0;

    for (i = 0; i < TITLE_SIZE && src[i] != '\0'; i++)
        dst[i] = (char)toupper((unsigned char)src[i]);
}

static void fill_header(gba_header_t *h, const uint8_t *logo, const char *name)
{
    uint8_t raw[HEADER_SIZE];

    memset(h, 0, sizeof(*h));
    h->entry = encode_branch(HEADER_SIZE);
    memcpy(h->logo, logo, LOGO_SIZE);
    set_title(h->title, name);
    memcpy(h->game_code, "AAAE", sizeof(h->game_code));
    memcpy(h->maker, "00", sizeof(h->maker));
    h->fixed = FIXED_VALUE;
    memcpy(raw, h, sizeof(*h));
    h->checksum = compute_checksum(raw);
}

int cmd_gen(int argc, char **argv)
{
    gen_args_t args;
    uint8_t logo[LOGO_SIZE];
    gba_header_t h;
    char name[256];

    memset(&args, 0, sizeof(args));
    if (parse_gen_args(argc, argv, &args) != 0)
        return 1;
    if (load_logo(args.logo_rom, logo) != 0)
        return 1;
    if (args.name == NULL) {
        default_name(args.binary, name, sizeof(name));
        args.name = name;
    }
    fill_header(&h, logo, args.name);
    return write_rom(&args, &h);
}

/*
** EPITECH PROJECT, 2026
** gba-cartridge
** File description:
** cartridge.h
*/

#ifndef CARTRIDGE_H
    #define CARTRIDGE_H
    #define HEADER_SIZE 0xC0
    #define LOGO_SIZE 156
    #define TITLE_SIZE 12
    #define CHECKSUM_START 0xA0
    #define CHECKSUM_END 0xBC
    #define FIXED_VALUE 0x96
    #define ARM_BRANCH 0xEA
    #include <stdint.h>
    #include <stddef.h>

typedef struct __attribute__((packed)) {
    uint32_t entry;
    uint8_t logo[LOGO_SIZE];
    char title[TITLE_SIZE];
    char game_code[4];
    char maker[2];
    uint8_t fixed;
    uint8_t unit_code;
    uint8_t device_type;
    uint8_t reserved[7];
    uint8_t version;
    uint8_t checksum;
    uint8_t reserved2[2];
} gba_header_t;

typedef struct {
    const char *binary;
    const char *output;
    const char *name;
    const char *logo_rom;
} gen_args_t;

int read_header(const char *path, uint8_t *raw);
uint8_t compute_checksum(const uint8_t *raw);
int decode_branch(uint32_t raw, uint32_t *target);
uint32_t encode_branch(uint32_t target);
int is_zero(const uint8_t *buf, size_t len);
int dump_file(const char *path);
int parse_gen_args(int argc, char **argv, gen_args_t *args);
void default_name(const char *path, char *buf, size_t size);
int write_rom(const gen_args_t *args, const gba_header_t *h);
int cmd_dump(int argc, char **argv);
int cmd_gen(int argc, char **argv);
int cmd_hdr(int argc, char **argv);

#endif

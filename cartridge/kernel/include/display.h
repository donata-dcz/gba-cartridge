/*
** EPITECH PROJECT, 2026
** gba-cartridge
** File description:
** display.h
*/

#ifndef DISPLAY_H_
    #define DISPLAY_H_
    #define D_WIDTH 240
    #define D_HEIGHT 160
    #define HW_LCD_DISPCNT_ADDR 0x04000000
    #define HW_VRAM_ADDR 0x06000000
    #define DISPCNT_MODE3_BG2 0x0403
    #include "types.h"

typedef u16 color_t;

enum {
    C_WHITE = 0x7fff,
    C_BLACK = 0x0000,
    C_BLUE = 0x7c00,
    C_GREEN = 0x03e0,
    C_RED = 0x001f
};

    #define C_RGB(r, g, b) (((b) << 10) | ((g) << 5) | (r))

extern void dinit(void);

extern void dclear(color_t color);

#endif

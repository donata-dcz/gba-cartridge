/*
** EPITECH PROJECT, 2026
** gba-cartridge
** File description:
** display.c
*/

#include "display.h"

void dinit(void)
{
    volatile u16 *dispcnt = (volatile u16 *)HW_LCD_DISPCNT_ADDR;

    *dispcnt = DISPCNT_MODE3_BG2;
}

void dclear(color_t color)
{
    volatile u16 *vram = (volatile u16 *)HW_VRAM_ADDR;
    u32 i = 0;

    for (i = 0; i < D_WIDTH * D_HEIGHT; i++)
        vram[i] = color;
}

#include "display.h"

/*
 * Board: g87-1505
 * CPU:   AT91SAM9260 (ARM926EJ-S @ 18 MHz crystal, ~99 MHz MCK via PLL)
 * Flash: S29GL064N90FFI02  — 64 Mbit NOR flash
 * RAM:   AS4C4M16SA-7BCN   — 64 MB SDRAM
 * IC:    TDA8026C2          — I2C multi smart-card interface
 */

/*
 * board_cstartup.S calls LowLevelInit() before main().
 * Replace this stub with board_lowlevel.c when bringing up real hardware
 * (PLL configuration, SDRAM init, etc.).
 */
void LowLevelInit(void) {}

int main(void)
{
    display_init();

    /* Draw a 1-pixel border as a sanity check */
    int x, y;
    for (x = 0; x < DISPLAY_WIDTH; x++) {
        display_pixel(x, 0, 1);
        display_pixel(x, DISPLAY_HEIGHT - 1, 1);
    }
    for (y = 1; y < DISPLAY_HEIGHT - 1; y++) {
        display_pixel(0, y, 1);
        display_pixel(DISPLAY_WIDTH - 1, y, 1);
    }
    display_flush();

    for (;;)
        ;
}

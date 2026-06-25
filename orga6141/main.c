#include "display.h"

/*
 * Board: orga6141
 * CPU:   AT91SAM9G45 (ARM926EJ-S @ 12 MHz crystal, ~133 MHz MCK via PLL)
 * MCU:   PIC12F509              — 8-bit co-controller
 * NAND:  F59L1G81LA             — 1 Gbit NAND flash
 * RAM:   NT5TU32M16FG           — 512 Mb DDR2 SDRAM
 * Flash: EN25QA64A              — 64 Mbit SPI NOR flash
 * ETH:   SMSC LAN8710A          — 10/100 Ethernet PHY
 * LCD:   TFT2P2844 / TFT8K7423FPC (400×240, 16bpp RGB565 via LCDC DMA)
 */

/*
 * board_cstartup.S calls LowLevelInit() before main().
 * Replace this stub with board_lowlevel.c when bringing up real hardware
 * (PLL configuration, DDR2 init, etc.).
 */
void LowLevelInit(void) {}

int main(void)
{
    display_init();     /* framebuffer DMA starts; panel shows COLOR_BLACK */

    for (;;)
        ;
}

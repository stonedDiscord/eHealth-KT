#include "display.h"
#include <stdint.h>
#include <board.h>
#include <pmc/pmc.h>
#include <pio/pio.h>
#include <lcd/lcd.h>

/*
 * AT91SAM9G45 built-in LCDC → TFT2P2844 / Truly TFT8K7423FPC  400×240 TFT
 *
 * LCD data bus: PINS_LCD  (PIOE bits 1-30, Peripheral A) — from board.h
 * Panel power:  BOARD_LCD_ENABLE                          — from board.h
 *
 * Pixel format: 16-bit RGB565 (stored little-endian in display_fb).
 * The LCDC DMA reads display_fb continuously — writes to it appear on the
 * next frame with no further CPU action.
 */

/*
 * Timings for TFT8K7423FPC at 400×240 ~60 Hz.
 * Pixel clock target ≈ 7 MHz.
 * With BOARD_MCK = 133 MHz: CLKVAL = (133 / 2 / 7) − 1 ≈ 8.
 * The LCD_SetVerticalTimings / LCD_SetHorizontalTimings APIs store
 * (VPW−1), (VHDLY−1), (HBP−1), (HPW−1), (HFP−1) internally.
 */
#define LCD_PIXEL_CLOCK  7000000UL   /* Hz */
#define LCD_VFP      4U              /* vertical front porch (lines) */
#define LCD_VBP      4U              /* vertical back porch  (lines) */
#define LCD_VPW      4U              /* vertical sync pulse width */
#define LCD_VHDLY    2U              /* VSYNC edge → HSYNC rising, dot clocks */
#define LCD_HBP     43U              /* horizontal back porch,  dot clocks */
#define LCD_HPW      5U              /* horizontal sync pulse,   dot clocks */
#define LCD_HFP      8U              /* horizontal front porch,  dot clocks */

/* Frame size in 32-bit words: width × height × (bpp/8) / 4 */
#define LCD_FRAMESIZE  (DISPLAY_WIDTH * DISPLAY_HEIGHT * 2U / 4U)

/* 16bpp RGB565 framebuffer in SDRAM — 4-byte aligned for LCDC DMA */
uint16_t display_fb[DISPLAY_HEIGHT][DISPLAY_WIDTH] __attribute__((aligned(4)));

/* LCD bus and panel-enable pins (defined in at91sam9g45-ek/board.h) */
static const Pin PINS_LCD_BUS[]    = { PINS_LCD };
static const Pin PINS_LCD_POWER[]  = { BOARD_LCD_ENABLE };

void display_init(void)
{
    PMC_EnablePeripheral(AT91C_ID_LCDC);
    PMC_EnablePeripheral(AT91C_ID_PIOD_E);

    PIO_Configure(PINS_LCD_BUS,   PIO_LISTSIZE(PINS_LCD_BUS));
    PIO_Configure(PINS_LCD_POWER, PIO_LISTSIZE(PINS_LCD_POWER));

    /* Pixel clock: LCDCON1.CLKVAL = (MCK / 2 / pixelClock) − 1 */
    LCD_SetPixelClock(BOARD_MCK, LCD_PIXEL_CLOCK);

    /* Display type, colour depth, memory layout */
    LCD_SetDisplayType(AT91C_LCDC_DISTYPE_TFT);
    LCD_SetBitsPerPixel(AT91C_LCDC_PIXELSIZE_SIXTEENBITSPERPIXEL);
    LCD_SetMemoryFormat(AT91C_LCDC_MEMOR_LITTLEIND);  /* ARM is little-endian */
    LCD_SetClockMode(AT91C_LCDC_CLKMOD_ALWAYSACTIVE);

    /* Signal polarities — VSYNC and HSYNC active-low for TFT8K7423FPC */
    LCD_SetPolarities(AT91C_LCDC_INVVD_NORMALPOL,
                      AT91C_LCDC_INVFRAME_INVERTEDPOL,
                      AT91C_LCDC_INVLINE_INVERTEDPOL,
                      AT91C_LCDC_INVCLK_NORMALPOL,
                      AT91C_LCDC_INVDVAL_NORMALPOL);

    /* Geometry */
    LCD_SetSize(DISPLAY_WIDTH, DISPLAY_HEIGHT);

    /* Timing (API stores field − 1 for VPW, VHDLY, HBP, HPW, HFP) */
    LCD_SetVerticalTimings(LCD_VFP, LCD_VBP, LCD_VPW, LCD_VHDLY);
    LCD_SetHorizontalTimings(LCD_HBP, LCD_HPW, LCD_HFP);

    /* Point DMA at the framebuffer and set transfer size */
    LCD_SetFrameBufferAddress(display_fb);
    LCD_SetFrameSize(LCD_FRAMESIZE);
    LCD_SetBurstLength(8);

    display_clear(COLOR_BLACK);

    /* Start DMA then power on the panel (wait 1 frame before enabling) */
    LCD_EnableDma();
    LCD_Enable(1);
}

void display_clear(uint16_t colour)
{
    int y, x;
    for (y = 0; y < DISPLAY_HEIGHT; y++)
        for (x = 0; x < DISPLAY_WIDTH; x++)
            display_fb[y][x] = colour;
}

void display_pixel(int x, int y, uint16_t colour)
{
    if ((unsigned int)x < DISPLAY_WIDTH && (unsigned int)y < DISPLAY_HEIGHT)
        display_fb[y][x] = colour;
}

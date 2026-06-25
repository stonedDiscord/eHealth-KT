#include "display.h"
#include <board.h>
#include <pmc/pmc.h>
#include <pio/pio.h>
#include <spi/spi.h>

/*
 * AT91SAM9260 SPI0 → ST7565R-compatible 128×64 BW graphic LCD
 *
 * SPI0 bus (Peripheral A on PIOA):
 *   PA0 = MISO  PA1 = MOSI  PA2 = SPCK  PA3 = NPCS0 (CS)
 *
 * Additional GPIO (PIOB) — adjust pins to match board routing:
 *   PB0 = DC   (A0)  low = command, high = data
 *   PB1 = RST        active-low reset
 */

#define DISP_SPI        AT91C_BASE_SPI0
#define DISP_SPI_ID     AT91C_ID_SPI0
#define DISP_NPCS       0

/*
 * SCBR = BOARD_MCK / baudrate.  BOARD_MCK ≈ 99 MHz → SCBR ≈ 12 for 8 MHz.
 * AT91C_SPI_NCPHA = 1: capture on leading (rising) edge — SPI mode 0.
 */
#define DISP_CSR  (SPI_SCBR(8000000, BOARD_MCK) | AT91C_SPI_NCPHA)

/* DC and RST as GPIO outputs, initially high (data mode / not in reset) */
static const Pin PIN_DC  = {1 << 0, AT91C_BASE_PIOB, AT91C_ID_PIOB,
                             PIO_OUTPUT_1, PIO_DEFAULT};
static const Pin PIN_RST = {1 << 1, AT91C_BASE_PIOB, AT91C_ID_PIOB,
                             PIO_OUTPUT_1, PIO_DEFAULT};

/* SPI0 bus + chip-select pin (from EK board.h definitions) */
static const Pin PINS_SPI_BUS[] = {
    PIN_SPI0_MISO, PIN_SPI0_MOSI, PIN_SPI0_SPCK, PIN_SPI0_NPCS0
};

/* 1-bit framebuffer: 8 pages × 128 columns (each byte = 8 vertical pixels) */
static unsigned char fb[8][128];

static void delay_ms(unsigned int ms)
{
    /* Busy-wait: BOARD_MCK / 25 000 ≈ iterations per millisecond. */
    volatile unsigned int n = ms * (BOARD_MCK / 25000);
    while (n--) {}
}

/*
 * SPI_Write() already waits for TXEMPTY before loading TDR, so when
 * write_cmd() returns the byte is in the shift register (not yet fully
 * clocked out).  Calling write_cmd() again waits for TXEMPTY first,
 * which means DC is changed only after the previous byte finishes —
 * correct DC/data framing without an explicit extra wait.
 */
static void write_cmd(unsigned char cmd)
{
    while (!SPI_IsFinished(DISP_SPI)) {}
    PIO_Clear(&PIN_DC);
    SPI_Write(DISP_SPI, DISP_NPCS, cmd);
}

void display_init(void)
{
    PMC_EnablePeripheral(AT91C_ID_PIOB);

    PIO_Configure(&PIN_DC,  1);
    PIO_Configure(&PIN_RST, 1);
    PIO_Configure(PINS_SPI_BUS, PIO_LISTSIZE(PINS_SPI_BUS));

    /* SPI_Configure enables SPI0 PMC clock and resets the peripheral */
    SPI_Configure(DISP_SPI, DISP_SPI_ID,
                  AT91C_SPI_MSTR | AT91C_SPI_MODFDIS | SPI_PCS(DISP_NPCS));
    SPI_ConfigureNPCS(DISP_SPI, DISP_NPCS, DISP_CSR);
    SPI_Enable(DISP_SPI);

    /* Hardware reset pulse */
    PIO_Clear(&PIN_RST);
    delay_ms(1);
    PIO_Set(&PIN_RST);
    delay_ms(10);

    /* ST7565R initialisation sequence */
    write_cmd(0xAE);    /* display off */
    write_cmd(0xA2);    /* bias 1/9 (for 1/64 duty, 128×64) */
    write_cmd(0xA1);    /* ADC: segment remap (column 0 → SEG0) */
    write_cmd(0xC8);    /* COM: reverse scan direction */
    write_cmd(0xA6);    /* normal display (not inverted) */
    write_cmd(0x2F);    /* power: booster + regulator + follower on */
    write_cmd(0x26);    /* V0 voltage regulator ratio = 6 */
    write_cmd(0x81);    /* set contrast — two-byte command */
    write_cmd(0x10);    /* contrast value (0–63; tune per panel) */
    write_cmd(0x40);    /* display start line = 0 */
    write_cmd(0xAF);    /* display on */

    display_clear();
    display_flush();
}

void display_clear(void)
{
    int p, c;
    for (p = 0; p < 8; p++)
        for (c = 0; c < 128; c++)
            fb[p][c] = 0x00;
}

void display_pixel(int x, int y, int on)
{
    unsigned char bit;
    if ((unsigned int)x >= DISPLAY_WIDTH || (unsigned int)y >= DISPLAY_HEIGHT)
        return;
    bit = (unsigned char)(1u << (y & 7));
    if (on)
        fb[y >> 3][x] |=  bit;
    else
        fb[y >> 3][x] &= (unsigned char)~bit;
}

void display_flush(void)
{
    int page, col;
    for (page = 0; page < 8; page++) {
        write_cmd((unsigned char)(0xB0 | page));  /* set page address */
        write_cmd(0x10);                           /* column high nibble = 0 */
        write_cmd(0x00);                           /* column low  nibble = 0 */

        /* Switch to data mode once, then burst 128 bytes.
         * SPI_Write waits for TXEMPTY at its start, so DC is stable
         * before the first data byte begins clocking. */
        while (!SPI_IsFinished(DISP_SPI)) {}
        PIO_Set(&PIN_DC);
        for (col = 0; col < 128; col++)
            SPI_Write(DISP_SPI, DISP_NPCS, fb[page][col]);
    }
    while (!SPI_IsFinished(DISP_SPI)) {}
}

#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

#define DISPLAY_WIDTH   400
#define DISPLAY_HEIGHT  240

/* Pack 5-6-5 RGB into a uint16_t (r/b in range 0-31, g in range 0-63) */
#define RGB565(r, g, b) \
    ((uint16_t)(((uint16_t)(r) << 11) | ((uint16_t)(g) << 5) | (uint16_t)(b)))

#define COLOR_BLACK     RGB565( 0,  0,  0)
#define COLOR_WHITE     RGB565(31, 63, 31)

void     display_init(void);
void     display_clear(uint16_t colour);
void     display_pixel(int x, int y, uint16_t colour);

/* Direct framebuffer access for bulk drawing */
extern uint16_t display_fb[DISPLAY_HEIGHT][DISPLAY_WIDTH];

#endif /* DISPLAY_H */

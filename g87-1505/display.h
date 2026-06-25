#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

#define DISPLAY_WIDTH   128
#define DISPLAY_HEIGHT  64

void display_init(void);
void display_clear(void);
void display_pixel(int x, int y, int on);
void display_flush(void);

#endif /* DISPLAY_H */

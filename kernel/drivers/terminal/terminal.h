#ifndef TERMINAL_H
#define TERMINAL_H

#include <stdint.h>

#define COLOR_WHITE 0x0F
#define COLOR_GREEN 0x02
#define COLOR_CYAN 0x0B
#define COLOR_RED 0x0C

void terminal_clear(void);
void terminal_putchar(char c);
void terminal_write(const char *str);

void set_font_color();

#endif
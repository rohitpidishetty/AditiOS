#ifndef SHELL_H
#define SHELL_H

#include <stdint.h>



#define COLOR_GREEN 0x02
#define COLOR_WHITE 0x0F

extern uint8_t terminal_color;


/* Terminal */
void terminal_clear(void);
void terminal_scroll(void);
void terminal_newline(void);
void terminal_putchar(char c);
void terminal_write(const char *str);

#endif
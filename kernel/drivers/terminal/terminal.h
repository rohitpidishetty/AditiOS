#ifndef TERMINAL_H
#define TERMINAL_H

#include <stdint.h>

void terminal_clear(void);
void terminal_putchar(char c);
void terminal_write(const char *str);

#endif
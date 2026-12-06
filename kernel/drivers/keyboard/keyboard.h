
#ifndef ADITI_KEYBOARD_H
#define ADITI_KEYBOARD_H

#include <stdint.h>

void keyboard_init(void);
char keyboard_read_char(void);
void keyboard_interrupt_handler(void);

#endif

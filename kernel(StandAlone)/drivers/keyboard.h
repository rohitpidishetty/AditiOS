#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdint.h>
#include "keyboard.h"

/* Keyboard I/O ports */
#define KEYBOARD_DATA_PORT   0x60
#define KEYBOARD_STATUS_PORT 0x64

typedef uint8_t u8;
typedef uint16_t u16;

/* Keyboard input */
char keyboard_read_char(void);

#endif
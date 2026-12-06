#include "sys_readchar.h"
#include "../drivers/keyboard/keyboard.h"

char sys_readchar_handler(void) {

    return keyboard_read_char();
}
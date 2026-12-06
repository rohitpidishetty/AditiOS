#include "sys_write.h"
#include "../drivers/terminal/terminal.h"

void sys_write_handler(const char *buffer) {

    if (buffer == 0)
        return;

    terminal_write(buffer);
}
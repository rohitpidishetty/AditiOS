#include "sys_write.h"
#include "../drivers/terminal/terminal.h"

void sys_write_handler(const char *buffer) {

  if (buffer == 0)
    return;

  terminal_write(buffer);
}

void write_cc(const char *buffer, int desc) {

  if (buffer == 0)
    return;

  switch (desc) {
    case 0:
      // Green
      set_font_color(COLOR_GREEN);
      terminal_write(buffer);
      break;

    case 1:
      // Blue
      set_font_color(COLOR_CYAN);
      terminal_write(buffer);
      break;

    case 2:
      // Red
      set_font_color(COLOR_RED);
      terminal_write(buffer);
      break;

    default:
      set_font_color(COLOR_WHITE);
      break;
  }

  set_font_color(COLOR_WHITE);
}

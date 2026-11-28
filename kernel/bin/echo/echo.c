#include "echo.h"
#include "../../shell.h"

int echo(size_t argc, char **argv) {
  if (argv == NULL || argc == 1)
    return -1;

  for (size_t idx = 1; idx < argc; idx++)
    terminal_write(argv[idx]);

  terminal_putchar('\n');
  return 0;
}
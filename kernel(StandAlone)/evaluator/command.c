#include "command.h"
#include "../shell.h"

#include "../bin/echo/echo.h"
#include "../utils/string.h"

static const Command commands[] = {
    {"echo", echo},
};

#define ADITI_COMMANDS_LEN (sizeof(commands) / sizeof(commands[0]))

void execute_command(size_t argc, char **argv) {
  if (argc == 0 || argv == NULL || argv[0] == NULL) {
    return;
  }

  for (size_t idx = 0; idx < ADITI_COMMANDS_LEN; idx++) {
    if (string_compare(argv[0], commands[idx].name) == 1) {
      commands[idx].handler(argc, argv);
      return;
    }
  }

  terminal_write("Command not found\n");
}
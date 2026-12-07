#include "shell.h"
#include "../syscall/syscall.h"
#include "./compiler/enums/cmd_token.h"
#include "./compiler/lexer/lexer.h"
#include <stddef.h>

#define BUFFER_LENGTH 128

void print_prompt(void) { sys_write_colorfully("root@AditiOS:~$ ", 0); }

void read_command(const char *buffer_content) {
  if (buffer_content == NULL)
    return;

  cmd_token *tokens[MAX_TOKENS] = {0};
  size_t tokens_count = 0;

  lexer(buffer_content, tokens, &tokens_count);
}

void shell_start(void) {

  while (1) {

    print_prompt();

    int input_length = 0;
    char buffer[BUFFER_LENGTH];
    while (1) {

      char c = sys_readchar();

      if (c == '\n') {
        read_command(buffer);
        sys_write("\n");
        break;
      }

      if (c == '\b') {

        if (input_length > 0) {
          sys_write("\b \b");
          input_length--;
          buffer[input_length] = '\0';
        }

        continue;
      }

      if (input_length >= BUFFER_LENGTH - 1) {
        sys_write_colorfully("\nSystem Error: Input Buffer Overflow ", 2);
        break;
      }
      char output[2] = {c, '\0'};
      sys_write(output);
      buffer[input_length] = c;
      input_length++;
      buffer[input_length] = '\0';
    }
  }
}
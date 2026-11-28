/* AditiOS (v0.1.0)
 * Interactive Kernel Terminal */

#include <stddef.h>
#include <stdint.h>

#include "compiler/enum/node.h"
#include "compiler/enum/token.h"
#include "compiler/lexer.h"
#include "compiler/parser.h"
#include "drivers/keyboard.h"
#include "evaluator/executor.h"
#include "memory/heap.h"
#include "shell.h" /* Load Shell */
#include "utils/string.h"

#define INPUT_SIZE 128

static char input[INPUT_SIZE];
static unsigned int input_length = 0;

static void execute_command(const char *command) {
  if (string_compare(command, ""))
    return;

  Token *tokens[MAX_TOKENS] = {0};
  size_t token_count = 0;

  lexer(tokens, command, &token_count);
  ASTnode *ast = parser(tokens, token_count);
  /**
   * if (ast != NULL) {
   *   ast_print(ast, 0);
   * }
   */
  executor(ast);
  mem_clean_up(ast);
}

static void shell_start(void) {
  while (1) {
    print_prompt();
    input_length = 0;
    while (1) {
      char c = keyboard_read_char();
      if (c == '\n') {
        terminal_putchar('\n');
        input[input_length] = '\0';
        break;
      }
      if (c == '\b') {
        if (input_length > 0) {
          input_length--;
          terminal_putchar('\b');
        }
        continue;
      }
      if (c == '\t')
        continue;
      if (input_length < INPUT_SIZE - 1) {
        input[input_length++] = c;
        terminal_putchar(c);
      }
    }
    execute_command(input);
  }
}

/* ============= KERNEL ENTRY =============== */

void aditi_kernel(void) {
  terminal_clear();

  terminal_write("\n");
  terminal_write("    Welcome to AditiOS (v0.1.0)\n");
  terminal_write("\n");
  shell_start();

  while (1)
    __asm__ volatile("hlt");
}
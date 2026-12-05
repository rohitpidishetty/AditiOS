#include "echo.h"
#include "../../shell.h"
#include "../../utils/string.h"
#include "../math/math.h"

char *solve_equation(char *expression) {
  double res = evaluate_expression(expression);

  char *sol = kmalloc(32);
  if (sol == NULL)
    return NULL;

  double_to_string(res, sol, 2);

  return sol;
}

int echo(size_t argc, char **argv) {
  if (argv == NULL || argc == 1) {
    return -1;
  }

  size_t l_paren_count = 0;
  char expression[128];
  size_t index = 0;

  for (size_t idx = 1; idx < argc; idx++) {

    if (argv[idx][0] == '(') {
      index = 0;
      l_paren_count = 0;
      while (idx < argc && index < sizeof(expression) - 1) {

        size_t j = 0;
        while (argv[idx][j] != '\0') {

          char c = argv[idx][j];

          if (c == '(')
            l_paren_count++;
          else if (c == ')')
            l_paren_count--;

          expression[index++] = c;
          j++;

          if (l_paren_count == 0)
            break;
        }

        idx++;

        if (l_paren_count == 0)
          break;
      }

      if (l_paren_count != 0) {
        terminal_write("Syntax Error: Unclosed parenthesis\n");
        return -1;
      }

      expression[index] = '\0';

      terminal_write(solve_equation(expression));
      terminal_putchar(' ');
      idx--;
      continue;
    }

    terminal_write(argv[idx]);
    terminal_putchar(' ');
  }

  terminal_putchar('\n');
  return 0;
}
#include "math.h"
#include "../../memory/heap.h"
#include "../../shell.h"
#include <stdbool.h>

typedef enum { R_PARAN, L_PARAN, OPERAND, OPERATOR } math_token_type;

typedef struct math_token {
  math_token_type type;
  char *word;
} math_token;

math_token math_tkns[100];
int math_token_idx = 0;

void add_math_token(char *word, math_token_type type) {
  math_token *token = kmalloc(sizeof(math_token));
}

void extract_number(char buffer, int *idx) {
  for (int i = 0; i < *idx; i++) {
    terminal_putchar(buffer[i]);
  }
  terminal_putchar('\n');
  (*idx) = 0;
  // Erase buffer
}

void math_lexer(char *expression, int length) {
  bool signed_num = false;
  math_token_type seen = -1;
  char number_buffer[100];
  int number_buffer_idx = 0;
  for (int i = 0; i < length; i++) {
    switch (expression[i]) {
      case ' ':
      case '\t':

        break;
      case '(':
        add_math_token("(", L_PARAN);
        seen = L_PARAN;
        break;
      case ')':
        // Handle collected number in buffer, as number will possibly end at this point.
        extract_number(&number_buffer, &number_buffer_idx);

        add_math_token(")", R_PARAN);
        seen = R_PARAN;
        break;
      case '+':
        // Handle collected number in buffer, as number will possibly end at this point.
        extract_number(&number_buffer, &number_buffer_idx);

        // Handle signed numbers (+ || -)

        add_math_token("+", OPERATOR);
        seen = OPERATOR;

        break;
      case '-':
        // Handle collected number in buffer, as number will possibly end at this point.
        extract_number(&number_buffer, &number_buffer_idx);

        // Handle signed numbers (+ || -)
        if (seen == OPERATOR) {
          signed_num = true;
        } else {
          add_math_token("-", OPERATOR);
        }
        seen = OPERATOR;
        break;
      case '*':
        // Handle collected number in buffer, as number will possibly end at this point.
        extract_number(&number_buffer, &number_buffer_idx);

        add_math_token("*", OPERATOR);
        seen = OPERATOR;
        break;
      case '/':
        // Handle collected number in buffer, as number will possibly end at this point.
        extract_number(&number_buffer, &number_buffer_idx);

        add_math_token("/", OPERATOR);
        seen = OPERATOR;
        break;
      default:
        // Numbers
        number_buffer[number_buffer_idx++] = expression[i];
        seen = OPERAND;
        break;
    }
  }
}

char *evaluate_expression(char *expression) {
  int length = 0;
  while (expression[length] != '\0')
    length++;
  math_lexer(expression, length);
  // 1. Lexer
  // 2. Parser
  // 3. Evaluator
  return "0\0";
}
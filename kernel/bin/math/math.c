#include "math.h"
#include "../../memory/heap.h"
#include "../../shell.h"

enum math_token_type { R_PARAN, L_PARAN, OPERAND, OPERATOR };

typedef struct math_token {
  math_token_type type;
  char *word;
} math_token;

void add_math_token(char *word, math_token_type type) {
  math_token *token = kmalloc(sizeof(math_token));
}

void math_lexer(char *expression, int length) {
  bool signed_num = false;
  char number_buffer[100];
  for (int i = 0; i < length; i++) {
    switch (expression[i]) {
      case '(':
        add_math_token("(", L_PARAN);
        break;
      case ')':
        add_math_token(")", R_PARAN);
        break;
      case '+':
        // Handle signed numbers (+ || -)
        add_math_token("+", OPERAND);
        break;
      case '-':
        // Handle signed numbers (+ || -)
        add_math_token("-", OPERAND);
        break;
      case '*':
        add_math_token("*", OPERAND);
        break;
      case '/':
        add_math_token("/", OPERAND);
        break;
      default:
        // Numbers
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
#include "math.h"
#include "../../memory/heap.h"
#include "../../shell.h"
#include <stdbool.h>

// ###########################(LEXER)################################

#define MAX_MATH_TOKENS 100

typedef enum {
  R_PAREN,
  L_PAREN,
  OPERAND,
  OPERATOR,
  POSITIVE_NUMBER,
  NEGATIVE_NUMBER
} math_token_type;

const char *math_token_type_map[] = {[R_PAREN] = "R_PAREN",
                                     [L_PAREN] = "L_PAREN",
                                     [OPERAND] = "OPERAND",
                                     [OPERATOR] = "OPERATOR",
                                     [POSITIVE_NUMBER] = "POSITIVE_NUMBER",
                                     [NEGATIVE_NUMBER] = "NEGATIVE_NUMBER"};

typedef struct math_token {
  math_token_type type;
  char *word;
} math_token;

math_token *math_tkns[MAX_MATH_TOKENS];
int math_token_idx = 0;

void add_math_token(char *word, math_token_type type, int word_len) {
  if (word == NULL) {
    terminal_write("Error: Invalid token\n");
    return;
  }
  math_token *token = kmalloc(sizeof(math_token));
  int i = 0;
  token->word = kmalloc(word_len);
  while (word[i] != '\0') {
    token->word[i] = word[i];
    i++;
  }
  token->word[i] = '\0';
  token->type = type;
  if (math_token_idx + 1 > MAX_MATH_TOKENS) {
    terminal_write("Error: Buffer Overflow");
    return;
  }
  math_tkns[math_token_idx++] = token;
}

void extract_number(char *buffer, int *idx, bool *signed_number) {
  int i = 0;
  if (buffer == NULL || (*idx) == 0) {
    return;
  }
  if ((*signed_number)) {
    add_math_token(buffer, NEGATIVE_NUMBER, *idx);
    (*signed_number) = false;
  } else
    add_math_token(buffer, POSITIVE_NUMBER, *idx);

  // Erase buffer
  for (; i < *idx; i++)
    buffer[i] = '\0';

  (*idx) = 0;
  buffer[i] = '\0';
}

void math_lexer(char *expression, int length) {
  bool signed_num = false;
  math_token_type seen = -1;
  char number_buffer[128] = {0};
  int number_buffer_idx = 0;
  for (int i = 0; i < length; i++) {
    switch (expression[i]) {
      case ' ':
      case '\t':
        break;
      case '(':
        add_math_token("(", L_PAREN, 1);
        seen = L_PAREN;
        break;
      case ')':
        // Handle collected number in buffer, as number will possibly end at this point.
        extract_number(&number_buffer, &number_buffer_idx, &signed_num);

        add_math_token(")", R_PAREN, 1);
        seen = R_PAREN;
        break;
      case '+':
        // Handle collected number in buffer, as number will possibly end at this point.

        // Handle signed numbers (+ || -)

        if (seen == OPERATOR || seen == L_PAREN || seen == -1) {
          signed_num = true;
        } else {
          extract_number(&number_buffer, &number_buffer_idx, &signed_num);
          add_math_token("+", OPERATOR, 1);
        }
        seen = OPERATOR;

        break;
      case '-':
        // Handle collected number in buffer, as number will possibly end at this point.

        // Handle signed numbers (+ || -)
        if (seen == OPERATOR || seen == L_PAREN || seen == -1) {
          signed_num = true;
        } else {
          extract_number(&number_buffer, &number_buffer_idx, &signed_num);
          add_math_token("-", OPERATOR, 1);
        }
        seen = OPERATOR;
        break;
      case '*':
        // Handle collected number in buffer, as number will possibly end at this point.
        extract_number(&number_buffer, &number_buffer_idx, &signed_num);

        add_math_token("*", OPERATOR, 1);
        seen = OPERATOR;
        break;
      case '/':
        // Handle collected number in buffer, as number will possibly end at this point.
        extract_number(&number_buffer, &number_buffer_idx, &signed_num);

        add_math_token("/", OPERATOR, 1);
        seen = OPERATOR;
        break;
      default:
        // Numbers
        if (number_buffer_idx < sizeof(number_buffer) - 1) {
          number_buffer[number_buffer_idx++] = expression[i];
          seen = OPERAND;
        }
        break;
    }
  }
  extract_number(number_buffer, &number_buffer_idx, &signed_num);
}

// ###########################(PARSER)################################

/*
 * Operator Precedence (Highest to Lowest)
 *
 * +------+----------------+----------------+----------------+
 * | Rank | Token          | Operators      | Associativity  |
 * +------+----------------+----------------+----------------+
 * | 1    | Parentheses    | ( )            | Highest        |
 * | 2    | Unary          | +5, -5         | Right-to-left  |
 * | 3    | Multiplicative | * , /          | Left-to-right  |
 * | 4    | Additive       | + , -          | Left-to-right  |
 * +------+----------------+----------------+----------------+
 *
 */

const int math_precedence_rank[] = {['*'] = 2, ['/'] = 2, ['+'] = 3, ['-'] = 3};

/**
 * Example:
 * ((123--34)*-54+654)
 * Lets traverse for left to right and find the operator that has
 * least precedence and then break the token array into 2,
 * repeat this recursively to construct the AST.
 */

typedef struct math_ast {
  math_token *token;
  struct math_ast *left;
  struct math_ast *right;
} math_ast;

math_ast *math_expression_ast(int lb, int rb) {
  // find the operator with least precedence.
  int least_precedence_idx = -1;
  int least_precedence = 4; // MAX than math_precedence_rank['+'] : 3
  math_token *token;

  int paren_count = 0;
  for (int idx = rb; idx >= lb; idx--) {
    if (math_tkns[idx]->type == R_PAREN) {
      paren_count++;
      continue;
    }
    if (math_tkns[idx]->type == L_PAREN) {
      paren_count--;
      continue;
    }
    if (paren_count > 0)
      continue;

    if ((math_tkns[idx]->type == OPERATOR) &&
        (math_precedence_rank[math_tkns[idx]->word[0]] < least_precedence)) {
      least_precedence = math_precedence_rank[math_tkns[idx]->word[0]];
      least_precedence_idx = idx;
      token = math_tkns[idx];
    }
  }

  if (least_precedence_idx == -1) {
    // Evaluate whole expression
    if (lb == rb) {
      // Evaluate whole expression: single operand.
      math_ast *node = (math_ast *)kmalloc(sizeof(math_ast));
      if (node == NULL)
        return NULL;

      node->token = math_tkns[lb];
      node->left = NULL;
      node->right = NULL;
      return node;
    }

    // Handle enclosing parentheses.
    if (math_tkns[lb]->type == L_PAREN && math_tkns[rb]->type == R_PAREN)
      return math_expression_ast(lb + 1, rb - 1);

    // Invalid expression or unsupported syntax.
    return NULL;
  }

  math_ast *m_ast = (math_ast *)kmalloc(sizeof(math_ast));
  if (m_ast == NULL)
    return NULL;

  m_ast->token = token;
  m_ast->left = math_expression_ast(lb, least_precedence_idx - 1);
  m_ast->right = math_expression_ast(least_precedence_idx + 1, rb);
  return m_ast;
}

math_ast *math_parser() {
  // echo ((123--34)*-54+654)
  // Stripping external parenthesis ( & )
  int left_bound = 0;
  int right_bound = math_token_idx - 1;
  if (math_tkns[left_bound]->type == L_PAREN && math_tkns[right_bound]->type == R_PAREN) {
    left_bound++;
    right_bound--;
  }
  // echo ( 123 - -34 ) * -54 + 654
  math_ast *ast = math_expression_ast(left_bound, right_bound);
  if (ast == NULL)
    return NULL;
  return ast;
}

// ###########################(EVALUATOR)################################

void trace_tree(math_ast *ast) {
  if (ast == NULL) {
    return;
  }

  trace_tree(ast->left);
  trace_tree(ast->right);
  terminal_write(ast->token->word);
  terminal_putchar('\n');
}

double math_evaluator(math_ast *ast) {
  trace_tree(ast);
  return 1.0;
}

double evaluate_expression(char *expression) {
  int length = 0;
  while (expression[length] != '\0')
    length++;
  // 1. Lexer
  math_lexer(expression, length);
  // 2. Parser
  math_ast *ast = math_parser();
  // 3. Evaluator
  double result = math_evaluator(ast);
  return result;
}
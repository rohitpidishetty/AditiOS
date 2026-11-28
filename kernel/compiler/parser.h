#ifndef PARSER_H
#define PARSER_H

#include <stddef.h>

#include "enum/token.h"
#include "enum/node.h"

/* AST structure */
typedef struct ast_node {
    ast_node_type node_type;
    size_t argc;
    char **argv;

    struct ast_node *left;
    struct ast_node *right;
} ASTnode;

/* Parser configuration */
#define MAX_PRECEDENCE 5

/* Public functions */
int get_precedence(TokenType type);

ASTnode *create_non_terminal_node(TokenType type);

ASTnode *create_terminal_node(
    Token *tokens[],
    size_t start,
    size_t end
);

ASTnode *parser(Token *tokens[], size_t token_count);

void ast_print(ASTnode *node, size_t depth);

#endif
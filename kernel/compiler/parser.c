/**
 * R: Rank
 *  |-----------|-R-|---------|
    | ;         | 1 | Lowest  |
    | &         | 1 | Lowest  |
    | &&        | 2 |         |
    | ||        | 2 |         |
    | |         | 3 |         |
    | > >> <    | 4 | Highest |
 */

#include "enum/node.c"

#define MAX_PRECEDENCE 5

#include <stdint.h>

typedef struct ast_node {
    ast_node_type node_type;
    size_t argc;
    char **argv;

    struct ast_node *left;
    struct ast_node *right;
} ASTnode;

static const int precedence[] = {[TOKEN_SEMICOLON] = 1,
                                 [TOKEN_BACKGROUND] = 1,
                                 [TOKEN_AND] = 2,
                                 [TOKEN_OR] = 2,
                                 [TOKEN_PIPE] = 3,
                                 [TOKEN_REDIRECT_OUT] = 4,
                                 [TOKEN_REDIRECT_APPEND] = 4,
                                 [TOKEN_REDIRECT_IN] = 4,
                                 [TOKEN_HEREDOC] = 4};

int get_precedence(TokenType type) { return precedence[type]; }

static size_t find_operator(Token *tokens[], size_t start, size_t end) {
    size_t operator_index = end;
    int lowest_precedence = MAX_PRECEDENCE;
    for (size_t i = end; i > start; i--) {
        TokenType type = tokens[i - 1]->type;
        int current_precedence = get_precedence(type);
        if (current_precedence > 0 && current_precedence < lowest_precedence) {
            lowest_precedence = current_precedence;
            operator_index = i - 1;
        }
    }
    return operator_index;
}

ASTnode *create_non_terminal_node(TokenType type) {

    ASTnode *node = kmalloc(sizeof(ASTnode));

    if (node == NULL)
        return NULL;

    node->argc = 0;
    node->argv = NULL;
    node->left = NULL;
    node->right = NULL;

    switch (type) {
        case TOKEN_PIPE:
            node->node_type = NODE_PIPE;
            break;

        case TOKEN_AND:
            node->node_type = NODE_AND;
            break;

        case TOKEN_OR:
            node->node_type = NODE_OR;
            break;

        case TOKEN_SEMICOLON:
            node->node_type = NODE_SEMICOLON;
            break;

        case TOKEN_BACKGROUND:
            node->node_type = NODE_BACKGROUND;
            break;

        case TOKEN_REDIRECT_OUT:
            node->node_type = NODE_REDIRECT_OUT;
            break;

        case TOKEN_REDIRECT_APPEND:
            node->node_type = NODE_REDIRECT_APPEND;
            break;

        case TOKEN_REDIRECT_IN:
            node->node_type = NODE_REDIRECT_IN;
            break;

        default:
            kfree(node);
            return NULL;
    }

    return node;
}

ASTnode *create_terminal_node(Token *tokens[], size_t start, size_t end) {
    size_t index = start;

    ASTnode *node = kmalloc(sizeof(ASTnode));

    if (node == NULL)
        return NULL;

    node->argc = (end - start);
    node->node_type = NODE_COMMAND;
    node->argv = kmalloc(sizeof(char *) * (node->argc + 1));

    if (node->argv == NULL) {
        kfree(node);
        return NULL;
    }

    node->left = NULL;
    node->right = NULL;
    size_t idx = 0;
    for (; index < end; index++) {
        node->argv[idx++] = tokens[index]->word;
    }
    node->argv[idx] = NULL;

    return node;
}

static ASTnode *parse_expression(Token *tokens[], size_t start, size_t end) {
    if (start >= end)
        return NULL;

    size_t operator_index = find_operator(tokens, start, end);

    if (operator_index == end) {
        // Single command (No Tree Required)
        return create_terminal_node(tokens, start, end);
    }

    ASTnode *node = create_non_terminal_node(tokens[operator_index]->type);

    if (node == NULL)
        return NULL;

    node->left = parse_expression(tokens, start, operator_index);
    node->right = parse_expression(tokens, operator_index + 1, end);

    if (node->left == NULL || node->right == NULL) {
        return NULL;
    }

    return node;
}

ASTnode *parser(Token *tokens[], size_t token_count) {
    // Non Terminals := |, &&, ||, ;, &, >, >>, <
    // ls -la | grep ".c" > output.txt
    if (token_count == 0)
        return NULL;

    return parse_expression(tokens, 0, token_count);
}

static void ast_print(ASTnode *node, size_t depth) {

    if (node == NULL)
        return;

    // Indentation
    for (size_t i = 0; i < depth; i++)
        terminal_write("    ");

    switch (node->node_type) {

        case NODE_PIPE:
            terminal_write("PIPE\n");
            break;

        case NODE_AND:
            terminal_write("AND\n");
            break;

        case NODE_OR:
            terminal_write("OR\n");
            break;

        case NODE_SEMICOLON:
            terminal_write("SEMICOLON\n");
            break;

        case NODE_BACKGROUND:
            terminal_write("BACKGROUND\n");
            break;

        case NODE_REDIRECT_OUT:
            terminal_write("REDIRECT_OUT\n");
            break;

        case NODE_REDIRECT_APPEND:
            terminal_write("REDIRECT_APPEND\n");
            break;

        case NODE_REDIRECT_IN:
            terminal_write("REDIRECT_IN\n");
            break;

        case NODE_COMMAND:
            terminal_write("COMMAND\n");

            for (size_t i = 0; i < node->argc; i++) {

                for (size_t j = 0; j <= depth; j++)
                    terminal_write("    ");

                terminal_write(node->argv[i]);
                terminal_putchar('\n');
            }

            break;
    }

    ast_print(node->left, depth + 1);
    ast_print(node->right, depth + 1);
}
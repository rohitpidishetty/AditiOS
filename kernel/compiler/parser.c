typedef struct ast_node {

    size_t argc;
    char **argv;

    struct ast_node *left;
    struct ast_node *right;
} ASTnode;

void parser(Token *tokens[], size_t token_count) {
    // Non Terminals := |, &&, ||, ;, &, >, >>, <
    for (size_t i = 0; i < token_count; i++) {
        terminal_putchar((i + '0'));
        terminal_putchar(' ');
        terminal_write(token_map[tokens[i]->type]);
        terminal_putchar(' ');
        terminal_write(tokens[i]->word);
        terminal_putchar('\n');
    }
}
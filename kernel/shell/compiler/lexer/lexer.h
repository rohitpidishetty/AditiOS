#ifndef LEXER_H
#define LEXER_H
#include <stddef.h>
#include "../enums/cmd_token.h"
int lexer(const char *command, cmd_token *token[], size_t *count);


void add_token(
    cmd_tk type,
    const char *word,
    size_t len,
    cmd_token *tokens[],
    size_t *token_count
);


#endif 
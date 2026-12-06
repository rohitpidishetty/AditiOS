#ifndef LEXER_H
#define LEXER_H

#include <stddef.h>

#include "enum/token.h"

#ifndef EOW
#define EOW '\0'
#endif

#ifndef MAX_TOKENS
#define MAX_TOKENS 1000
#endif

void add_token(
    TokenType type,
    const char *word,
    size_t len,
    Token *tokens[],
    size_t *token_count
);

size_t lexer(
    Token *token[],
    const char *command,
    size_t *token_count
);

#endif
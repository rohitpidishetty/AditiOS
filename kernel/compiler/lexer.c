#ifndef EOW
#define EOW '\0'
#endif

#ifndef MAX_TOKENS
#define MAX_TOKENS 1000
#endif

static const char *token_map[] = {[TOKEN_WORD] = "TOKEN_WORD",
                                  [TOKEN_STRING] = "TOKEN_STRING",
                                  [TOKEN_PIPE] = "TOKEN_PIPE",
                                  [TOKEN_AND] = "TOKEN_AND",
                                  [TOKEN_OR] = "TOKEN_OR",
                                  [TOKEN_BACKGROUND] = "TOKEN_BACKGROUND",
                                  [TOKEN_SEMICOLON] = "TOKEN_SEMICOLON",
                                  [TOKEN_DOUBLE_SEMICOLON] = "TOKEN_DOUBLE_SEMICOLON",
                                  [TOKEN_REDIRECT_IN] = "TOKEN_REDIRECT_IN",
                                  [TOKEN_REDIRECT_OUT] = "TOKEN_REDIRECT_OUT",
                                  [TOKEN_REDIRECT_APPEND] = "TOKEN_REDIRECT_APPEND",
                                  [TOKEN_HEREDOC] = "TOKEN_HEREDOC",
                                  [TOKEN_HEREDOC_STRIP] = "TOKEN_HEREDOC_STRIP",
                                  [TOKEN_REDIRECT_DUP_IN] = "TOKEN_REDIRECT_DUP_IN",
                                  [TOKEN_REDIRECT_DUP_OUT] = "TOKEN_REDIRECT_DUP_OUT",
                                  [TOKEN_REDIRECT_READ_WRITE] = "TOKEN_REDIRECT_READ_WRITE",
                                  [TOKEN_REDIRECT_CLOBBER] = "TOKEN_REDIRECT_CLOBBER",
                                  [TOKEN_LEFT_PAREN] = "TOKEN_LEFT_PAREN",
                                  [TOKEN_RIGHT_PAREN] = "TOKEN_RIGHT_PAREN",
                                  [TOKEN_IO_NUMBER] = "TOKEN_IO_NUMBER",
                                  [TOKEN_NEWLINE] = "TOKEN_NEWLINE",
                                  [TOKEN_EOF] = "TOKEN_EOF",
                                  [TOKEN_ERROR] = "TOKEN_ERROR"};

void add_token(TokenType type, const char *word, size_t len, Token *tokens[], size_t *token_count) {
    if (*token_count >= MAX_TOKENS)
        return;

    Token *tkn = kmalloc(sizeof(Token));

    if (tkn == NULL)
        return;

    tkn->word = kmalloc(len + 1);

    if (tkn->word == NULL) {
        kfree(tkn);
        return;
    }

    for (size_t i = 0; i < len; i++) {
        tkn->word[i] = word[i];
    }

    tkn->word[len] = '\0';
    tkn->type = type;

    tokens[(*token_count)++] = tkn;
}

size_t lexer(Token *token[], const char *command, size_t *token_count) {
    char buffer[128];
    int buffer_size = sizeof(buffer) - 1;
    int idx = 0;

    while (*command) {
        switch (*command) {
            case ' ':
            case '\t':
            case '\n':

                if (idx > 0) {
                    add_token(TOKEN_WORD, buffer, idx, token, token_count);

                    buffer[0] = '\0';
                    idx = 0;
                }

                break;

            case '|':
                if ((*(command + 1)) == '|') {
                    add_token(TOKEN_OR, "||", 2, token, token_count);
                    command += 2;
                    continue;
                }
                add_token(TOKEN_PIPE, "|", 1, token, token_count);
                break;

            case '>':
                if ((*(command + 1)) == '>') {
                    add_token(TOKEN_REDIRECT_APPEND, ">>", 2, token, token_count);
                    command += 2;
                    continue;
                }
                add_token(TOKEN_REDIRECT_OUT, ">", 1, token, token_count);
                break;

            case '<':
                if ((*(command + 1)) == '<') {
                    add_token(TOKEN_HEREDOC, "<<", 2, token, token_count);
                    command += 2;
                    continue;
                }
                add_token(TOKEN_REDIRECT_IN, "<", 1, token, token_count);
                break;

            case '&':
                if ((*(command + 1)) == '&') {
                    add_token(TOKEN_AND, "&&", 2, token, token_count);
                    command += 2;
                    continue;
                }
                add_token(TOKEN_BACKGROUND, "&", 1, token, token_count);
                break;

            case ';':
                add_token(TOKEN_SEMICOLON, ";", 1, token, token_count);
                break;

            case '"': {

                command++;
                size_t BUFFER_SIZE = 256;
                size_t start = 0;
                char quote_buffer[BUFFER_SIZE];

                while (*command && *command != '"') {

                    if (*command == '\\' && command[1] != '\0') {
                        command++;
                    }

                    if (start >= BUFFER_SIZE - 1)
                        return -1;

                    quote_buffer[start++] = *command;
                    command++;
                }

                if (*command != '"') {
                    terminal_write("Syntax Error: Unclosed double quote\n");
                    return -1;
                }

                quote_buffer[start] = '\0';

                add_token(TOKEN_STRING, quote_buffer, start, token, token_count);

                command++;
                continue;
            }

            case '\'': {

                command++;
                size_t BUFFER_SIZE = 256;
                size_t start = 0;
                char quote_buffer[BUFFER_SIZE];

                while (*command && *command != '\'') {

                    if (start >= BUFFER_SIZE - 1)
                        return -1;

                    quote_buffer[start++] = *command;
                    command++;
                }

                if (*command != '\'') {
                    terminal_write("Syntax Error: Unclosed single quote\n");
                    return -1;
                }

                quote_buffer[start] = '\0';

                add_token(TOKEN_STRING, quote_buffer, start, token, token_count);

                command++;
                continue;
            }

            case '\\': {

                command++;

                if (*command == '\0') {
                    terminal_write("Syntax Error: Trailing escape character\n");
                    return -1;
                }

                if (idx >= buffer_size - 1)
                    return -1;

                buffer[idx++] = *command;
                command++;

                continue;
            }

            case '#': {

                if (idx == 0) {

                    while (*command && *command != '\n')
                        command++;

                    continue;
                }

                // # is part of the current word
                buffer[idx++] = *command;
                break;
            }

            default:
                // Accumulate word characters into buffer
                if (idx >= buffer_size) {
                    terminal_write("Buff overflow");
                    return -1;
                }
                buffer[idx++] = (*command);
                break;
        }

        command++;
    }

    if (idx > 0) {

        add_token(TOKEN_WORD, buffer, idx, token, token_count);
    }
    buffer[0] = EOW; // Flush buffer
    idx = 0;         // Reset index
    return 0;
}

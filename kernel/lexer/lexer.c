#ifndef EOW
#define EOW '\0'
#endif

#ifndef MAX_TOKENS
#define MAX_TOKENS 1000
#endif

size_t token_count = 0;

static void add_token(TokenType type, const char *word, size_t len, Token *tokens[]) {

    if (token_count >= MAX_TOKENS)
        return;

    Token *tkn = (Token *)kmalloc(sizeof(Token));

    if (tkn == NULL)
        return;

    tkn->word = (char *)kmalloc(len + 1);

    if (tkn->word == NULL) {
        kfree(tkn);
        return;
    }

    for (size_t i = 0; i < len; i++) {
        tkn->word[i] = word[i];
    }

    tkn->word[len] = '\0';
    tkn->type = type;

    tokens[token_count++] = tkn;
}

static void lexer(Token *token[], const char *command) {
    char buffer[128];
    int buffer_size = sizeof(buffer) - 1;
    int idx = 0;

    while (*command) {
        switch (*command) {
            case ' ':
            case '\t':
            case '\n':

                if (idx > 0) {
                    add_token(TOKEN_WORD, buffer, idx, token);

                    buffer[0] = '\0';
                    idx = 0;
                }

                break;

            case '|':
                if ((*(command + 1)) == '|') {
                    add_token(TOKEN_OR, "||", 2, token);
                    command += 2;
                    continue;
                }
                add_token(TOKEN_PIPE, "|", 1, token);
                break;

            case '>':
                if ((*(command + 1)) == '>') {
                    add_token(TOKEN_REDIRECT_APPEND, ">>", 2, token);
                    command += 2;
                    continue;
                }
                add_token(TOKEN_REDIRECT_OUT, ">", 1, token);
                break;

            case '<':
                if ((*(command + 1)) == '<') {
                    add_token(TOKEN_HEREDOC, "<<", 2, token);
                    command += 2;
                    continue;
                }
                add_token(TOKEN_REDIRECT_IN, "<", 1, token);
                break;

            case '&':
                if ((*(command + 1)) == '&') {
                    add_token(TOKEN_AND, "&&", 2, token);
                    command += 2;
                    continue;
                }
                add_token(TOKEN_BACKGROUND, "&", 1, token);
                break;

            case ';':
                add_token(TOKEN_SEMICOLON, ";", 1, token);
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
                        return;

                    quote_buffer[start++] = *command;
                    command++;
                }

                if (*command != '"') {
                    terminal_write("Syntax Error: Unclosed double quote\n");
                    return;
                }

                quote_buffer[start] = '\0';

                add_token(TOKEN_STRING, quote_buffer, start, token);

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
                        return;

                    quote_buffer[start++] = *command;
                    command++;
                }

                if (*command != '\'') {
                    terminal_write("Syntax Error: Unclosed single quote\n");
                    return;
                }

                quote_buffer[start] = '\0';

                add_token(TOKEN_STRING, quote_buffer, start, token);

                command++;
                continue;
            }

            case '\\': {

                command++;

                if (*command == '\0') {
                    terminal_write("Syntax Error: Trailing escape character\n");
                    return;
                }

                if (idx >= buffer_size - 1)
                    return;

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
                    return;
                }
                buffer[idx++] = (*command);
                break;
        }

        command++;
    }

    add_token(TOKEN_WORD, buffer, idx, token);

    buffer[0] = EOW; // Flush buffer
    idx = 0;         // Reset index
}

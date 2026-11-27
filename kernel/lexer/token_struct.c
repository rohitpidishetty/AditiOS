typedef enum {
    TOKEN_WORD,                // ls, grep, -l, file.txt
    TOKEN_STRING,              // "Hello, world"
    TOKEN_PIPE,                // |
    TOKEN_AND,                 // &&
    TOKEN_OR,                  // ||
    TOKEN_BACKGROUND,          // &
    TOKEN_SEMICOLON,           // ;
    TOKEN_DOUBLE_SEMICOLON,    // ;;
    TOKEN_REDIRECT_IN,         // <
    TOKEN_REDIRECT_OUT,        // >
    TOKEN_REDIRECT_APPEND,     // >>
    TOKEN_HEREDOC,             // <<
    TOKEN_HEREDOC_STRIP,       // <<-
    TOKEN_REDIRECT_DUP_IN,     // <&
    TOKEN_REDIRECT_DUP_OUT,    // >&
    TOKEN_REDIRECT_READ_WRITE, // <>
    TOKEN_REDIRECT_CLOBBER,    // >|
    TOKEN_LEFT_PAREN,          // (
    TOKEN_RIGHT_PAREN,         // )
    TOKEN_IO_NUMBER,           // 2 in 2>error.txt
    TOKEN_NEWLINE,             // \n
    TOKEN_EOF,                 // End of input
    TOKEN_ERROR

} TokenType;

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

typedef struct {
    TokenType type;
    char *word;
} Token;

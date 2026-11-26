typedef enum
{
  TOKEN_WORD, // ls, grep, -l, file.txt

  // Control operators
  TOKEN_PIPE,             // |
  TOKEN_AND,              // &&
  TOKEN_OR,               // ||
  TOKEN_BACKGROUND,       // &
  TOKEN_SEMICOLON,        // ;
  TOKEN_DOUBLE_SEMICOLON, // ;;

  // Redirection operators
  TOKEN_REDIRECT_IN,         // <
  TOKEN_REDIRECT_OUT,        // >
  TOKEN_REDIRECT_APPEND,     // >>
  TOKEN_HEREDOC,             // <<
  TOKEN_HEREDOC_STRIP,       // <<-
  TOKEN_REDIRECT_DUP_IN,     // <&
  TOKEN_REDIRECT_DUP_OUT,    // >&
  TOKEN_REDIRECT_READ_WRITE, // <>
  TOKEN_REDIRECT_CLOBBER,    // >|

  // Grouping
  TOKEN_LEFT_PAREN,  // (
  TOKEN_RIGHT_PAREN, // )

  // Special tokens
  TOKEN_IO_NUMBER, // 2 in 2>error.txt
  TOKEN_NEWLINE,   // \n
  TOKEN_EOF,       // End of input
  TOKEN_ERROR

} TokenType;


typedef struct
{
  TokenType type;
  char *word;
} Token;

#ifndef CMD_TOKEN_H
#define CMD_TOKEN_H

#define MAX_TOKENS 1024

// Non Terminals (NT) := |, &&, ||, ;, &, >, >>, <
typedef enum  {
  TOKEN_WORD,                // ls, grep, -l, file.txt
  TOKEN_STRING,              // "Hello, world"
  TOKEN_PIPE,                // |     (NT)
  TOKEN_AND,                 // &&    (NT)
  TOKEN_OR,                  // ||    (NT)
  TOKEN_BACKGROUND,          // &     (NT)
  TOKEN_SEMICOLON,           // ;     (NT)
  TOKEN_DOUBLE_SEMICOLON,    // ;;
  TOKEN_REDIRECT_IN,         // <     (NT)
  TOKEN_REDIRECT_OUT,        // >     (NT)
  TOKEN_REDIRECT_APPEND,     // >>    (NT)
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
  TOKEN_ERROR,
  TOKEN_LPAREN,              // (
  TOKEN_RPAREN               // )
} cmd_token_type;

typedef cmd_token_type cmd_tk;

typedef struct cmd_token {
  cmd_tk type;
  char *word;
} cmd_token;

#endif
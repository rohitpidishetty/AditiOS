#ifndef NODE_H
#define NODE_H


typedef enum {
  NODE_PIPE,            // |
  NODE_AND,             // &&
  NODE_OR,              // ||
  NODE_SEMICOLON,       // ;
  NODE_BACKGROUND,      // &
  NODE_REDIRECT_OUT,    // >
  NODE_REDIRECT_APPEND, // >>
  NODE_REDIRECT_IN,     // <
  NODE_COMMAND

} ast_node_type;


#endif
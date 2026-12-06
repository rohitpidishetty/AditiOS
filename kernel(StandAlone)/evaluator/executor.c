#include "executor.h"
#include "command.h"

void executor(ASTnode *ast) {
  if (ast == NULL)
    return;

  switch (ast->node_type) {
    case NODE_COMMAND:
      execute_command(ast->argc, ast->argv);
      break;

    case NODE_PIPE:
      break;

    case NODE_AND:
      break;

    case NODE_OR:
      break;

    case NODE_SEMICOLON:
      break;

    case NODE_BACKGROUND:
      break;

    case NODE_REDIRECT_OUT:
      break;

    case NODE_REDIRECT_APPEND:
      break;

    case NODE_REDIRECT_IN:
      break;

    default:
      break;
  }

  executor(ast->left);
  executor(ast->right);
}
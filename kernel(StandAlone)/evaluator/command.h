#ifndef COMMAND_H
#define COMMAND_H

#include <stddef.h>

typedef int (*delegate_command_handler)(size_t argc, char **argv);

typedef struct {
    const char *name;
    delegate_command_handler handler;
} Command;

void execute_command(size_t argc, char **argv);

#endif
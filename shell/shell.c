#include "shell.h"
#include "../user/lib/syscall.h"

void print_prompt(void) {
    sys_write("root@AditiOS:~$ ");
}

void shell_start(void) {
    while (1) {
        print_prompt();

        char c = sys_readchar();

        if (c == '\n') {
            sys_write("\n");
        } else {
            char output[2] = {c, '\0'};
            sys_write(output);
        }
    }
}
#include "process.h"

#include "../syscall/sys_write.h"

int process_execute(const char *program) {
    if (program == 0)
        return -1;

    sys_write_handler(program);

    // TODO:
    // 1. Find the executable.
    // 2. Load its ELF file.
    // 3. Allocate memory for the process.
    // 4. Create its user stack.
    // 5. Set up CPU state for Ring 3.
    // 6. Transfer execution to the program.

    return 0;
}
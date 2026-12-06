/*
 * AditiOS v0.1.0
 * Kernel Entry Point
 */

#include <stddef.h>
#include <stdint.h>

#include "drivers/terminal/terminal.h"
#include "process/process.h"

void aditi_kernel(void) {
    terminal_clear();
    terminal_write("\n");
    terminal_write("  Welcome to AditiOS (v0.1.0)\n");
    terminal_write("\n");

    // TODO:
    // 1. Initialize GDT.
    // 2. Initialize IDT.
    // 3. Initialize TSS.
    // 4. Initialize memory management.
    // 5. Initialize process management.
    // 6. Initialize system calls.
    // 7. Load and execute the shell in Ring 3.

    process_execute("/bin/shell");

    while (1) {
        __asm__ volatile("hlt");
    }
}

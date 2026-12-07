/*
 * AditiOS v0.1.0
 * Kernel Entry Point
 */

#include <stddef.h>
#include <stdint.h>

#include "drivers/terminal/terminal.h"
#include "process/process.h"

#include "drivers/keyboard/keyboard.h"

#include "arch/i386/gdt/gdt.h"
#include "arch/i386/idt/idt.h"

#include "interrupts/pic/pic.h"
#include "shell/shell.h"

void aditi_kernel(void) {
  terminal_clear();
  terminal_write("\n");
  terminal_write("  Welcome to AditiOS (v0.1.0)\n");
  terminal_write("\n");

  gdt_init();

  keyboard_init();

  idt_init();

  pic_init();

  // Enable keyboard IRQ1
  pic_clear_mask(1);

  // Enable CPU interrupts
  __asm__ volatile("sti");

  // Start interactive shell

  shell_start();

  while (1) {
    __asm__ volatile("hlt");
  }
}

[BITS 32]

section .text

global _start
extern shell_start

_start:
    call shell_start

.hang:
    jmp .hang
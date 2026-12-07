section .text

global keyboard_interrupt_stub
extern keyboard_interrupt_handler

keyboard_interrupt_stub:

    pusha

    cld
    call keyboard_interrupt_handler

    ; Send EOI to master PIC
    mov al, 0x20
    out 0x20, al

    popa
    iretd

section .note.GNU-stack noalloc noexec nowrite progbits
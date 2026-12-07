[BITS 32]

section .text

global syscall_entry
extern syscall_dispatcher

syscall_entry:

    cld

    push ds
    push es
    push fs
    push gs

    pushad

    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    mov ebp, esp

    ; syscall_dispatcher(number, arg1, arg2, arg3)

    push dword [ebp + 20]  ; arg3: EDX
    push dword [ebp + 24]  ; arg2: ECX
    push dword [ebp + 16]  ; arg1: EBX
    push dword [ebp + 28]  ; number: EAX

    call syscall_dispatcher

    ; Remove C function arguments
    add esp, 16

    ; Save return value in the original EAX slot
    mov [ebp + 28], eax

    popad

    pop gs
    pop fs
    pop es
    pop ds

    ; Return to interrupted code (Ring 3)
    iretd

section .note.GNU-stack noalloc noexec nowrite progbits
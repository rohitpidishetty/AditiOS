[BITS 32]

section .text

global syscall_entry
extern syscall_dispatcher

syscall_entry:

    ; Clear direction flag
    cld

    ; Save segment registers
    push ds
    push es
    push fs
    push gs

    ; Save general-purpose registers
    pushad

    ; Switch to kernel data segments
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    ; Preserve pointer to saved register state
    mov ebp, esp

    ; syscall_dispatcher(number, arg1, arg2, arg3)
    ; C calling convention: arguments pushed right to left

    push dword [ebp + 20]  ; arg3: EDX
    push dword [ebp + 24]  ; arg2: ECX
    push dword [ebp + 16]  ; arg1: EBX
    push dword [ebp + 28]  ; number: EAX

    call syscall_dispatcher

    ; Remove C function arguments
    add esp, 16

    ; Save return value in the original EAX slot
    mov [ebp + 28], eax

    ; Restore registers
    popad

    ; Restore segment registers
    pop gs
    pop fs
    pop es
    pop ds

    ; Return to interrupted code (Ring 3)
    iretd
#include "syscall.h"

#define SYS_WRITE    1
#define SYS_READCHAR 2

void sys_write(const char *message) {
    __asm__ volatile (
        "int $0x80"
        :
        : "a"(SYS_WRITE),
          "b"(message)
        : "memory", "cc"
    );
}

char sys_readchar(void) {
    int result;

    __asm__ volatile (
        "int $0x80"
        : "=a"(result)
        : "a"(SYS_READCHAR)
        : "memory", "cc"
    );

    return (char)result;
}
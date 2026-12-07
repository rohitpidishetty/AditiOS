#ifndef ADITI_SYSCALL_H
#define ADITI_SYSCALL_H

#include <stdint.h>

#define SYS_WRITE    1
#define SYS_READCHAR 2


void syscall_init(void);

uint32_t syscall_dispatcher(
    uint32_t syscall_number,
    uint32_t arg1,
    uint32_t arg2,
    uint32_t arg3
);


void sys_write(const char *string);
char sys_readchar(void);

#endif
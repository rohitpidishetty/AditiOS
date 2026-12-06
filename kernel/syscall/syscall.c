#include "syscall.h"
#include "sys_write.h"
#include "sys_readchar.h"

uint32_t syscall_dispatcher(
    uint32_t syscall_number,
    uint32_t arg1,
    uint32_t arg2,
    uint32_t arg3
) {
    (void)arg3;

    switch (syscall_number) {

        case SYS_WRITE:
            sys_write_handler((const char *)arg1);
            return 0;

        case SYS_READCHAR:
            return (uint32_t)(unsigned char)sys_readchar_handler();

        default:
            return (uint32_t)-1;
    }
}
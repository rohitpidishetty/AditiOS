#include "syscall.h"
#include "sys_readchar.h"
#include "sys_write.h"

uint32_t syscall_dispatcher(uint32_t syscall_number, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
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

void sys_write_colorfully(const char *string, int desc) { write_cc(string, desc); }

void sys_write(const char *string) { syscall_dispatcher(SYS_WRITE, (uint32_t)string, 0, 0); }

char sys_readchar(void) { return (char)syscall_dispatcher(SYS_READCHAR, 0, 0, 0); }
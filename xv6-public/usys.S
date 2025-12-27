#include "syscall.h"
#include "traps.h"

#define SYSCALL(name) \
  .globl name; \
  name: \
    movl $SYS_ ## name, %eax; \
    int $T_SYSCALL; \
    ret

SYSCALL(fork)
SYSCALL(exit)
SYSCALL(wait)
SYSCALL(pipe)
SYSCALL(read)
SYSCALL(write)
SYSCALL(close)
SYSCALL(kill)
SYSCALL(exec)
SYSCALL(open)
SYSCALL(mknod)
SYSCALL(unlink)
SYSCALL(fstat)
SYSCALL(link)
SYSCALL(mkdir)
SYSCALL(chdir)
SYSCALL(dup)
SYSCALL(getpid)
SYSCALL(sbrk)
SYSCALL(sleep)
SYSCALL(uptime)
SYSCALL(copy_file)
SYSCALL(grep_syscall)
SYSCALL(set_priority_syscall)
SYSCALL(show_process_family)
SYSCALL(start_throughput_measurement)
SYSCALL(stop_throughput_measurement)
SYSCALL(print_process_info) 
SYSCALL(set_affinity)
SYSCALL(plock_acquire)
SYSCALL(plock_release)
SYSCALL(lock_test_acquire)
SYSCALL(lock_test_release)
SYSCALL(rw_test_read_acquire)
SYSCALL(rw_test_read_release)
SYSCALL(rw_test_write_acquire)
SYSCALL(rw_test_write_release)
.globl arithmeticsyscall
arithmeticsyscall:
  pushl %ebx
  movl 8(%esp), %ebx
  movl 12(%esp), %ecx
  movl $SYS_arithmeticsyscall, %eax
  int $T_SYSCALL
  popl %ebx
  ret 
  SYSCALL(getlockstat)

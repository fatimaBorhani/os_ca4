#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "spinlock.h"
#include "plock.h"
#include "sleeplock.h"


int
sys_start_throughput_measurement(void)
{

  return start_throughput_measurement();
}


int
sys_stop_throughput_measurement(void)
{

  return stop_throughput_measurement();
}

int
sys_print_process_info(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
    

  return print_process_info(pid);
}
int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;  // not reached
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}


int
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

int sys_grep_syscall(void)
{
    char *keyword;
    char *filename;
    char *user_buffer;
    int buffer_size;

    char *line_buf;
    struct inode *ip;
    int offset = 0;
    int line_pos = 0;
    int found = 0;
    int n;
    char c;

    if (argstr(0, &keyword) < 0 ||
        argstr(1, &filename) < 0 ||
        argint(3, &buffer_size) < 0 ||
        argptr(2, &user_buffer, buffer_size) < 0)
    {
        return -1;
    }

    if ((line_buf = kalloc()) == 0)
    {
        return -1;
    }

    begin_op();

    if ((ip = namei(filename)) == 0)
    {
        end_op();
        kfree(line_buf);
        return -1;
    }
    ilock(ip);

    while ((n = readi(ip, &c, offset, 1)) == 1)
    {
        offset++;

        if (c == '\n')
        {
            line_buf[line_pos] = '\0';
            if (k_strstr(line_buf, keyword))
            {
                found = 1;
                break;
            }
            line_pos = 0;
        }
        else
        {
            if (line_pos < PGSIZE - 1)
            {
                line_buf[line_pos++] = c;
            }
        }
    }

    if (!found && line_pos > 0)
    {
        line_buf[line_pos] = '\0';
        if (k_strstr(line_buf, keyword))
        {
            found = 1;
        }
    }

    iunlockput(ip);
    end_op();

    if (found)
    {
        int len_to_copy = line_pos;
        if (len_to_copy >= buffer_size)
        {
            len_to_copy = buffer_size - 1;
        }

        if (copyout(myproc()->pgdir, user_buffer, line_buf, len_to_copy) < 0)
        {
            kfree(line_buf);
            return -1;
        }
        
        char null_term = '\0';
        if (copyout(myproc()->pgdir, user_buffer + len_to_copy, &null_term, 1) < 0)
        {
            kfree(line_buf);
            return -1;
        }

        kfree(line_buf);
        return len_to_copy;
    }

    kfree(line_buf);
    return -1;
}

int sys_set_priority_syscall(void)
{
    int pid;
    int priority;

    if (argint(0, &pid) < 0)
        return -1;
    if (argint(1, &priority) < 0)
        return -1;

    return setpriority(pid, priority);
}







int
sys_arithmeticsyscall(void)
{
  struct proc *curproc = myproc();
  int a, b, result;
  a = curproc->tf->ebx;
  b = curproc->tf->ecx;
  result = (a + b) * (a - b);
  cprintf("Calc: (%d+%d)*(%d-%d)=%d\n", a, b, a, b, result);
  return result;
}



int
sys_show_process_family(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;

  return dump_process_family(pid);
}
int
sys_set_affinity(void)
{
  int pid, cpu_id;

  if(argint(0, &pid) < 0 || argint(1, &cpu_id) < 0)
    return -1;

  
  return set_cpu_affinity(pid, cpu_id);
}

extern struct spinlock tickslock; 

int
sys_getlockstat(void)
{
  uint64 *score_ptr;
 
  if(argptr(0, (void*)&score_ptr, NCPU * sizeof(uint64)) < 0)
    return -1;
  for(int i = 0; i < NCPU; i++) {
        if(tickslock.acq_count[i] > 0) {
      score_ptr[i] = tickslock.total_spins[i] / tickslock.acq_count[i];
    } else {
      score_ptr[i] = 0;
    }
  }
  return 0;
}

extern struct plock global_plock;

int sys_plock_acquire(void)
{
    int priority;
    if (argint(0, &priority) < 0)
        return -1;

    plock_acquire(&global_plock, priority);
    return 0;
}

int sys_plock_release(void)
{
    plock_release(&global_plock);
    return 0;
}

struct sleeplock tlock;
int tlock_init_done = 0;

struct rwlock test_rw;
int rw_init_done = 0;

int
sys_lock_test_acquire(void)
{
  if(!tlock_init_done){
    initsleeplock(&tlock, "test lock");
    tlock_init_done = 1;
  }
  acquiresleep(&tlock);
  return 0;
}

int
sys_lock_test_release(void)
{
  if(!tlock_init_done) return -1;
  releasesleep(&tlock);
  return 0;
}



// سیستم‌کال برای خواندن (Reader)
int sys_rw_test_read_acquire(void) {
  if(!rw_init_done){
    initrwlock(&test_rw, "test rw");
    rw_init_done = 1;
  }
  acquire_read(&test_rw);
  return 0;
}

int sys_rw_test_read_release(void) {
  release_read(&test_rw);
  return 0;
}


int sys_rw_test_write_acquire(void) {
  if(!rw_init_done){
    initrwlock(&test_rw, "test rw");
    rw_init_done = 1;
  }
  acquire_write(&test_rw);
  return 0;
}

int sys_rw_test_write_release(void) {
  release_write(&test_rw);
  return 0;
}
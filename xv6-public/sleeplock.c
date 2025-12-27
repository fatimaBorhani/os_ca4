// Sleeping locks

#include "types.h"
#include "defs.h"
#include "param.h"
#include "x86.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "spinlock.h"
#include "sleeplock.h"

void
initsleeplock(struct sleeplock *lk, char *name)
{
  initlock(&lk->lk, "sleep lock");
  lk->name = name;
  lk->locked = 0;
  lk->pid = 0;
}

void
acquiresleep(struct sleeplock *lk)
{
  acquire(&lk->lk);
  while (lk->locked) {
    sleep(lk, &lk->lk);
  }
  lk->locked = 1;
  lk->pid = myproc()->pid;
  release(&lk->lk);
}

void
releasesleep(struct sleeplock *lk)
{
  acquire(&lk->lk);
  if(lk-> locked && lk->pid != myproc()->pid)
  {
    cprintf("Error: Process %d tried to release lock owned by %d. Access Denied!\n", 
           myproc()->pid, lk->pid);
    release(&lk->lk);
    return;
  }
  lk->locked = 0;
  lk->pid = 0;
  wakeup(lk);
  release(&lk->lk);
}

int
holdingsleep(struct sleeplock *lk)
{
  int r;
  
  acquire(&lk->lk);
  r = lk->locked && (lk->pid == myproc()->pid);
  release(&lk->lk);
  return r;
}




void
initrwlock(struct rwlock *rw, char *name)
{
  initlock(&rw->lk, "rw_spinlock");
  initsleeplock(&rw->sleep_lk, name);
  rw->readers = 0;
  rw->name = name;
}

void
acquire_read(struct rwlock *rw)
{
  acquire(&rw->lk);
  rw->readers++;
  if (rw->readers == 1) {
    release(&rw->lk);
    acquiresleep(&rw->sleep_lk);
  } else {
    release(&rw->lk);
  }
}

void
release_read(struct rwlock *rw)
{
  acquire(&rw->lk);
  if (rw->readers <= 0) {
    release(&rw->lk);
    return;
  }
  rw->readers--;
  if (rw->readers == 0) {
    release(&rw->lk);
    releasesleep(&rw->sleep_lk);
  } else {
    release(&rw->lk);
  }
}

void
acquire_write(struct rwlock *rw)
{
  acquiresleep(&rw->sleep_lk);
}

void
release_write(struct rwlock *rw)
{
  if(rw->sleep_lk.pid != myproc()->pid){
    cprintf("Error: Process %d is not the writer owner!\n", myproc()->pid);
    return;
  }
  releasesleep(&rw->sleep_lk);
}
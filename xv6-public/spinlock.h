#ifndef SPINLOCK_H
#define SPINLOCK_H

#include "types.h"
struct spinlock {
  uint locked;       
  char *name;        
  struct cpu *cpu;   
  uint pcs[10];      
  uint acq_count[NCPU];    
  uint total_spins[NCPU];  
};

#endif
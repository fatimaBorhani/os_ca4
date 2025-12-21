#include "types.h"
#include "stat.h"
#include "user.h"


void heavy_work(int id) {
  int i, j;
  volatile double x = 0; 
  

  for (i = 0; i < 1000; i++) {
      for (j = 0; j < 10000; j++) {
         x += i * 0.01; 
      }
  }
}

int main(int argc, char *argv[]) {
  int n_proc = 3; 
  int i;
  int pid;

  printf(1, "\nStarting Round Robin Test with %d processes...\n", n_proc);
  printf(1, "Check your kernel console for 'Core(E)...' logs!\n\n");

  for(i = 0; i < n_proc; i++) {
    pid = fork();
    if(pid < 0) {
      printf(1, "Fork failed\n");
      exit();
    }
    
    if(pid == 0) {
     
      heavy_work(i);
      printf(1, "Child %d (PID: %d) finished.\n", i, getpid());
      exit();
    }
  }

  for(i = 0; i < n_proc; i++) {
    wait();
  }

  printf(1, "\nRound Robin Test Completed.\n");
  exit();
}
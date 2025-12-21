#include "types.h"
#include "stat.h"
#include "user.h"

void heavy_computation(int pid, int loop_count, char *name) {
    int i;
    volatile int x = 0;
    
    printf(1, "Process %s (PID %d) STARTED.\n", name, pid);
    
    for (i = 0; i < loop_count; i++) {
        x = x + 1;
    }
    
    printf(1, "Process %s (PID %d) FINISHED.\n", name, pid);
}

int main(int argc, char *argv[]) {
    int pid;

    printf(1, "--- Starting FCFS Test on Core 1 ---\n");

    // --- Process A (Long) ---
    pid = fork();
    if (pid == 0) {
        set_affinity(getpid(), 1); // Bind to P-Core
        heavy_computation(getpid(), 400000000, "A (Long)");
        exit();
    }
    set_affinity(pid, 1); 

    // --- Process B (Short) ---
    pid = fork();
    if (pid == 0) {
        set_affinity(getpid(), 1); // Bind to P-Core
        heavy_computation(getpid(), 50000000, "B (Short)");
        exit();
    }
    set_affinity(pid, 1);

    // --- Process C (Medium) ---
    pid = fork();
    if (pid == 0) {
        set_affinity(getpid(), 1); // Bind to P-Core
        heavy_computation(getpid(), 100000000, "C (Medium)");
        exit();
    }
    set_affinity(pid, 1);

    // [مهم] حلقه انتظار برای تمام شدن همه فرزندان
    // تا زمانی که wait مقدار -1 برنگردانده (یعنی هنوز بچه‌ای هست)، صبر کن
    while(wait() != -1);

    printf(1, "--- FCFS Test Completed (All Children Done) ---\n");
    exit();
}
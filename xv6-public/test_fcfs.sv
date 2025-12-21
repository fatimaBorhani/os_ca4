#include "types.h"
#include "stat.h"
#include "user.h"

#define NUM_CHILDREN 4 
#define LONG_WORKLOAD 800000000 // بار سنگین
#define SHORT_WORKLOAD 100000000 // بار سبک

void perform_work(int id, int loop_count) {
    volatile long long i;
    int k;
    
    printf(1, "[User] Child %d (PID: %d) Started. Workload: %s\n", id, getpid(), 
           loop_count == LONG_WORKLOAD ? "LONG" : "SHORT");

    for (k = 0; k < 1; k++) {
        for (i = 0; i < loop_count; i++) {
            // مشغول نگه داشتن CPU
        }
    }
    
    printf(1, "[User] Child %d (PID: %d) Finished.\n", id, getpid());
    exit();
}

int main(int argc, char *argv[]) {
    int i;
    int pid;

    printf(1, "--- Starting Heterogeneous Scheduling Test (CPUS=2) ---\n");
    printf(1, "PIDs are created sequentially. The oldest PID has FCFS priority.\n");

    for (i = 0; i < NUM_CHILDREN; i++) {
        pid = fork();
        if (pid < 0) {
            printf(1, "Fork failed\n");
            exit();
        }
        if (pid == 0) {
            // دو پردازه اول (قدیمی تر) بار سنگین و دو پردازه بعدی بار سبک دارند
            if (i < 2)
                 perform_work(i, LONG_WORKLOAD);
            else
                 perform_work(i, SHORT_WORKLOAD);
        }
    }

    // والد منتظر می‌ماند تا همه فرزندان تمام شوند
    for (i = 0; i < NUM_CHILDREN; i++) {
        wait();
    }

    printf(1, "Heterogeneous Test Finished.\n");
    exit();
}
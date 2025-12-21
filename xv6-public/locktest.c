#include "types.h"
#include "user.h"
#include "param.h"

int main() {
    uint64 scores[NCPU];
    int i;

    printf(1, "--- Initial Stats ---\n");
    getlockstat(scores);
    for(i = 0; i < NCPU; i++) printf(1, "CPU %d Score: %d\n", i, (int)scores[i]);

    printf(1, "\nRunning Light Test (Fast)...\n");

    for(i = 0; i < 6; i++) {
        if(fork() == 0) {
            for(int j = 0; j < 10000; j++) {
                
                uptime(); 
            }
            exit();
        }
    }


    for(i = 0; i < 6; i++) wait();

    printf(1, "\n--- Final Stats (Finished Quickly) ---\n");
    getlockstat(scores);
    for(i = 0; i < NCPU; i++) {
        printf(1, "CPU %d Score: %d\n", i, (int)scores[i]);
    }

    exit();
}
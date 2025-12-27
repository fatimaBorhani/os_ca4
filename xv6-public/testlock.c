#include "types.h"
#include "user.h"

int main(int argc, char *argv[]) {
    printf(1, "--- Start of Sleeplock Test ---\n");


    lock_test_acquire();
    printf(1, "Parent (PID %d) has the lock.\n", getpid());

    int pid = fork();

    if (pid < 0) {
        printf(1, "Fork failed!\n");
        exit();
    }

    if (pid == 0) {
        printf(1, "Child (PID %d) is trying to release parent's lock...\n", getpid());
        lock_test_release(); 
        
        printf(1, "Child finished its attempt and is exiting.\n");
        exit();
    } else {
        wait(); 
        
        printf(1, "Parent (PID %d) now releasing its own lock...\n", getpid());
        lock_test_release();
        printf(1, "Parent successfully released the lock.\n");
    }

    printf(1, "--- End of Test ---\n");
    exit();
}
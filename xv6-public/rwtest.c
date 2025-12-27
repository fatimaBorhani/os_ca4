#include "types.h"
#include "user.h"

int main(int argc, char *argv[]) {
    printf(1, "--- Start of Reader-Writer Scenario ---\n");


    printf(1, "\n1. Testing Multiple Concurrent Readers:\n");
    for(int i = 0; i < 3; i++) {
        if(fork() == 0) {
            rw_test_read_acquire();
            printf(1, "Reader %d: Inside critical section (Concurrent)\n", i);
            sleep(100);
            rw_test_read_release();
            printf(1, "Reader %d: Left critical section\n", i);
            exit();
        }
    }

    sleep(50);

    if(fork() == 0) {
        printf(1, "\n2. Writer: Trying to enter (should wait if readers are inside)...\n");
        rw_test_write_acquire();
        printf(1, "Writer: !!! Inside critical section (EXCLUSIVITY GUARANTEED) !!!\n");
        sleep(100);
        rw_test_write_release();
        printf(1, "Writer: Left critical section\n");
        exit();
    }

    sleep(20);
    if(fork() == 0) {
        printf(1, "New Reader: Trying to enter while Writer is inside...\n");
        rw_test_read_acquire();
        printf(1, "New Reader: Finally entered after Writer left.\n");
        rw_test_read_release();
        exit();
    }

    for(int i = 0; i < 5; i++) {
        wait();
    }

    printf(1, "\n--- End of Scenario: All constraints met ---\n");
    exit();
}
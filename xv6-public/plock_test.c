#include "types.h"
#include "user.h"

void worker(int priority)
{
    sleep(20);
    printf(1, "PID %d (Prio %d): Requesting lock...\n", getpid(), priority);
    plock_acquire(priority);
    printf(1, "PID %d (Prio %d): Acquired lock! Working...\n", getpid(), priority);
    sleep(100);
    printf(1, "PID %d (Prio %d): Releasing lock.\n", getpid(), priority);
    plock_release();
    exit();
}

int main(void)
{
    printf(1, "Starting Priority Lock Test...\n");

    int pid1 = fork();
    if (pid1 == 0)
    {
        worker(10);
    }

    sleep(20);

    int pid2 = fork();
    if (pid2 == 0)
    {
        worker(20);
    }

    sleep(20);

    int pid3 = fork();
    if (pid3 == 0)
    {
        worker(30);
    }

    sleep(20);

    int pid4 = fork();
    if (pid4 == 0)
    {
        worker(40);
    }

    wait();
    wait();
    wait();
    wait();

    printf(1, "Test Finished.\n");
    exit();
}
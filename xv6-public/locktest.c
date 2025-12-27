#include "types.h"
#include "user.h"
#include "param.h"

#define NCHILD 8

int main(int argc, char *argv[])
{
    uint64 scores[NCPU];
    int i, pid;

    printf(1, "--- Initial Stats ---\n");

    getlockstat(scores);
    printf(1, "Initial scores:\n");
    for (i = 0; i < NCPU; i++)
        printf(1, "CPU %d Score: %d\n", i, (int)scores[i]);

    printf(1, "\nRunning Light Test (Fast)...\n");

    for (i = 0; i < NCHILD; i++)
    {
        pid = fork();
        if (pid < 0)
        {
            printf(1, "Fork failed\n");
            exit();
        }
        if (pid == 0)
        {
            int j;

            for (j = 0; j < 10000; j++)
            {
                uptime();
            }
            exit();
        }
    }

    for (i = 0; i < NCHILD; i++)
    {
        wait();
    }

    getlockstat(scores);
    printf(1, "\n--- Final Stats (Finished Quickly) ---\n");
    for (i = 0; i < NCPU; i++)
    {
        printf(1, "CPU %d Score: %d\n", i, (int)scores[i]);
    }

    exit();
}
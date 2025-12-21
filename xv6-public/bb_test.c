#include "types.h"
#include "stat.h"
#include "user.h"

void spin(int pid) {
    int i;
    volatile int x = 0;
    // یک حلقه طولانی برای مشغول نگه داشتن CPU
    // اینقدر طولانی باشد که Mover فرصت جابجایی داشته باشد
    for (i = 0; i < 1000000000; i++) {
        x = x + 1;
        // هر از گاهی چک می‌کنیم که کجا هستیم (اختیاری، چون کرنل لاگ می‌دهد)
    } 
    exit();
}

int main(int argc, char *argv[]) {
    int i;
    int pid;
    int n_procs = 10; // تعداد پردازه‌ها باید بیشتر از آستانه (3) باشد

    printf(1, "--- Starting Load Balancer Test ---\n");
    printf(1, "Creating %d CPU-bound processes on E-Core (default)...\n", n_procs);

    for(i = 0; i < n_procs; i++){
        pid = fork();
        if(pid == 0){
            // فرزند: فقط می‌چرخد تا CPU را اشغال کند
            // نکته مهم: set_affinity را صدا نمی‌زنیم تا Mover اجازه جابجایی داشته باشد
            spin(getpid());
        }
    }

    // والد منتظر می‌ماند
    for(i = 0; i < n_procs; i++){
        wait();
    }

    printf(1, "--- Load Balancer Test Finished ---\n");
    exit();
}
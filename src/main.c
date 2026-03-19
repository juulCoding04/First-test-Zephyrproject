#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include "bleutooth/bleutooth_example.h"

int main(void) {
    while(1) {
        printk("Hello from cpu%d!\n", arch_curr_cpu()->id);
        k_msleep(1000);
    }
    return 0;
}

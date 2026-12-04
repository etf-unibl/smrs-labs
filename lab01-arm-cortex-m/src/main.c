/**
 * @file main.c
 * @brief Lab 1 - Arm Cortex-M3 boot, exceptions, NVIC, MPU and faults (QEMU mps2-an385).
 *
 * Do not change this file. Your work goes into startup.c, tasks.c and faults.c.
 */
#include "lab01.h"
#include "semihost.h"

uint32_t data_canary = DATA_CANARY;
uint32_t bss_canary;

int main(void)
{
    semi_puts("=== Lab 1: Cortex-M3 on QEMU mps2-an385 ===\n");
    task1_boot();
    task2_systick();
    task3_nvic();
    task4_mpu();
    task5_fault(); /* ends the program from the HardFault handler when solved */
    semi_puts("=== end (Task 5 did not raise a fault) ===\n");
    semi_exit(0U);
}

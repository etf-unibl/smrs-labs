#ifndef LAB01_H
#define LAB01_H

#include <stdint.h>

#define CPU_HZ (25000000UL) /* mps2-an385 system clock */

/* Globals used by Task 1 to check the startup code */
extern uint32_t data_canary; /* in .data, initialised to DATA_CANARY */
extern uint32_t bss_canary;  /* in .bss, must start as 0 */
#define DATA_CANARY (0xC0FFEE42UL)

void task1_boot(void);
void task2_systick(void);
void task3_nvic(void);
void task4_mpu(void);
void task5_fault(void);

/* filled by the MemManage handler (faults.c), printed by Task 4 */
extern volatile uint32_t g_mmfsr;
extern volatile uint32_t g_mmfar;

#endif /* LAB01_H */

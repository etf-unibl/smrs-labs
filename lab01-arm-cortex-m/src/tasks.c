/**
 * @file tasks.c
 * @brief Lab 1 tasks 1-5. Complete every TODO. Keep the "[Tn]" output format,
 *        it is checked automatically.
 */
#include "cm3.h"
#include "lab01.h"
#include "semihost.h"

/* ========================================================================== */
/* Task 1 - boot: vector table, startup code, execution mode                   */
/* ========================================================================== */
extern void Reset_Handler(void);

void task1_boot(void)
{
    semi_puts("[T1] CPUID = ");
    semi_puthex(SCB_CPUID);
    semi_puts("\n");

    // TODO (Task 1a): read the vector table (its address is in SCB_VTOR) and print
    //   "[T1] vector[0] initial SP = 0x........, vector[1] reset = 0x........ (Reset_Handler at 0x........)\n"
    // REPORT.md question 1: why is bit 0 of vector[1] set although instructions are 2-byte aligned?
    semi_puts("[T1] TODO vector table\n");

    semi_puts("[T1] .data init: ");
    semi_puts((data_canary == DATA_CANARY) ? "OK" : "FAIL");
    semi_puts(", .bss init: ");
    semi_puts((bss_canary == 0U) ? "OK" : "FAIL");
    semi_puts("\n");

    semi_puts("[T1] IPSR = ");
    semi_putdec(get_ipsr());
    semi_puts(", CONTROL = ");
    semi_puthex(get_control());
    semi_puts(", MSP = ");
    semi_puthex(get_msp());
    semi_puts("\n");
}

/* ========================================================================== */
/* Task 2 - SysTick: periodic 1 ms exception                                    */
/* ========================================================================== */
static volatile uint32_t g_ms_ticks = 0U;

void SysTick_Handler(void)
{
    g_ms_ticks++;
}

void task2_systick(void)
{
    // TODO (Task 2): configure SysTick for a 1 ms period from the processor clock
    // (CPU_HZ), with interrupt enabled. Wait (WFI) until g_ms_ticks reaches 10,
    // stop SysTick, then print
    //   "[T2] SysTick reload = 0x........, ticks = 10\n"
    semi_puts("[T2] TODO SysTick\n");
}

/* ========================================================================== */
/* Task 3 - NVIC: priorities, preemption, pending                               */
/* ========================================================================== */
static volatile char g_log[16];
static volatile uint32_t g_log_len = 0U;
static volatile uint32_t g_nest_demo = 0U;

__attribute__((unused)) static void log_event(char c)
{
    if (g_log_len < (sizeof(g_log) - 1U))
    {
        g_log[g_log_len] = c;
        g_log_len++;
        g_log[g_log_len] = '\0';
    }
}

__attribute__((unused)) static void print_log(const char *title)
{
    semi_puts(title);
    semi_puts((const char *)g_log);
    semi_puts("\n");
    g_log_len = 0U;
    g_log[0] = '\0';
}

void IRQ0_Handler(void) /* lower priority */
{
    log_event('0');
    if (g_nest_demo != 0U)
    {
        NVIC_ISPR0 = (1UL << 1); /* make IRQ1 pending while IRQ0 is active */
        barrier();
    }
    log_event(')');
}

void IRQ1_Handler(void) /* higher priority */
{
    log_event('1');
}

void task3_nvic(void)
{
    // TODO (Task 3):
    //  1. give IRQ0 priority 0x80 and IRQ1 priority 0x40 (NVIC_IPR), clear pending, enable both (NVIC_ISER0)
    //  2. set g_nest_demo = 1, trigger IRQ0 by software (NVIC_STIR), barrier(),
    //     then print_log("[T3] preemption: ");
    //  3. set g_nest_demo = 0, disable interrupts, make IRQ0 AND IRQ1 pending (NVIC_ISPR0),
    //     enable interrupts, barrier(), then print_log("[T3] both pending: ");
    //  4. disable both IRQs (NVIC_ICER0)
    // Predict both log strings BEFORE you run it (REPORT.md, question 3).
    semi_puts("[T3] TODO NVIC\n");
}

/* ========================================================================== */
/* Task 4 - MPU: make a buffer read-only and catch the MemManage fault           */
/* ========================================================================== */
static uint32_t g_protected[8] __attribute__((aligned(32))); /* 32-byte region */

void task4_mpu(void)
{
    semi_puts("[T4] MPU regions = ");
    semi_putdec((MPU_TYPE >> 8) & 0xFFU);
    semi_puts(", protected buffer at ");
    semi_puthex((uint32_t)&g_protected[0]);
    semi_puts("\n");

    // TODO (Task 4):
    //  1. configure MPU region 0: base = &g_protected[0], size 32 bytes, read-only for
    //     privileged and unprivileged code (AP = MPU_AP_RO_RO), execute-never, enabled
    //  2. enable the MemManage exception (SCB_SHCSR) and the MPU with the default
    //     memory map for privileged code (MPU_CTRL_PRIVDEFENA)
    //  3. read g_protected[0] (allowed), then write 0x1234 to it (fault!)
    //  4. complete MemManage_Handler in faults.c, then print
    //   "[T4] MemManage: MMFSR = 0x........, MMFAR = 0x........, value after retry = 0x........\n"
    semi_puts("[T4] TODO MPU\n");
}

/* ========================================================================== */
/* Task 5 - fault analysis: divide by zero escalated to HardFault                */
/* ========================================================================== */
void task5_fault(void)
{
    // TODO (Task 5): enable the divide-by-zero trap in SCB_CCR (leave UsageFault
    // disabled in SHCSR), print "[T5] dividing by zero...\n" and divide two volatile
    // uint32_t variables (b = 0). Then complete HardFault_Handler in faults.c.
    semi_puts("[T5] TODO fault\n");
}

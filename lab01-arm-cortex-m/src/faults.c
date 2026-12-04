/**
 * @file faults.c
 * @brief Fault handlers for Tasks 4 and 5.
 */
#include "cm3.h"
#include "lab01.h"
#include "semihost.h"

volatile uint32_t g_mmfsr = 0U;
volatile uint32_t g_mmfar = 0U;

void MemManage_Handler(void)
{
    // TODO (Task 4): store MMFSR (lowest byte of SCB_CFSR) in g_mmfsr and SCB_MMFAR in
    // g_mmfar, clear the MMFSR bits (write 1 to clear), disable the MPU, barrier().
    // Returning from the handler re-executes the faulting instruction - why does it
    // succeed the second time? (REPORT.md, question 4)
    semi_puts("[T4] MemManage fault - handler not implemented\n");
    semi_exit(1U);
}

/* Called from HardFault_Handler with a pointer to the stacked exception frame:
 * frame[0..7] = R0, R1, R2, R3, R12, LR, PC, xPSR (pushed by hardware on exception entry) */
void hardfault_report(const uint32_t *frame)
{
    // TODO (Task 5): print
    //   "[T5] HardFault: HFSR = 0x........, CFSR = 0x........\n"
    //   "[T5] stacked PC = 0x........, LR = 0x........, xPSR = 0x........\n"
    // then end the program with semi_exit(0U).
    // Use arm-none-eabi-addr2line -e build/target/lab01-arm-cortex-m/lab01.elf <PC>
    // to find the faulting source line (REPORT.md, question 5).
    (void)frame;
    semi_puts("[T5] HardFault - handler not implemented\n");
    semi_exit(1U);
}

/* Determine which stack was in use (EXC_RETURN bit 2 in LR) and pass the frame. */
__attribute__((naked)) void HardFault_Handler(void)
{
    __asm__ volatile("tst lr, #4      \n"
                     "ite eq          \n"
                     "mrseq r0, msp   \n"
                     "mrsne r0, psp   \n"
                     "b hardfault_report\n");
}

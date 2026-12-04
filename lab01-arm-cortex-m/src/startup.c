/**
 * @file startup.c
 * @brief Vector table and reset handler for Cortex-M3 (QEMU mps2-an385).
 *
 * After reset the core loads SP from address 0x0 and PC from address 0x4,
 * i.e. from the first two entries of the table below - no code runs before that.
 */
#include <stdint.h>

/* Symbols defined by the linker script */
extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss, _estack;

extern int main(void);
void Reset_Handler(void);
void Default_Handler(void);

/* Exception handlers - weak aliases, override them in your code */
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void) __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));
void IRQ0_Handler(void) __attribute__((weak, alias("Default_Handler")));
void IRQ1_Handler(void) __attribute__((weak, alias("Default_Handler")));

typedef void (*vector_t)(void);

/* 16 system exception entries + the first 2 of 32 external interrupts (IRQ0, IRQ1).
 * The section name matches KEEP(*(.isr_vector)) in linker.ld. */
__attribute__((section(".isr_vector"), used)) static const vector_t vector_table[16 + 2] = {
    (vector_t)(&_estack), /*  0: initial main stack pointer */
    Reset_Handler,        /*  1: reset */
    NMI_Handler,          /*  2: NMI */
    HardFault_Handler,    /*  3: HardFault */
    MemManage_Handler,    /*  4: MemManage */
    BusFault_Handler,     /*  5: BusFault */
    UsageFault_Handler,   /*  6: UsageFault */
    0,                    /*  7..10: reserved */
    0,
    0,
    0,
    SVC_Handler,    /* 11: SVCall */
    Default_Handler, /* 12: DebugMonitor */
    0,               /* 13: reserved */
    PendSV_Handler,  /* 14: PendSV */
    SysTick_Handler, /* 15: SysTick */
    IRQ0_Handler,    /* 16: external interrupt 0 */
    IRQ1_Handler,    /* 17: external interrupt 1 */
};

void Reset_Handler(void)
{
    uint32_t *dst;

    // TODO (Task 1): copy the .data section from its load address in flash
    // (_sidata) to its run address in RAM (_sdata .. _edata).
    // Without it, every initialised global variable has a wrong value.

    /* zero the .bss section */
    for (dst = &_sbss; dst < &_ebss; dst++)
    {
        *dst = 0U;
    }

    (void)main();
    for (;;)
    {
    }
}

void Default_Handler(void)
{
    /* Unexpected exception: IPSR tells which one (see Task 5). */
    for (;;)
    {
    }
}

/**
 * @file cm3.h
 * @brief Minimal Cortex-M3 core register definitions (Lab 1).
 *
 * Deliberately written without CMSIS so you can see every address.
 * Compare with the "System Control Space" chapter of the Armv7-M
 * Architecture Reference Manual and the Cortex-M3 Devices Generic User Guide.
 */
#ifndef CM3_H
#define CM3_H

#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(addr))
#define REG8(addr) (*(volatile uint8_t *)(addr))

/* ---- System Control Block (SCB) ---------------------------------------- */
#define SCB_CPUID REG32(0xE000ED00UL) /* CPU ID base register */
#define SCB_ICSR REG32(0xE000ED04UL)  /* Interrupt control and state */
#define SCB_VTOR REG32(0xE000ED08UL)  /* Vector table offset */
#define SCB_AIRCR REG32(0xE000ED0CUL) /* Application interrupt/reset control */
#define SCB_CCR REG32(0xE000ED14UL)   /* Configuration and control */
#define SCB_SHPR3 REG32(0xE000ED20UL) /* System handler priority 3 (PendSV, SysTick) */
#define SCB_SHCSR REG32(0xE000ED24UL) /* System handler control and state */
#define SCB_CFSR REG32(0xE000ED28UL)  /* Configurable fault status (MMFSR|BFSR|UFSR) */
#define SCB_HFSR REG32(0xE000ED2CUL)  /* HardFault status */
#define SCB_MMFAR REG32(0xE000ED34UL) /* MemManage fault address */
#define SCB_BFAR REG32(0xE000ED38UL)  /* BusFault address */

#define SCB_CCR_DIV_0_TRP (1UL << 4)
#define SCB_SHCSR_MEMFAULTENA (1UL << 16)
#define SCB_SHCSR_BUSFAULTENA (1UL << 17)
#define SCB_SHCSR_USGFAULTENA (1UL << 18)
#define SCB_HFSR_FORCED (1UL << 30)

/* ---- SysTick ------------------------------------------------------------ */
#define SYST_CSR REG32(0xE000E010UL) /* control and status */
#define SYST_RVR REG32(0xE000E014UL) /* reload value */
#define SYST_CVR REG32(0xE000E018UL) /* current value */
#define SYST_CSR_ENABLE (1UL << 0)
#define SYST_CSR_TICKINT (1UL << 1)
#define SYST_CSR_CLKSOURCE (1UL << 2) /* 1 = processor clock */

/* ---- NVIC ------------------------------------------------------------------- */
#define NVIC_ISER0 REG32(0xE000E100UL)   /* set-enable IRQ 0..31 */
#define NVIC_ICER0 REG32(0xE000E180UL)   /* clear-enable */
#define NVIC_ISPR0 REG32(0xE000E200UL)   /* set-pending */
#define NVIC_ICPR0 REG32(0xE000E280UL)   /* clear-pending */
#define NVIC_IPR(n) REG8(0xE000E400UL + (n)) /* priority, one byte per IRQ */
#define NVIC_STIR REG32(0xE000EF00UL)    /* software trigger interrupt */

/* ---- MPU (PMSAv7) ---------------------------------------------------------- */
#define MPU_TYPE REG32(0xE000ED90UL)
#define MPU_CTRL REG32(0xE000ED94UL)
#define MPU_RNR REG32(0xE000ED98UL)
#define MPU_RBAR REG32(0xE000ED9CUL)
#define MPU_RASR REG32(0xE000EDA0UL)
#define MPU_CTRL_ENABLE (1UL << 0)
#define MPU_CTRL_PRIVDEFENA (1UL << 2)
#define MPU_RASR_ENABLE (1UL << 0)
#define MPU_RASR_SIZE(log2size) ((uint32_t)((log2size) - 1U) << 1) /* region = 2^log2size bytes */
#define MPU_RASR_AP(ap) ((uint32_t)(ap) << 24)
#define MPU_RASR_XN (1UL << 28)
#define MPU_AP_RO_RO (6U) /* privileged read-only, unprivileged read-only */

/* ---- core special registers ------------------------------------------------- */
static inline uint32_t get_control(void)
{
    uint32_t v;
    __asm__ volatile("mrs %0, control" : "=r"(v));
    return v;
}

static inline uint32_t get_ipsr(void)
{
    uint32_t v;
    __asm__ volatile("mrs %0, ipsr" : "=r"(v));
    return v;
}

static inline uint32_t get_msp(void)
{
    uint32_t v;
    __asm__ volatile("mrs %0, msp" : "=r"(v));
    return v;
}

static inline void irq_disable(void)
{
    __asm__ volatile("cpsid i" ::: "memory");
}

static inline void irq_enable(void)
{
    __asm__ volatile("cpsie i" ::: "memory");
}

static inline void barrier(void)
{
    __asm__ volatile("dsb\n\tisb" ::: "memory");
}

#endif /* CM3_H */

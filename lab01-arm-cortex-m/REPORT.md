# Lab 1 report

Student: <name, index>  ·  Date: <yyyy-mm-dd>

## Program output

```
<paste the complete output of: cmake --build --preset target --target lab01-run>
```

## Q1 – Reset and vector table

a) Which values does the core load from addresses 0x0 and 0x4 on reset, and where do they come from (file, symbol)?

b) Why is bit 0 of the reset vector set, although instructions are 2-byte aligned? What happens on a Cortex-M if it is 0?

c) Map file: give the start address and size of `.isr_vector`, `.text`, `.data` and `.bss`. Why does `.data` have two addresses (VMA and LMA)?

d) What would happen to an initialised global variable if `Reset_Handler` did not copy `.data`? Why did `.bss init` show OK even before you touched the startup code?

## Q2 – SysTick and exception entry

a) Which reload value gives 1 ms at 25 MHz, and why is it N−1?

b) In `SysTick_Handler`: value of LR (EXC_RETURN) and its meaning. List the 8 stacked registers in order.

c) What are IPSR and CONTROL in thread mode at the start of `main()`? What do they mean (mode, privilege, stack)?

## Q3 – NVIC

| Scenario | Your prediction | Actual output |
|---|---|---|
| (a) IRQ1 pended inside IRQ0 | | |
| (b) both pending simultaneously | | |

Explain both results with the terms *preemption*, *priority* and *tail-chaining*. Why does a
*lower* number mean a *higher* priority?

## Q4 – MPU

a) Your RBAR and RASR values and how you calculated SIZE and AP.

b) Decode the MMFSR value bit by bit. Is MMFAR valid?

c) Why does the faulting store succeed after the handler returns? Name one situation in a real product where you would **not** simply disable the MPU in the handler.

## Q5 – Fault analysis

a) Decode HFSR and CFSR. Why did the core escalate to HardFault?

b) Which source line does the stacked PC point to (addr2line output)? Is it the faulting instruction or the next one?

c) What does your handler need to do differently if the fault happened while the process stack (PSP) was in use?

## Q6 – Reflection and foundations

a) Which of the five tasks would be hardest to debug on real hardware without a debugger, and what would you do instead?

b) Read sections 1–2 of Wilhelm et al. (2008), *The worst-case execution-time problem* (link in Google Classroom, session 1
"Foundations"). In three or four sentences: why could you **not** use the SysTick measurement of Lab 1 (or a DWT cycle counter) as a
guaranteed worst-case execution time on a Cortex-M7 with caches?

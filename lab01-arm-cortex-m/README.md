# Lab 1 – Arm Cortex-M3: boot, exceptions, NVIC, MPU and faults

Session 1 · Specialized Microcomputer Systems · ETF Banja Luka · 2026/27

**Goal:** Understand what really happens between reset and `main()`, and how a Cortex-M core
handles exceptions. You will work on bare metal: no vendor HAL, no CMSIS, every register address
visible. You run on the QEMU model of the Arm MPS2 board with a Cortex-M3 (`mps2-an385`), so no
hardware is needed.

**Time:** 2 × 45 min in class, then finish at home. **Due: 31 January 2027** (tag `lab01-submit`, see *Hand-in*).

---

## 0. Setup

1. Install Docker and VS Code with the *Dev Containers* extension (or use GitHub Codespaces).
2. Accept the e-mail invitation to **your** private repository `smrs-labs-<your-github-name>`, clone it and *Reopen in Container*.
3. In the container terminal:

```bash
git switch -c lab01/work
cmake --preset target                          # configure the cross build (arm-none-eabi-gcc)
cmake --build --preset target                  # build lab01.elf
cmake --build --preset target --target lab01-run
```

You should see the banner, then `TODO` lines and `[T1] .data init: FAIL`. Your job is to turn
every `TODO` into the expected output.

| Command | Purpose |
|---|---|
| `cmake --build --preset target --target lab01-run` | run in QEMU until the program exits (Ctrl-A X aborts) |
| `cmake --build --preset target --target lab01-debug` | start QEMU halted and wait for GDB on port 1234 |
| `gdb-multiarch -x lab01-arm-cortex-m/gdbinit` | in a second terminal: connect GDB, breakpoints preset |
| `cmake --build --preset target --target lab01-inspect` | write disassembly (`lab01.lst`) and symbols (`lab01.sym`) to `build/target/lab01-arm-cortex-m/` |

## Files

| File | You edit? | Content |
|---|---|---|
| `src/startup.c` | **yes** (Task 1) | vector table, `Reset_Handler` |
| `src/tasks.c` | **yes** (Tasks 1–5) | the five tasks |
| `src/faults.c` | **yes** (Tasks 4–5) | MemManage and HardFault handlers |
| `src/cm3.h` | no | core register addresses (SCB, SysTick, NVIC, MPU) |
| `src/linker.ld` | no | memory layout |
| `src/main.c`, `src/semihost.[ch]` | no | task sequence, semihosting output |

**Keep the `[Tn]` output format exactly as given in the TODO comments. It is checked automatically.**

## Task 1 – From reset to `main()`

1. Run `lab01-debug` and connect GDB. At the first instruction, inspect `info registers` and
   `x/2wx 0`. Where do SP and PC come from?
2. In `startup.c`, implement copying `.data` from flash to RAM. Use the linker symbols `_sidata`,
   `_sdata` and `_edata`. Check the result in `.data init: OK`.
3. In `task1_boot()`, print the first two vector table entries.
4. Open `build/target/lab01-arm-cortex-m/lab01.map` and find `.isr_vector`, `.text`, `.data` and
   `.bss`, with their addresses and sizes.

## Task 2 – SysTick

Configure SysTick for a 1 ms period (processor clock 25 MHz) with its interrupt enabled. Then wait
in a `wfi` loop until 10 ticks have occurred. In GDB, stop in `SysTick_Handler` and look at
`$lr` and `x/8wx $sp`: what are the EXC_RETURN value and the stacked frame?

## Task 3 – NVIC priorities and preemption

Give IRQ0 priority `0x80` and IRQ1 priority `0x40`, then trigger the interrupts by software.
**Predict** both log strings in `REPORT.md` *before* you run the code:
(a) IRQ1 becomes pending while IRQ0 is running; (b) both become pending at the same time.

## Task 4 – MPU

Make a 32-byte buffer read-only with MPU region 0, enable the MemManage exception, and write to the
buffer. In the handler, record MMFSR and MMFAR, then disable the MPU so that the store succeeds
when it is retried.

## Task 5 – Fault analysis

Enable the divide-by-zero trap, divide by zero, and decode the resulting **HardFault**: HFSR, CFSR,
and the stacked PC, LR and xPSR. Use `arm-none-eabi-addr2line` to map the stacked PC to a source
line. Explain why the fault became a HardFault and not a UsageFault.

## Expected final output (values marked `…` may differ)

```
[T1] vector[0] initial SP = 0x20400000, vector[1] reset = 0x…, (Reset_Handler at 0x…)
[T1] .data init: OK, .bss init: OK
[T2] SysTick reload = 0x000061A7, ticks = 10
[T3] preemption: …
[T3] both pending: …
[T4] MemManage: MMFSR = 0x…, MMFAR = 0x…, value after retry = 0x00001234
[T5] HardFault: HFSR = 0x…, CFSR = 0x…
[T5] stacked PC = 0x…, LR = 0x…, xPSR = 0x…
```

## Hand-in

In your own repository (see the main README, *How to hand in a lab*):
1. Open a pull request `lab01/work` → `main` with `src/startup.c`, `src/tasks.c`, `src/faults.c` and
   `REPORT.md` (answers and the pasted program output). Use at least one commit per task. Merge it.
2. Tag the submitted version and push the tag:
   `git tag -a lab01-submit -m "Lab 1 submission" && git push origin lab01-submit`
3. Later improvements before the deadline: add `lab01-submit-2`, `lab01-submit-3`, … (do not move tags).

Do not change `main.c`, `cm3.h`, `linker.ld`, `semihost.*` or the CMake files. The automated check
builds your tagged commit and compares the program output with the expected format.

## Further reading

- *Cortex-M3 Devices Generic User Guide* (Arm DUI 0552) – programmer's model, exceptions, NVIC, MPU, SCB
- *Armv7-M Architecture Reference Manual* (Arm DDI 0403) – the full specification
- Memfault Interrupt blog: "From Zero to main()", "A Practical Guide to ARM Cortex-M Exception Handling",
  "How to debug a HardFault on an ARM Cortex-M MCU"
- QEMU documentation: *Arm MPS2 and MPS3 boards*

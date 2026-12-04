/**
 * @file semihost.h
 * @brief Minimal ARM semihosting output for QEMU (run with -semihosting).
 *
 * Semihosting = the target executes "bkpt 0xAB" and the debugger / emulator
 * performs the requested operation (here: print text, exit) on the host.
 */
#ifndef SEMIHOST_H
#define SEMIHOST_H

#include <stdint.h>

void semi_puts(const char *s);
void semi_puthex(uint32_t v);
void semi_putdec(uint32_t v);
void semi_putc(char c);
/** Stop the emulator. code 0 = success, otherwise error. */
void semi_exit(uint32_t code) __attribute__((noreturn));

#endif /* SEMIHOST_H */

#include "semihost.h"

#define SYS_WRITEC (0x03U)
#define SYS_WRITE0 (0x04U)
#define SYS_EXIT (0x18U)
#define ADP_STOPPED_APPLICATION_EXIT (0x20026U)
#define ADP_STOPPED_RUNTIME_ERROR (0x20023U)

static uint32_t semihost_call(uint32_t op, const void *arg)
{
    register uint32_t r0 __asm__("r0") = op;
    register const void *r1 __asm__("r1") = arg;
    __asm__ volatile("bkpt 0xAB" : "+r"(r0) : "r"(r1) : "memory");
    return r0;
}

void semi_puts(const char *s)
{
    (void)semihost_call(SYS_WRITE0, s);
}

void semi_putc(char c)
{
    (void)semihost_call(SYS_WRITEC, &c);
}

void semi_puthex(uint32_t v)
{
    char buf[11];
    static const char digits[] = "0123456789ABCDEF";
    uint32_t i;
    buf[0] = '0';
    buf[1] = 'x';
    for (i = 0U; i < 8U; i++)
    {
        buf[2U + i] = digits[(v >> (28U - (4U * i))) & 0xFU];
    }
    buf[10] = '\0';
    semi_puts(buf);
}

void semi_putdec(uint32_t v)
{
    char buf[11];
    uint32_t i = 10U;
    buf[10] = '\0';
    do
    {
        i--;
        buf[i] = (char)('0' + (v % 10U));
        v /= 10U;
    } while ((v != 0U) && (i > 0U));
    semi_puts(&buf[i]);
}

void semi_exit(uint32_t code)
{
    /* On 32-bit targets SYS_EXIT takes the reason code directly in r1. */
    uint32_t reason = (code == 0U) ? ADP_STOPPED_APPLICATION_EXIT : ADP_STOPPED_RUNTIME_ERROR;
    (void)semihost_call(SYS_EXIT, (const void *)reason);
    for (;;)
    {
    }
}

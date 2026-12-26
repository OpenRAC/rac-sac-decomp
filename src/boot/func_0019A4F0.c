/* func_0019A4F0 -- 80 bytes.
 *
 * Turns interrupts off and waits until they are. Returns 1 if they were on,
 * else 0.
 */

#define STATUS_INTERRUPTS 0x10000

/* Stops the processor from taking interrupts and reads the status register, which shows whether that took effect. */
static __inline__ unsigned int EeDisableInterruptsStatus(void)
{
    unsigned int r;

    __asm__ __volatile__("di\n\tsync.p\n\tmfc0 %0,$12" : "=r"(r));
    return r;
}

/* Reads the status register of the processor. */
static __inline__ unsigned int EeStatus(void)
{
    unsigned int r;

    __asm__ __volatile__("mfc0 %0,$12" : "=r"(r));
    return r;
}

int func_0019A4F0(void)
{
    unsigned int enabled;

    enabled = EeStatus();
    enabled &= STATUS_INTERRUPTS;
    if (enabled != 0) {
        while (EeDisableInterruptsStatus() & STATUS_INTERRUPTS) {
        }
    }
    return enabled != 0;
}

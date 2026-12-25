/* func_0019A540 -- 24 bytes.
 *
 * A function of the boot executable at 0x0019A540; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns interrupts on. Returns whether they already were.
 */

#define STATUS_INTERRUPTS 0x10000

/* Lets the processor take interrupts. */
static __inline__ void EeEnableInterrupts(void)
{
    __asm__ __volatile__("ei");
}

/* Reads the status register of the processor. */
static __inline__ unsigned int EeStatus(void)
{
    unsigned int r;

    __asm__ __volatile__("mfc0 %0,$12" : "=r"(r));
    return r;
}

int func_0019A540(void)
{
    unsigned int status = EeStatus();

    status &= STATUS_INTERRUPTS;
    EeEnableInterrupts();
    return status != 0;
}

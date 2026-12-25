/* func_00149E08 -- 48 bytes.
 *
 * A function of the boot executable at 0x00149E08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the cycle counter in units of 294000 cycles, about one millisecond.
 */

/* Reads the cycle counter of the processor. */
static __inline__ unsigned int EeCount(void)
{
    unsigned int r;

    __asm__ __volatile__("mfc0 %0,$9" : "=r"(r));
    return r;
}

int func_00149E08(unsigned int *out)
{
    unsigned int count = EeCount();

    count /= 294;
    *out = count / 1000;
    return 0;
}

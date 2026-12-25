/* func_00149DE0 -- 36 bytes.
 *
 * A function of the boot executable at 0x00149DE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the cycle counter in units of 294 cycles, about one microsecond.
 */

/* Reads the cycle counter of the processor. */
static __inline__ unsigned int EeCount(void)
{
    unsigned int r;

    __asm__ __volatile__("mfc0 %0,$9" : "=r"(r));
    return r;
}

int func_00149DE0(unsigned int *out)
{
    *out = EeCount() / 294;
    return 0;
}

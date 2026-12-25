/* func_00191830 -- 16 bytes.
 *
 * A function of the boot executable at 0x00191830; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Tells whether the lowest bit of the status register, the global interrupt switch, is off.
 */

/* Reads the status register of the processor. */
static __inline__ unsigned int EeStatus(void)
{
    unsigned int r;

    __asm__ __volatile__("mfc0 %0,$12" : "=r"(r));
    return r;
}

int func_00191830(void)
{
    return (EeStatus() ^ 1) & 1;
}

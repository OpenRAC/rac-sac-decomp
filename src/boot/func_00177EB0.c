/* func_00177EB0 -- 64 bytes.
 *
 * Returns the state of vector unit 0: 1 for a D-bit stop, 2 for a T-bit stop,
 * 3 for a forced break, 4 while it runs and 0 when it is idle.
 */

/* Reads the status register of the vector units. The assembler must not add a wait after it. */
static __inline__ unsigned int EeVuStatus(void)
{
    unsigned int r;

    __asm__ __volatile__(".set noreorder\n\tcfc2.ni %0,$vi29\n\t.set reorder" : "=r"(r));
    return r;
}

int func_00177EB0(void)
{
    unsigned int status = EeVuStatus();

    if (status & 2)
        return 1;
    if (status & 4)
        return 2;
    if (status & 8)
        return 3;
    return (status & 1) << 2;
}

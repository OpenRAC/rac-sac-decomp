/* func_00177F00 -- 12 bytes.
 *
 * Returns the program counter of vector unit 0.
 */

/* Reads the program counter of vector unit 0. */
static __inline__ unsigned int EeVectorCounter(void)
{
    unsigned int r;

    __asm__ __volatile__(".set noreorder\n\tcfc2.ni %0,$vi26\n\t.set reorder" : "=r"(r));
    return r;
}

int func_00177F00(void)
{
    return EeVectorCounter() & 0xFFFF;
}

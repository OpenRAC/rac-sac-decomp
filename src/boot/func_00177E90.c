/* func_00177E90 -- 16 bytes.
 *
 * Returns whether the D-bit break of vector unit 0 is enabled.
 */

/* Reads the vector unit reset and stop control register. */
static __inline__ unsigned int EeVectorControl(void)
{
    unsigned int r;

    __asm__ __volatile__(".set noreorder\n\tcfc2.ni %0,$vi28\n\t.set reorder" : "=r"(r));
    return r;
}

int func_00177E90(void)
{
    return (EeVectorControl() >> 2) & 1;
}

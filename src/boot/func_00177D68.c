/* func_00177D68 -- 20 bytes.
 *
 * Resets vector unit 0.
 */

/* Reads the vector unit reset and stop control register. */
static __inline__ unsigned int EeVectorControl(void)
{
    unsigned int r;

    __asm__ __volatile__(".set noreorder\n\tcfc2.ni %0,$vi28\n\t.set reorder" : "=r"(r));
    return r;
}

/* Writes the vector unit reset and stop control register. */
static __inline__ void EeSetVectorControl(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi28" : : "r"(value));
}

void func_00177D68(void)
{
    EeSetVectorControl(EeVectorControl() | 2);
}

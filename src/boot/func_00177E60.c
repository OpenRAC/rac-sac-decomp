/* func_00177E60 -- 48 bytes.
 *
 * Enables the T-bit break of vector unit 0 when the argument is 1, disables it otherwise.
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

void func_00177E60(int enable)
{
    unsigned int control = EeVectorControl();

    if (enable == 1)
        control |= 8;
    else
        control &= ~8;
    EeSetVectorControl(control);
}

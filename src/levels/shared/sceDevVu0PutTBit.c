/* sceDevVu0PutTBit -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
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

void sceDevVu0PutTBit(int enable)
{
    unsigned int control = EeVectorControl();

    if (enable == 1)
        control |= 8;
    else
        control &= ~8;
    EeSetVectorControl(control);
}

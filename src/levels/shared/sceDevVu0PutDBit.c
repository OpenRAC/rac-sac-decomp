/* sceDevVu0PutDBit -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enables the D-bit break of vector unit 0 when the argument is 1, disables it otherwise.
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

void sceDevVu0PutDBit(int enable)
{
    unsigned int control = EeVectorControl();

    if (enable == 1)
        control |= 4;
    else
        control &= ~4;
    EeSetVectorControl(control);
}

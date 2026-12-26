/* sceDevVu0GetTpc -- 12 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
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

int sceDevVu0GetTpc(void)
{
    return EeVectorCounter() & 0xFFFF;
}

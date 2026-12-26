/* func_FE_0C8730 -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether vector unit 0 is running, with none of its three stop reasons set.
 */

/* Reads the status register of the vector units. The assembler must not add a wait after it. */
static __inline__ unsigned int EeVuStatus(void)
{
    unsigned int r;

    __asm__ __volatile__(".set noreorder\n\tcfc2.ni %0,$vi29\n\t.set reorder" : "=r"(r));
    return r;
}

int func_FE_0C8730(void)
{
    return (EeVuStatus() & 0xF) == 1;
}

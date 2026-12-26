/* func_FE_0C8890 -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells why vector unit 0 has stopped, from its status register: 1, 2 or 3 for the three
 * reasons, 4 while it is still running and 0 when it is idle.
 */

/* Reads the status register of the vector units. The assembler must not add a wait after it. */
static __inline__ unsigned int EeVuStatus(void)
{
    unsigned int r;

    __asm__ __volatile__(".set noreorder\n\tcfc2.ni %0,$vi29\n\t.set reorder" : "=r"(r));
    return r;
}

int func_FE_0C8890(void)
{
    unsigned int status = EeVuStatus();

    if (status & 2)
        return 1;
    if (status & 4)
        return 2;
    if (status & 8)
        return 3;
    return (status & 1) ? 4 : 0;
}

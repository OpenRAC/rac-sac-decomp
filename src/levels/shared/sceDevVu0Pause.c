/* sceDevVu0Pause -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops vector unit 0. Returns 1 when the unit is stopped or had nothing to run, 0 when it stopped on one of
 * its own break conditions. The retail code lists the two states of such a stop in its table, although
 * nothing is done for them.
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

int func_FE_0C8890(void);

int sceDevVu0Pause(void)
{
    int stopped = 0;

    switch (func_FE_0C8890()) {
    case 1:
    case 2:
        break;
    case 4:
        EeSetVectorControl(EeVectorControl() | 1);
    case 0:
    case 3:
        stopped = 1;
        break;
    }
    return stopped;
}

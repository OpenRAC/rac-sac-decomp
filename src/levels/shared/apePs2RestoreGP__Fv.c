/* apePs2RestoreGP__Fv -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts back the global pointer that the game kept, for callbacks that run with another one.
 */

extern void *D_FE_00226B28;

/* Loads the global pointer, which C cannot name, from an address held in a register, and
 * waits one instruction for it. */
static __inline__ void EeLoadGpFrom(void **p)
{
    __asm__ __volatile__(".set noreorder\n\tlw $28,0(%0)\n\tnop\n\t.set reorder" : : "r"(p) : "memory");
}

void apePs2RestoreGP__Fv(void)
{
    EeLoadGpFrom(&D_FE_00226B28);
}

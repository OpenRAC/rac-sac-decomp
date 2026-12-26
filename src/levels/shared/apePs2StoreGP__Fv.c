/* apePs2StoreGP__Fv -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the global pointer of the game, for callbacks that run with another one.
 */

extern void *D_FE_00226B28;

/* Stores the global pointer, which C cannot name, at an address held in a register. */
static __inline__ void EeStoreGpAt(void **p)
{
    __asm__ __volatile__("sw $28,0(%0)" : : "r"(p) : "memory");
}

void apePs2StoreGP__Fv(void)
{
    EeStoreGpAt(&D_FE_00226B28);
}

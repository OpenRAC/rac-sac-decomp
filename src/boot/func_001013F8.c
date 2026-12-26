/* func_001013F8 -- 20 bytes.
 *
 * Keeps the global pointer of the game, for callbacks that run with another one.
 */

extern void *D_0023DF10;

/* Stores the global pointer, which C cannot name, at an address held in a register. */
static __inline__ void EeStoreGpAt(void **p)
{
    __asm__ __volatile__("sw $28,0(%0)" : : "r"(p) : "memory");
}

void func_001013F8(void)
{
    EeStoreGpAt(&D_0023DF10);
}

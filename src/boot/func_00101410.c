/* func_00101410 -- 24 bytes.
 *
 * Puts back the global pointer that the game kept, for callbacks that run with another one.
 */

extern void *D_0023DF10;

/* Loads the global pointer, which C cannot name, from an address held in a register, and
 * waits one instruction for it. */
static __inline__ void EeLoadGpFrom(void **p)
{
    __asm__ __volatile__(".set noreorder\n\tlw $28,0(%0)\n\tnop\n\t.set reorder" : : "r"(p) : "memory");
}

void func_00101410(void)
{
    EeLoadGpFrom(&D_0023DF10);
}

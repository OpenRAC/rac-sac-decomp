/* func_00176540 -- 108 bytes.
 *
 * Asks the kernel for two words that only a program in kernel mode can read:
 * installs a handler for the trap exception and raises one, so that the handler
 * stores the words. Returns their address, or zero when the handler cannot be
 * installed or both words are -1.
 */

extern unsigned int D_0028AC68[2];
extern void func_001764E0(void);
extern void *func_00190A20(int cause, void *handler);

/* Raises a trap exception. */
static __inline__ void EeTrap(void)
{
    __asm__ __volatile__("teq $0,$0");
}

unsigned int *func_00176540(void)
{
    if (func_00190A20(13, (void *)((unsigned int)func_001764E0 | 0x80000000)) == 0) return 0;
    EeTrap();
    if (D_0028AC68[0] == 0xFFFFFFFF && D_0028AC68[1] == D_0028AC68[0]) return 0;
    return D_0028AC68;
}

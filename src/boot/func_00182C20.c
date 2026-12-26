/* func_00182C20 -- 104 bytes.
 *
 * Sets the function that the disc library calls when a command is done, and
 * keeps the global pointer that it needs. Interrupts are off while the two
 * change. Returns the function set before, or zero while a command runs.
 *
 * Ported from OpenRAC/rac4-decomp, src/core/00136DA8.c (GPL-3.0).
 */

typedef void (*DiscCallback)(int command);

extern DiscCallback D_0028EC00;
extern void *D_0028EC04;
extern int func_00183738(int mode);
extern int func_0019A4F0(void);
extern int func_0019A540(void);

/* Stores the global pointer, which C cannot name. */
static __inline__ void EeStoreGp(void **p)
{
    __asm__ __volatile__("sw $28,%0" : "=m"(*p));
}

DiscCallback func_00182C20(DiscCallback callback)
{
    DiscCallback previous;
    int enabled;

    if (func_00183738(1)) return 0;
    enabled = func_0019A4F0();
    previous = D_0028EC00;
    D_0028EC00 = callback;
    EeStoreGp(&D_0028EC04);
    if (enabled) func_0019A540();
    return previous;
}

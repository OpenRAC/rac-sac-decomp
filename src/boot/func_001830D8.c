/* func_001830D8 -- 128 bytes.
 *
 * Sets the function that is called when the power button of the console is
 * pressed, with its argument and the global pointer that it needs. The first
 * call starts the part of the library that gets the event. Returns the function
 * set before.
 *
 * Ported from OpenRAC/rac4-decomp, src/core/001370F8.c (GPL-3.0).
 */

typedef void (*PowerCallback)(void *argument);

extern int D_001CDA88;                  /* below 0: not started */
extern PowerCallback D_0028EC08;
extern void *D_0028EC0C;
extern void *D_0028EC10;
extern int func_001831B0(void);
extern int func_0019A4F0(void);
extern int func_0019A540(void);

/* Stores the global pointer, which C cannot name. */
static __inline__ void EeStoreGp(void **p)
{
    __asm__ __volatile__("sw $28,%0" : "=m"(*p));
}

PowerCallback func_001830D8(PowerCallback callback, void *argument)
{
    PowerCallback previous;
    int enabled;

    if (D_001CDA88 < 0) func_001831B0();
    enabled = func_0019A4F0();
    previous = D_0028EC08;
    D_0028EC10 = argument;
    D_0028EC08 = callback;
    EeStoreGp(&D_0028EC0C);
    if (enabled) func_0019A540();
    return previous;
}

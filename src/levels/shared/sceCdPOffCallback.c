/* sceCdPOffCallback -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the function that is called when the power button is pressed, its argument
 * and the global pointer of the caller. The first call registers the handler for
 * the event. Returns the function set before.
 *
 * Adapted from OpenRAC/rac4-decomp, src/core/001370F8.c (GPL-3.0).
 */

/* Stores the global pointer, which C cannot name, in memory. */
static __inline__ void EeStoreGp(void **p)
{
    __asm__ __volatile__("sw $28,%0" : "=m"(*p));
}

/* Loads the global pointer from memory and returns its old value; C cannot name the register. */
static __inline__ void *EeSwapInGp(void **p)
{
    void *old;

    __asm__ __volatile__("move %0,$28\n\tlw $28,%1" : "=&r"(old) : "m"(*p));
    return old;
}

/* Sets the global pointer, which C cannot name. */
static __inline__ void EeSetGp(void *p)
{
    __asm__ __volatile__("move $28,%0" : : "r"(p) : "memory");
}

extern int DIntr(void);
extern int EIntr(void);
extern int func_FE_0D3818(void);
extern int D_FE_0010AA88;
extern int D_FE_0010AA64;
extern void (*D_FE_00256208)(void *);
extern void *D_FE_0025620C;
extern void *D_FE_00256210;

void *sceCdPOffCallback(void (*callback)(void *), void *argument)
{
    void *previous;
    int enabled;

    if (D_FE_0010AA88 < 0) {
        func_FE_0D3818();
    }
    enabled = DIntr();
    previous = D_FE_00256208;
    D_FE_00256210 = argument;
    D_FE_00256208 = callback;
    EeStoreGp(&D_FE_0025620C);
    if (enabled != 0) {
        EIntr();
    }
    return previous;
}

/* Handler of the event: calls the function unless the disc library is being set up. */
static void func_FE_0D37C0(void)
{
    void (*callback)(void *) = D_FE_00256208;

    if (callback != 0 && D_FE_0010AA64 == 0) {
        void *savedGp = EeSwapInGp(&D_FE_0025620C);

        callback(D_FE_00256210);
        EeSetGp(savedGp);
    }
}

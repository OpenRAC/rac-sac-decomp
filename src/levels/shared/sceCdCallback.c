/* sceCdCallback -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the function that is called when a disc command is complete and keeps the
 * global pointer of the caller for it. Returns the function set before, or 0 when
 * a command still runs.
 *
 * Adapted from OpenRAC/rac4-decomp, src/core/00136DA8.c (GPL-3.0).
 */

/* Stores the global pointer, which C cannot name, in memory. */
static __inline__ void EeStoreGp(void **p)
{
    __asm__ __volatile__("sw $28,%0" : "=m"(*p));
}

extern int sceCdSync(int mode);
extern int DIntr(void);
extern int EIntr(void);
extern void *D_FE_00256200;
extern void *D_FE_00256204;

void *sceCdCallback(void *callback)
{
    void *previous;
    int enabled;

    if (sceCdSync(1) != 0) {
        return 0;
    }
    enabled = DIntr();
    previous = D_FE_00256200;
    D_FE_00256200 = callback;
    EeStoreGp(&D_FE_00256204);
    if (enabled != 0) {
        EIntr();
    }
    return previous;
}

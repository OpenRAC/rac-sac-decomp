/* free -- 72 bytes.
 *
 * A function of the boot executable at 0x00187828; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/free.c.
 */

/* newlib free: lock, func_0018CF90 on the impure reent, unlock. Retail . */
extern void *D_001CF8E4;
extern void __malloc_lock(void *reent);
extern void __malloc_unlock(void *reent);
extern void func_0018CF90(void *reent, void *p);

void free(void *p)
{
    __malloc_lock(D_001CF8E4);
    func_0018CF90(D_001CF8E4, p);
    __malloc_unlock(D_001CF8E4);
}

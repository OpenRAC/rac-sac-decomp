/* __eh_alloc -- 40 bytes.
 *
 * A function of the boot executable at 0x00117060; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * rac5-sm-decomp names this body __eh_alloc.
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__eh_alloc.c.
 */

extern void *malloc(unsigned int size);
extern void terminate__Fv(void) __attribute__((noreturn));

void *__eh_alloc(unsigned int size) {
    void *p = malloc(size);
    if (p == 0)
        terminate__Fv();
    return p;
}

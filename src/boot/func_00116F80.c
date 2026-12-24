/* func_00116F80 -- 24 bytes.
 *
 * A function of the boot executable at 0x00116F80; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the current terminate handler, which D_001B1E90 holds. The handler
 * does not return.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/terminate__Fv.c.
 */

extern void (*D_001B1E90)(void) __attribute__((noreturn));

void func_00116F80(void) {
    D_001B1E90();
}

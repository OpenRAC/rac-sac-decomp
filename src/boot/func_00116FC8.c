/* func_00116FC8 -- 24 bytes.
 *
 * A function of the boot executable at 0x00116FC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the current handler for unexpected exceptions, which D_001B2488
 * holds. The handler does not return.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/terminate__Fv.c.
 */

extern void (*D_001B2488)(void) __attribute__((noreturn));

void func_00116FC8(void) {
    D_001B2488();
}

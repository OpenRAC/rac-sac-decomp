/* func_00115FC0 -- 36 bytes.
 *
 * A function of the boot executable at 0x00115FC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the current terminate handler, which D_001B1E90 holds.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__terminate.c.
 */

extern void (*D_001B1E90)(void);

void func_00115FC0(void) {
    D_001B1E90();
}

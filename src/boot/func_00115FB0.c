/* func_00115FB0 -- 16 bytes.
 *
 * A function of the boot executable at 0x00115FB0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Default handler for the end of a program with an unhandled exception: it
 * aborts the program and does not return.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/__default_terminate.c.
 */

extern void func_00187680(void) __attribute__((noreturn));

void func_00115FB0(void)
{
    func_00187680();
}

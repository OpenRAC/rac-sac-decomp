/* func_00187680 -- 16 bytes.
 *
 * A function of the boot executable at 0x00187680; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Ends the program with status 1. Does not return.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/abort.c.
 */

extern void func_00100248(int status) __attribute__((noreturn));

void func_00187680(void)
{
    func_00100248(1);
}

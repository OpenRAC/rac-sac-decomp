/* func_001638C8 -- 28 bytes.
 *
 * A function of the boot executable at 0x001638C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00168900 with its own two arguments and a third argument of 0 and
 * returns the result.
 */

extern int func_00168900(int first, int second, int third);

int func_001638C8(int first, int second)
{
    return func_00168900(first, second, 0);
}

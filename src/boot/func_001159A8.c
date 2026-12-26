/* func_001159A8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001159A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the fourth argument if func_00115900 succeeds, zero otherwise.
 */

extern int func_00115900(int *left, int *right);

int func_001159A8(int *left, int *right, int unused, int value)
{
    return func_00115900(left, right) ? value : 0;
}

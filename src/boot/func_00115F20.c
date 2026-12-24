/* func_00115F20 -- 32 bytes.
 *
 * A function of the boot executable at 0x00115F20; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Tests whether two objects differ: returns the opposite of func_00115900.
 */

extern int func_00115900(int *left, int *right);

int func_00115F20(int *left, int *right)
{
    int result = func_00115900(left, right);
    return result ^ 1;
}

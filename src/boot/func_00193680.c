/* func_00193680 -- 40 bytes.
 *
 * A function of the boot executable at 0x00193680; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Output function of scePrintf: passes every character except the final zero to
 * func_001925C0 and returns 1. The first two parameters are not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED32C0.c.
 */

extern void func_001925C0(int ch);

int func_00193680(void *context, unsigned int *remaining, int ch)
{
    if (ch != 0)
        func_001925C0(ch);
    return 1;
}

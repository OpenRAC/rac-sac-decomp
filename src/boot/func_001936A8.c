/* func_001936A8 -- 40 bytes.
 *
 * A function of the boot executable at 0x001936A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Output function of func_00193890: passes every character except the final zero
 * to func_00192670 and returns 1. The first two parameters are not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED32E8.c.
 */

extern void func_00192670(int ch);

int func_001936A8(void *context, unsigned int *remaining, int ch)
{
    if (ch != 0)
        func_00192670(ch);
    return 1;
}

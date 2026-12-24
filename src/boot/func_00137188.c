/* func_00137188 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137188; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the first argument is null. Otherwise returns the result of
 * func_0013CF00, called with the first argument and
 * three further arguments, all unchanged.
 */

extern int func_0013CF00(void *object, int arg1, int arg2, int arg3);

int func_00137188(void *object, int arg1, int arg2, int arg3)
{
    if (object == 0)
        return 37;
    return func_0013CF00(object, arg1, arg2, arg3);
}

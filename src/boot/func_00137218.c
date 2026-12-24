/* func_00137218 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137218; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the first argument is null. Otherwise returns the result of
 * func_0013CFE0, called with the first argument and
 * four further arguments, all unchanged.
 */

extern int func_0013CFE0(void *object, int arg1, int arg2, int *arg3, void *arg4);

int func_00137218(void *object, int arg1, int arg2, int *arg3, void *arg4)
{
    if (object == 0)
        return 37;
    return func_0013CFE0(object, arg1, arg2, arg3, arg4);
}

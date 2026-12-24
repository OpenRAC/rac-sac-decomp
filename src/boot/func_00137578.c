/* func_00137578 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137578; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the first argument is null. Otherwise returns the result of
 * func_0014DFD8, called with the first argument and
 * four further arguments, all unchanged.
 */

extern int func_0014DFD8(void *object, void *arg1, void *arg2, int *arg3, void *arg4);

int func_00137578(void *object, void *arg1, void *arg2, int *arg3, void *arg4)
{
    if (object == 0)
        return 37;
    return func_0014DFD8(object, arg1, arg2, arg3, arg4);
}

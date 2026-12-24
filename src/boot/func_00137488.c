/* func_00137488 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137488; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the first argument is null. Otherwise returns the result of
 * func_0014DE88, called with the first argument and
 * one further argument, all unchanged.
 */

extern int func_0014DE88(void *object, int *arg1);

int func_00137488(void *object, int *arg1)
{
    if (object == 0)
        return 37;
    return func_0014DE88(object, arg1);
}

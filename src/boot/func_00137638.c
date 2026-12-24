/* func_00137638 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137638; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the first argument is null. Otherwise returns the result of
 * func_00145698, called with the first argument and
 * one further argument, all unchanged.
 */

extern int func_00145698(void *object, int arg1);

int func_00137638(void *object, int arg1)
{
    if (object == 0)
        return 37;
    return func_00145698(object, arg1);
}

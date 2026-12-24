/* func_00137608 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137608; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the first argument is null. Otherwise returns the result of
 * func_00145638, called with the first argument and
 * two further arguments, all unchanged.
 */

extern int func_00145638(void *object, int arg1, int arg2);

int func_00137608(void *object, int arg1, int arg2)
{
    if (object == 0)
        return 37;
    return func_00145638(object, arg1, arg2);
}

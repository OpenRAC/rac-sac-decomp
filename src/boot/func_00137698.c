/* func_00137698 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137698; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the first argument is null. Otherwise returns the result of
 * func_00145728, called with the same argument.
 */

extern int func_00145728(void *object);

int func_00137698(void *object)
{
    if (object == 0)
        return 37;
    return func_00145728(object);
}

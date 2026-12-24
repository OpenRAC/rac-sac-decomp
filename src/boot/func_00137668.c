/* func_00137668 -- 48 bytes.
 *
 * A function of the boot executable at 0x00137668; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the first argument is null. Otherwise returns the result of
 * func_001456D8, called with the first argument and with the two others
 * reduced to 0 or 1.
 */

extern int func_001456D8(void *object, int arg1, int arg2);

int func_00137668(void *object, int arg1, int arg2)
{
    if (object == 0)
        return 37;
    return func_001456D8(object, arg1 != 0, arg2 != 0);
}

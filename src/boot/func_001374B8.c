/* func_001374B8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001374B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the first argument is null. Otherwise returns the result of
 * func_0014DEC8, called with the first argument and
 * two further arguments, all unchanged.
 */

extern int func_0014DEC8(void *object, int arg1, void **arg2);

int func_001374B8(void *object, int arg1, void **arg2)
{
    if (object == 0)
        return 37;
    return func_0014DEC8(object, arg1, arg2);
}

/* func_001373C8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001373C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the first argument is null. Otherwise returns the result of
 * func_0014DD88, called with the first argument and
 * the float argument, all unchanged.
 */

extern int func_0014DD88(void *object, float value);

int func_001373C8(void *object, float value)
{
    if (object == 0)
        return 37;
    return func_0014DD88(object, value);
}

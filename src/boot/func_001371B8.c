/* func_001371B8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001371B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the first argument is null. Otherwise returns the result of
 * func_0013CF60, called with the first argument and
 * one further argument, all unchanged.
 */

extern int func_0013CF60(void *object, int arg1);

int func_001371B8(void *object, int arg1)
{
    if (object == 0)
        return 37;
    return func_0013CF60(object, arg1);
}

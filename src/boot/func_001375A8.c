/* func_001375A8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001375A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the first argument is null. Otherwise returns the result of
 * func_001455A8, called with the same argument.
 */

extern int func_001455A8(void *object);

int func_001375A8(void *object)
{
    if (object == 0)
        return 37;
    return func_001455A8(object);
}

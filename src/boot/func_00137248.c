/* func_00137248 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137248; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the first argument is null. Otherwise returns the result of
 * func_0014DB98, called with the same argument.
 */

extern int func_0014DB98(void *object);

int func_00137248(void *object)
{
    if (object == 0)
        return 37;
    return func_0014DB98(object);
}

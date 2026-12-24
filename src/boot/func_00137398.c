/* func_00137398 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137398; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the first argument is null. Otherwise returns the result of
 * func_0014DD48, called with the first argument and
 * one further argument, all unchanged.
 */

extern int func_0014DD48(void *object, float *arg1);

int func_00137398(void *object, float *arg1)
{
    if (object == 0)
        return 37;
    return func_0014DD48(object, arg1);
}

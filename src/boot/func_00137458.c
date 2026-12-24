/* func_00137458 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137458; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the first argument is null. Otherwise returns the result of
 * func_0014DE38, called with the first argument and
 * two further arguments, all unchanged.
 */

extern int func_0014DE38(void *object, char *arg1, int arg2);

int func_00137458(void *object, char *arg1, int arg2)
{
    if (object == 0)
        return 37;
    return func_0014DE38(object, arg1, arg2);
}

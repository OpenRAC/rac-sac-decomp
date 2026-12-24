/* func_00135650 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135650; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the object and the argument on to func_0014C638 and returns
 * its result; without an object, returns 37.
 */

extern int func_0014C638(void *object, int a);

int func_00135650(void *object, int a)
{
    if (!object)
        return 37;
    return func_0014C638(object, a);
}

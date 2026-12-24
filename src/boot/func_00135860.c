/* func_00135860 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135860; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the object and the arguments on to func_0014CC18 and returns
 * its result; without an object, returns 37.
 */

extern int func_0014CC18(void *object, int a, int b);

int func_00135860(void *object, int a, int b)
{
    if (!object)
        return 37;
    return func_0014CC18(object, a, b);
}

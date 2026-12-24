/* func_00135950 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135950; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the object and the arguments on to func_0014CE70 and returns
 * its result; without an object, returns 37.
 */

extern int func_0014CE70(void *object, int a, int b);

int func_00135950(void *object, int a, int b)
{
    if (!object)
        return 37;
    return func_0014CE70(object, a, b);
}

/* func_001359E0 -- 44 bytes.
 *
 * A function of the boot executable at 0x001359E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the object and the argument on to func_0014CFF8 and returns
 * its result; without an object, returns 37.
 */

extern int func_0014CFF8(void *object, int a);

int func_001359E0(void *object, int a)
{
    if (!object)
        return 37;
    return func_0014CFF8(object, a);
}

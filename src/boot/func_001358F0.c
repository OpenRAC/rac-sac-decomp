/* func_001358F0 -- 44 bytes.
 *
 * A function of the boot executable at 0x001358F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the object and the arguments on to func_0014CD80 and returns
 * its result; without an object, returns 37.
 */

extern int func_0014CD80(void *object, int a, int b);

int func_001358F0(void *object, int a, int b)
{
    if (!object)
        return 37;
    return func_0014CD80(object, a, b);
}

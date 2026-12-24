/* func_001356B0 -- 44 bytes.
 *
 * A function of the boot executable at 0x001356B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the object and the arguments on to func_0014C740 and returns
 * its result; without an object, returns 37.
 */

extern int func_0014C740(void *object, int a, int b, int c, int d);

int func_001356B0(void *object, int a, int b, int c, int d)
{
    if (!object)
        return 37;
    return func_0014C740(object, a, b, c, d);
}

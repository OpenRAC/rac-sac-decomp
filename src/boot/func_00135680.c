/* func_00135680 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135680; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the object and the arguments on to func_0014C688 and returns
 * its result; without an object, returns 37.
 */

extern int func_0014C688(void *object, int a, int b, int c, int d, int e, int f);

int func_00135680(void *object, int a, int b, int c, int d, int e, int f)
{
    if (!object)
        return 37;
    return func_0014C688(object, a, b, c, d, e, f);
}

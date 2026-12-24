/* func_00135830 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135830; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the object and the arguments on to func_0014CB90 and returns
 * its result; without an object, returns 37.
 */

extern int func_0014CB90(void *object, int a, int b, int c);

int func_00135830(void *object, int a, int b, int c)
{
    if (!object)
        return 37;
    return func_0014CB90(object, a, b, c);
}

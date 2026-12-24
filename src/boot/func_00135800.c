/* func_00135800 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135800; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the object and the arguments on to func_0014CB08 and returns
 * its result; without an object, returns 37.
 */

extern int func_0014CB08(void *object, float a, float b, float c);

int func_00135800(void *object, float a, float b, float c)
{
    if (!object)
        return 37;
    return func_0014CB08(object, a, b, c);
}

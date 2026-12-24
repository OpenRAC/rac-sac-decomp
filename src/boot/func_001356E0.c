/* func_001356E0 -- 44 bytes.
 *
 * A function of the boot executable at 0x001356E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the object and the arguments on to func_0014C7D8 and returns
 * its result; without an object, returns 37. The place of the integer among
 * the floats cannot be seen in the code; the source of func_0014C7D8 has the same.
 */

extern int func_0014C7D8(void *object, float a, float b, float c, int d);

int func_001356E0(void *object, float a, float b, float c, int d)
{
    if (!object)
        return 37;
    return func_0014C7D8(object, a, b, c, d);
}

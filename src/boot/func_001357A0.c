/* func_001357A0 -- 44 bytes.
 *
 * A function of the boot executable at 0x001357A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the object and the arguments on to func_0014CA18 and returns
 * its result; without an object, returns 37.
 */

extern int func_0014CA18(void *object, float a, float b);

int func_001357A0(void *object, float a, float b)
{
    if (!object)
        return 37;
    return func_0014CA18(object, a, b);
}

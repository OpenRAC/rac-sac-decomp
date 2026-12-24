/* func_001357D0 -- 44 bytes.
 *
 * A function of the boot executable at 0x001357D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the object and the arguments on to func_0014CA90 and returns
 * its result; without an object, returns 37.
 */

extern int func_0014CA90(void *object, int a, int b);

int func_001357D0(void *object, int a, int b)
{
    if (!object)
        return 37;
    return func_0014CA90(object, a, b);
}

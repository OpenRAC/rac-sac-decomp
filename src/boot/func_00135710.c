/* func_00135710 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135710; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the object and the arguments on to func_0014C870 and returns
 * its result; without an object, returns 37.
 */

extern int func_0014C870(void *object, int a, int b, int c, int d);

int func_00135710(void *object, int a, int b, int c, int d)
{
    if (!object)
        return 37;
    return func_0014C870(object, a, b, c, d);
}

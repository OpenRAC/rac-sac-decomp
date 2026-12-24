/* func_00135620 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135620; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the object on to func_0014C5F8 and returns
 * its result; without an object, returns 37.
 */

extern int func_0014C5F8(void *object);

int func_00135620(void *object)
{
    if (!object)
        return 37;
    return func_0014C5F8(object);
}

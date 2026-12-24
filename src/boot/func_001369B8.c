/* func_001369B8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001369B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its arguments on to func_0013C318 and returns the result of that
 * call. Returns the error code 37 for the handle 0.
 */

extern int func_0013C318(unsigned int handle, int *value, int arg2, int arg3);

int func_001369B8(unsigned int handle, int *value, int arg2, int arg3)
{
    if (!handle) return 37;
    return func_0013C318(handle, value, arg2, arg3);
}

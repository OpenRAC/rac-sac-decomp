/* func_00136988 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136988; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its arguments on to func_0013C2A0 and returns the result of that
 * call. Returns the error code 37 for the handle 0.
 */

extern int func_0013C2A0(unsigned int handle, int *value, int arg2, int arg3, int arg4);

int func_00136988(unsigned int handle, int *value, int arg2, int arg3, int arg4)
{
    if (!handle) return 37;
    return func_0013C2A0(handle, value, arg2, arg3, arg4);
}

/* func_00136858 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136858; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its arguments on to func_0013C130 and returns the result of that
 * call. Returns the error code 37 for the handle 0.
 */

extern int func_0013C130(unsigned int handle, void *arg1, void *arg2);

int func_00136858(unsigned int handle, void *arg1, void *arg2)
{
    if (!handle) return 37;
    return func_0013C130(handle, arg1, arg2);
}

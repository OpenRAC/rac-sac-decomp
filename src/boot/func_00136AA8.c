/* func_00136AA8 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136AA8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its arguments on to func_0013C490 and returns the result of that
 * call. Returns the error code 37 for the handle 0.
 */

extern int func_0013C490(unsigned int handle, int *value);

int func_00136AA8(unsigned int handle, int *value)
{
    if (!handle) return 37;
    return func_0013C490(handle, value);
}

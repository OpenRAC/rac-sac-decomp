/* func_00136738 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136738; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its arguments on to func_0013BF90 and returns the result of that
 * call. Returns the error code 37 for the handle 0.
 */

extern int func_0013BF90(unsigned int handle, float *value);

int func_00136738(unsigned int handle, float *value)
{
    if (!handle) return 37;
    return func_0013BF90(handle, value);
}

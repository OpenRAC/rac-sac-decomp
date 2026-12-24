/* func_00136208 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136208; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle, an array of floats and its length to
 * func_0013B720. Returns 37 for a handle of 0.
 */

extern int func_0013B720(unsigned int handle, float *values, int count);

int func_00136208(unsigned int handle, float *values, int count)
{
    if (!handle) return 37;
    return func_0013B720(handle, values, count);
}

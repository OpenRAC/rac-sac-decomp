/* func_001361A8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001361A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle, an index, an array of floats and its length to
 * func_0013B668. Returns 37 for a handle of 0.
 */

extern int func_0013B668(unsigned int handle, int index, float *values,
    int count);

int func_001361A8(unsigned int handle, int index, float *values, int count)
{
    if (!handle) return 37;
    return func_0013B668(handle, index, values, count);
}

/* func_001366D8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001366D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its arguments on to func_0013BEF0 and returns the result of that
 * call. Returns the error code 37 for the handle 0.
 */

extern int func_0013BEF0(unsigned int handle, float *first, float *second);

int func_001366D8(unsigned int handle, float *first, float *second)
{
    if (!handle) return 37;
    return func_0013BEF0(handle, first, second);
}

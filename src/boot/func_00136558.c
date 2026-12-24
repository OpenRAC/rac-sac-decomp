/* func_00136558 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136558; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and the places for two floats to func_0013BC20.
 * Returns 37 for a handle of 0.
 */

extern int func_0013BC20(unsigned int handle, float *out1, float *out2);

int func_00136558(unsigned int handle, float *out1, float *out2)
{
    if (!handle) return 37;
    return func_0013BC20(handle, out1, out2);
}

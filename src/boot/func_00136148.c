/* func_00136148 -- 48 bytes.
 *
 * A function of the boot executable at 0x00136148; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and the places for eight floats to func_0013B518.
 * Returns 37 for a handle of 0.
 */

extern int func_0013B518(unsigned int handle, float *out1, float *out2,
    float *out3, float *out4, float *out5, float *out6, float *out7,
    float *out8);

int func_00136148(unsigned int handle, float *out1, float *out2, float *out3,
    float *out4, float *out5, float *out6, float *out7, float *out8)
{
    if (!handle) return 37;
    return func_0013B518(handle, out1, out2, out3, out4, out5, out6, out7,
        out8);
}

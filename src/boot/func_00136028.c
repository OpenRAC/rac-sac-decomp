/* func_00136028 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136028; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and the place for a float to func_0013B2C8.
 * Returns 37 for a handle of 0.
 */

extern int func_0013B2C8(unsigned int handle, float *out);

int func_00136028(unsigned int handle, float *out)
{
    if (!handle) return 37;
    return func_0013B2C8(handle, out);
}

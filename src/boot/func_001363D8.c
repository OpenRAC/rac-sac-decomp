/* func_001363D8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001363D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and a float to func_0013B9B0. Returns 37 for a
 * handle of 0.
 */

extern int func_0013B9B0(unsigned int handle, float value);

int func_001363D8(unsigned int handle, float value)
{
    if (!handle) return 37;
    return func_0013B9B0(handle, value);
}

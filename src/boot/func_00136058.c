/* func_00136058 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136058; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and a float to func_0013B310. Returns 37 for a
 * handle of 0.
 */

extern int func_0013B310(unsigned int handle, float value);

int func_00136058(unsigned int handle, float value)
{
    if (!handle) return 37;
    return func_0013B310(handle, value);
}

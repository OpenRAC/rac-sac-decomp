/* func_00136238 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136238; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and a flag to func_0013B778, the flag reduced to
 * 0 or 1. Returns 37 for a handle of 0.
 */

extern int func_0013B778(unsigned int handle, int flag);

int func_00136238(unsigned int handle, int flag)
{
    if (!handle) return 37;
    return func_0013B778(handle, flag != 0);
}

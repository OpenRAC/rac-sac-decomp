/* func_00135FF8 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135FF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and a float to func_0013B288. Returns 37 for a
 * handle of 0.
 */

extern int func_0013B288(unsigned int handle, float value);

int func_00135FF8(unsigned int handle, float value)
{
    if (!handle) return 37;
    return func_0013B288(handle, value);
}

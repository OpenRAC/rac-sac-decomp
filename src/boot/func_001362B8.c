/* func_001362B8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001362B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and an unsigned value to func_0013B800.
 * Returns 37 for a handle of 0.
 */

extern int func_0013B800(unsigned int handle, unsigned int value);

int func_001362B8(unsigned int handle, unsigned int value)
{
    if (!handle) return 37;
    return func_0013B800(handle, value);
}

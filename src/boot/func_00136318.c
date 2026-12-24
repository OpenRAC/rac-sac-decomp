/* func_00136318 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136318; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and two integers to func_0013B888. Returns 37 for
 * a handle of 0.
 */

extern int func_0013B888(unsigned int handle, unsigned int value,
    unsigned int unit);

int func_00136318(unsigned int handle, unsigned int value, unsigned int unit)
{
    if (!handle) return 37;
    return func_0013B888(handle, value, unit);
}

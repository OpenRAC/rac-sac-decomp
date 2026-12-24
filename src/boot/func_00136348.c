/* func_00136348 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136348; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle, the place for an integer and a further integer
 * to func_0013B8D8. Returns 37 for a handle of 0.
 */

extern int func_0013B8D8(unsigned int handle, unsigned int *out,
    unsigned int unit);

int func_00136348(unsigned int handle, unsigned int *out, unsigned int unit)
{
    if (!handle) return 37;
    return func_0013B8D8(handle, out, unit);
}

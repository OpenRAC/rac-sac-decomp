/* func_001362E8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001362E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and the place for an integer to func_0013B840.
 * Returns 37 for a handle of 0.
 */

extern int func_0013B840(unsigned int handle, int *out);

int func_001362E8(unsigned int handle, int *out)
{
    if (!handle) return 37;
    return func_0013B840(handle, out);
}

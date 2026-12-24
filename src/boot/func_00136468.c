/* func_00136468 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136468; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and the place for a second word to func_0013BA78.
 * Returns 37 for a handle of 0.
 */

extern int func_0013BA78(unsigned int handle, int *out);

int func_00136468(unsigned int handle, int *out)
{
    if (!handle) return 37;
    return func_0013BA78(handle, out);
}

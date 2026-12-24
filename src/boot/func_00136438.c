/* func_00136438 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136438; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and a second word to func_0013BA38. Returns 37
 * for a handle of 0.
 */

extern int func_0013BA38(unsigned int handle, int value);

int func_00136438(unsigned int handle, int value)
{
    if (!handle) return 37;
    return func_0013BA38(handle, value);
}

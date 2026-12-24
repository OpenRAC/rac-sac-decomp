/* func_00136498 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136498; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and an integer to func_0013BAC0. Returns 37 for a
 * handle of 0.
 */

extern int func_0013BAC0(unsigned int handle, int value);

int func_00136498(unsigned int handle, int value)
{
    if (!handle) return 37;
    return func_0013BAC0(handle, value);
}

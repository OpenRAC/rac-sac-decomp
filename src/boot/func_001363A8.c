/* func_001363A8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001363A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and an integer to func_0013B970. Returns 37 for a
 * handle of 0.
 */

extern int func_0013B970(unsigned int handle, int value);

int func_001363A8(unsigned int handle, int value)
{
    if (!handle) return 37;
    return func_0013B970(handle, value);
}

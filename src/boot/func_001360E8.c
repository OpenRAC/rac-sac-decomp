/* func_001360E8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001360E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle, an integer and the places for two results to
 * func_0013B3F8. Returns 37 for a handle of 0.
 */

extern int func_0013B3F8(unsigned int handle, int kind, int *first,
    int *second);

int func_001360E8(unsigned int handle, int kind, int *first, int *second)
{
    if (!handle) return 37;
    return func_0013B3F8(handle, kind, first, second);
}

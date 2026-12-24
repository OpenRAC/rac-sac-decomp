/* func_001360B8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001360B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and three integers to func_0013B398. Returns 37
 * for a handle of 0.
 */

extern int func_0013B398(unsigned int handle, int kind, int arg2, int arg3);

int func_001360B8(unsigned int handle, int kind, int arg2, int arg3)
{
    if (!handle) return 37;
    return func_0013B398(handle, kind, arg2, arg3);
}

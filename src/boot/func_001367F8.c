/* func_001367F8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001367F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its arguments on to func_0013C0A0 and returns the result of that
 * call. Returns the error code 37 for the handle 0.
 */

extern int func_0013C0A0(unsigned int handle, float *value);

int func_001367F8(unsigned int handle, float *value)
{
    if (!handle) return 37;
    return func_0013C0A0(handle, value);
}

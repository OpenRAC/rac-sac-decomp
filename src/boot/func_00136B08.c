/* func_00136B08 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136B08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its arguments on to func_0013C548 and returns the result of that
 * call. Returns the error code 37 for the handle 0.
 */

extern int func_0013C548(unsigned int handle, unsigned int *value, unsigned int unit, unsigned int *value2, unsigned int unit2);

int func_00136B08(unsigned int handle, unsigned int *value, unsigned int unit, unsigned int *value2, unsigned int unit2)
{
    if (!handle) return 37;
    return func_0013C548(handle, value, unit, value2, unit2);
}

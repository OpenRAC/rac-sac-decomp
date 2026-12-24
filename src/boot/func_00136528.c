/* func_00136528 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136528; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and two floats to func_0013BBD0. Returns 37 for a
 * handle of 0.
 */

extern int func_0013BBD0(unsigned int handle, float value1, float value2);

int func_00136528(unsigned int handle, float value1, float value2)
{
    if (!handle) return 37;
    return func_0013BBD0(handle, value1, value2);
}

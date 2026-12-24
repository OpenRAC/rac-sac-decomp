/* func_00136118 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136118; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and eight floats to func_0013B468. Returns 37 for
 * a handle of 0.
 */

extern int func_0013B468(unsigned int handle, float value1, float value2,
    float value3, float value4, float value5, float value6, float value7,
    float value8);

int func_00136118(unsigned int handle, float value1, float value2,
    float value3, float value4, float value5, float value6, float value7,
    float value8)
{
    if (!handle) return 37;
    return func_0013B468(handle, value1, value2, value3, value4, value5,
        value6, value7, value8);
}

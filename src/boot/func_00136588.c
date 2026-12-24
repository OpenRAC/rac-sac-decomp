/* func_00136588 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136588; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and three floats to func_0013BC80. Returns 37 for
 * a handle of 0.
 */

extern int func_0013BC80(unsigned int handle, float value1, float value2,
    float value3);

int func_00136588(unsigned int handle, float value1, float value2,
    float value3)
{
    if (!handle) return 37;
    return func_0013BC80(handle, value1, value2, value3);
}

/* func_00136268 -- 76 bytes.
 *
 * A function of the boot executable at 0x00136268; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads a flag through func_0013B7B8 and stores it as 0 or 1 when a place for
 * it was given. Returns the result of that call, or 37 for a handle of 0.
 */

extern int func_0013B7B8(unsigned int handle, int *out);

int func_00136268(unsigned int handle, int *out)
{
    int flag;
    int result;
    if (!handle) return 37;
    result = func_0013B7B8(handle, &flag);
    if (out) *out = flag != 0;
    return result;
}

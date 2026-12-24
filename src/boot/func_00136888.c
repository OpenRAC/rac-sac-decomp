/* func_00136888 -- 76 bytes.
 *
 * A function of the boot executable at 0x00136888; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads a value for a handle through func_0013C180, stores in *result
 * whether it is not zero, if there is a place for it, and returns the error
 * code of that call. Returns the error code 37 for the handle 0.
 */

extern int func_0013C180(unsigned int handle, int *value);

int func_00136888(unsigned int handle, int *result)
{
    int value;
    int error;
    if (!handle) return 37;
    error = func_0013C180(handle, &value);
    if (result) *result = value != 0;
    return error;
}

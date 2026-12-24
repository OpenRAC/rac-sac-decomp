/* func_00136CE8 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136CE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013C840 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013C840(void *handle, float value1, float value2);

int func_00136CE8(void *handle, float value1, float value2)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013C840(handle, value1, value2);
}

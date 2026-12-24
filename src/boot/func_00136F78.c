/* func_00136F78 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136F78; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013CB60 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013CB60(void *handle, float value1, float value2,
        float value3, float value4, float value5, float value6, float value7,
        float value8);

int func_00136F78(void *handle, float value1, float value2, float value3,
        float value4, float value5, float value6, float value7, float value8)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013CB60(handle, value1, value2, value3, value4, value5,
        value6, value7, value8);
}

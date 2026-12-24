/* func_00136E88 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136E88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013CA10 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013CA10(void *handle, float value);

int func_00136E88(void *handle, float value)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013CA10(handle, value);
}

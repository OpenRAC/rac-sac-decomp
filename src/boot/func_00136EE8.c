/* func_00136EE8 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136EE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013CA90 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013CA90(void *handle, float value);

int func_00136EE8(void *handle, float value)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013CA90(handle, value);
}

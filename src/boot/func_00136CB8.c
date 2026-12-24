/* func_00136CB8 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136CB8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013C800 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013C800(void *handle, float *out);

int func_00136CB8(void *handle, float *out)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013C800(handle, out);
}

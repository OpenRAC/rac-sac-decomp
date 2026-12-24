/* func_00136C58 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136C58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013C780 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013C780(void *handle, float *out);

int func_00136C58(void *handle, float *out)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013C780(handle, out);
}

/* func_00136E58 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136E58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013C9E0 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013C9E0(void *handle);

int func_00136E58(void *handle)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013C9E0(handle);
}

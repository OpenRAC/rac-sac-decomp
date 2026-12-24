/* func_00136BC8 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136BC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013C6D0 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013C6D0(void *handle);

int func_00136BC8(void *handle)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013C6D0(handle);
}

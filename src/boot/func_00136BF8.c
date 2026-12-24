/* func_00136BF8 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136BF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013C700 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013C700(void *handle, void **out);

int func_00136BF8(void *handle, void **out)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013C700(handle, out);
}

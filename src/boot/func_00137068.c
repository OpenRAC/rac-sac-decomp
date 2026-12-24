/* func_00137068 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137068; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013CD20 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013CD20(void *handle, void **out);

int func_00137068(void *handle, void **out)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013CD20(handle, out);
}

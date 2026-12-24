/* func_00137038 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137038; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013CCE0 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013CCE0(void *handle, void **out);

int func_00137038(void *handle, void **out)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013CCE0(handle, out);
}

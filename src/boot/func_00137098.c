/* func_00137098 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137098; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013CD60 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013CD60(void *handle, void *a1, void *a2);

int func_00137098(void *handle, void *a1, void *a2)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013CD60(handle, a1, a2);
}

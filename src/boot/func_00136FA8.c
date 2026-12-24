/* func_00136FA8 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136FA8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013CC10 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013CC10(void *handle, void *object);

int func_00136FA8(void *handle, void *object)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013CC10(handle, object);
}

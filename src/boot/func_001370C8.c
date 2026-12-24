/* func_001370C8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001370C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013CDB0 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013CDB0(void *handle, char *buffer, int size);

int func_001370C8(void *handle, char *buffer, int size)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013CDB0(handle, buffer, size);
}

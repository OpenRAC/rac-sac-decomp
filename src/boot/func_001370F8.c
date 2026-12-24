/* func_001370F8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001370F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013CE00 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013CE00(void *handle, int *out);

int func_001370F8(void *handle, int *out)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013CE00(handle, out);
}

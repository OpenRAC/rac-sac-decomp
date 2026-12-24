/* func_00137128 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137128; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013CE40 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013CE40(void *handle, int index, void **out);

int func_00137128(void *handle, int index, void **out)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013CE40(handle, index, out);
}

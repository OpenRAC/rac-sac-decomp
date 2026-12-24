/* func_00136E00 -- 84 bytes.
 *
 * A function of the boot executable at 0x00136E00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads a value of the handle with func_0013C9A0 and, when that succeeds and
 * an output pointer was given, stores there whether the value is nonzero.
 * Returns the result of the call; a null handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013C9A0(void *handle, int *out);

int func_00136E00(void *handle, int *out)
{
    int value;
    int result;

    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    result = func_0013C9A0(handle, &value);
    if (result == 0 && out) {
        *out = value != 0;
    }
    return result;
}

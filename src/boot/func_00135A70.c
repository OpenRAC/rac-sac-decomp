/* func_00135A70 -- 84 bytes.
 *
 * A function of the boot executable at 0x00135A70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Without a handle, returns error 37. Otherwise asks func_0014D160 for a value
 * and, if that succeeds and the caller gave a place for it, stores there whether
 * the value is not zero. Returns the result of the call.
 */

extern int func_0014D160(void *handle, int arg1, int arg2, int *value);

int func_00135A70(void *handle, int arg1, int arg2, int *out)
{
    int value;
    int result;

    if (handle == 0) {
        return 37;
    }
    result = func_0014D160(handle, arg1, arg2, &value);
    if (result == 0 && out != 0) {
        *out = value != 0;
    }
    return result;
}

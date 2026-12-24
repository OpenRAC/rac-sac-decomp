/* func_001377B8 -- 84 bytes.
 *
 * A function of the boot executable at 0x001377B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00145908, which
 * writes a value to a local. If that call returns a nonzero code, the code
 * is returned. If it returns 0 and an output pointer was given, the pointer
 * receives 1 or 0 for a nonzero or zero value.
 */

extern int func_00145908(void *handle, int *value);

int func_001377B8(void *handle, int *out)
{
    int value;
    int result;

    if (handle == 0) {
        return 37;
    }
    result = func_00145908(handle, &value);
    if (result == 0 && out != 0) {
        *out = value != 0;
    }
    return result;
}

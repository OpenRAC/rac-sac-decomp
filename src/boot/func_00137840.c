/* func_00137840 -- 84 bytes.
 *
 * A function of the boot executable at 0x00137840; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_001459C0, which
 * writes a value to a local. If that call returns a nonzero code, the code
 * is returned. If it returns 0 and an output pointer was given, the pointer
 * receives 1 or 0 for a nonzero or zero value.
 */

extern int func_001459C0(void *handle, int *value);

int func_00137840(void *handle, int *out)
{
    int value;
    int result;

    if (handle == 0) {
        return 37;
    }
    result = func_001459C0(handle, &value);
    if (result == 0 && out != 0) {
        *out = value != 0;
    }
    return result;
}

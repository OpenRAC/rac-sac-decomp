/* func_00135F48 -- 76 bytes.
 *
 * A function of the boot executable at 0x00135F48; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Without a handle, returns error 37. Otherwise asks func_0013B1B8 for a value
 * and, if the caller gave a place for it, stores there whether the value is not
 * zero, even when the call reports an error. Returns the result of the call.
 */

extern int func_0013B1B8(unsigned int handle, int *value);

int func_00135F48(unsigned int handle, int *out)
{
    int value;
    int result;

    if (handle == 0) {
        return 37;
    }
    result = func_0013B1B8(handle, &value);
    if (out != 0) {
        *out = value != 0;
    }
    return result;
}

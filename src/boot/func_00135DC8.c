/* func_00135DC8 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135DC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Without a handle, returns error 37. Otherwise passes the handle and the
 * other arguments to func_0014D958 and returns its result.
 */

extern int func_0014D958(void *handle, int arg1, float value);

int func_00135DC8(void *handle, int arg1, float value)
{
    if (handle == 0) {
        return 37;
    }
    return func_0014D958(handle, arg1, value);
}

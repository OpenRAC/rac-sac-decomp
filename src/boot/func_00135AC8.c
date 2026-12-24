/* func_00135AC8 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135AC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Without a handle, returns error 37. Otherwise passes the handle and the
 * other arguments to func_0014D1D0 and returns its result.
 */

extern int func_0014D1D0(void *handle, int arg1, int arg2, int arg3);

int func_00135AC8(void *handle, int arg1, int arg2, int arg3)
{
    if (handle == 0) {
        return 37;
    }
    return func_0014D1D0(handle, arg1, arg2, arg3);
}

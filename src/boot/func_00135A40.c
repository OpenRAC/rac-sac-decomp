/* func_00135A40 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135A40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Without a handle, returns error 37. Otherwise passes the handle and the
 * other arguments to func_0014D0D8 and returns its result.
 */

extern int func_0014D0D8(void *handle, int arg1, int arg2, int arg3);

int func_00135A40(void *handle, int arg1, int arg2, int arg3)
{
    if (handle == 0) {
        return 37;
    }
    return func_0014D0D8(handle, arg1, arg2, arg3);
}

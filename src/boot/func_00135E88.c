/* func_00135E88 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135E88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Without a handle, returns error 37. Otherwise passes the handle and the
 * other arguments to func_0014DB00 and returns its result.
 */

extern int func_0014DB00(void *handle, int arg1, int arg2, int arg3, int arg4);

int func_00135E88(void *handle, int arg1, int arg2, int arg3, int arg4)
{
    if (handle == 0) {
        return 37;
    }
    return func_0014DB00(handle, arg1, arg2, arg3, arg4);
}

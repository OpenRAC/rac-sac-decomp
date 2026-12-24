/* func_00135A10 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135A10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Without a handle, returns error 37. Otherwise passes the handle and the
 * other arguments to func_0014D060 and returns its result.
 */

extern int func_0014D060(void *handle, int arg1, int arg2);

int func_00135A10(void *handle, int arg1, int arg2)
{
    if (handle == 0) {
        return 37;
    }
    return func_0014D060(handle, arg1, arg2);
}

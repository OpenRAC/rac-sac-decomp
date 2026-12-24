/* func_00135B58 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135B58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Without a handle, returns error 37. Otherwise passes the handle and the
 * other argument to func_0014D328 and returns its result.
 */

extern int func_0014D328(void *handle, int arg1);

int func_00135B58(void *handle, int arg1)
{
    if (handle == 0) {
        return 37;
    }
    return func_0014D328(handle, arg1);
}

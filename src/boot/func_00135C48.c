/* func_00135C48 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135C48; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Without a handle, returns error 37. Otherwise passes the handle and the
 * other argument to func_0014D5B8 and returns its result.
 */

extern int func_0014D5B8(void *handle, int arg1);

int func_00135C48(void *handle, int arg1)
{
    if (handle == 0) {
        return 37;
    }
    return func_0014D5B8(handle, arg1);
}

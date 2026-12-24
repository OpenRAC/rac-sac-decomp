/* func_00135C78 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135C78; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Without a handle, returns error 37. Otherwise passes the handle and the
 * other argument to func_0014D620 and returns its result.
 */

extern int func_0014D620(void *handle, int arg1);

int func_00135C78(void *handle, int arg1)
{
    if (handle == 0) {
        return 37;
    }
    return func_0014D620(handle, arg1);
}

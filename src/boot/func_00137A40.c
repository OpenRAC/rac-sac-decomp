/* func_00137A40 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137A40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00145D78 with the
 * same arguments and returns its result.
 */

extern int func_00145D78(void *handle, int arg1, int arg2, int arg3,
                         int arg4, int arg5);

int func_00137A40(void *handle, int arg1, int arg2, int arg3,
                  int arg4, int arg5)
{
    if (handle == 0) {
        return 37;
    }
    return func_00145D78(handle, arg1, arg2, arg3, arg4, arg5);
}

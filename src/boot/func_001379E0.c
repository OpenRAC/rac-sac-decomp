/* func_001379E0 -- 44 bytes.
 *
 * A function of the boot executable at 0x001379E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00145C68 with the
 * same arguments and returns its result.
 */

extern int func_00145C68(void *handle, int arg1, int arg2, int arg3, int arg4,
                         int arg5, int arg6, int arg7);

int func_001379E0(void *handle, int arg1, int arg2, int arg3, int arg4,
                  int arg5, int arg6, int arg7)
{
    if (handle == 0) {
        return 37;
    }
    return func_00145C68(handle, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}

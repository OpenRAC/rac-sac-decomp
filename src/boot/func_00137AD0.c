/* func_00137AD0 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137AD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00145ED8 with the
 * same arguments and returns its result.
 */

extern int func_00145ED8(void *handle, int arg1, int arg2, int arg3, int arg4);

int func_00137AD0(void *handle, int arg1, int arg2, int arg3, int arg4)
{
    if (handle == 0) {
        return 37;
    }
    return func_00145ED8(handle, arg1, arg2, arg3, arg4);
}

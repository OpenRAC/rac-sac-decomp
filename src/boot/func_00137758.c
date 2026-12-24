/* func_00137758 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137758; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00145848 with the
 * same arguments and returns its result.
 */

extern int func_00145848(void *handle, int arg1, int arg2, int arg3);

int func_00137758(void *handle, int arg1, int arg2, int arg3)
{
    if (handle == 0) {
        return 37;
    }
    return func_00145848(handle, arg1, arg2, arg3);
}

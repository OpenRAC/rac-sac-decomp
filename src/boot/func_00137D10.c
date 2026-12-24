/* func_00137D10 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137D10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00148FA8 with the
 * same arguments and returns its result.
 */

extern int func_00148FA8(void *handle, int arg1, int arg2, int arg3, int arg4);

int func_00137D10(void *handle, int arg1, int arg2, int arg3, int arg4)
{
    if (handle == 0) {
        return 37;
    }
    return func_00148FA8(handle, arg1, arg2, arg3, arg4);
}

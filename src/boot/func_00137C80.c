/* func_00137C80 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137C80; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00148EC8 with the
 * same arguments and returns its result.
 */

extern int func_00148EC8(void *handle, int arg1, int arg2, int arg3);

int func_00137C80(void *handle, int arg1, int arg2, int arg3)
{
    if (handle == 0) {
        return 37;
    }
    return func_00148EC8(handle, arg1, arg2, arg3);
}

/* func_00137C20 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137C20; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00148E28 with the
 * same arguments and returns its result.
 */

extern int func_00148E28(void *handle, int arg1);

int func_00137C20(void *handle, int arg1)
{
    if (handle == 0) {
        return 37;
    }
    return func_00148E28(handle, arg1);
}

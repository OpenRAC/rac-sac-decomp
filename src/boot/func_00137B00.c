/* func_00137B00 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137B00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00145F58 with the
 * same arguments and returns its result.
 */

extern int func_00145F58(void *handle, int arg1);

int func_00137B00(void *handle, int arg1)
{
    if (handle == 0) {
        return 37;
    }
    return func_00145F58(handle, arg1);
}

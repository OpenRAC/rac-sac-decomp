/* func_00137A10 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137A10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00145D18 with the
 * same arguments, the last one reduced to 0 or 1, and returns its result.
 */

extern int func_00145D18(void *handle, int arg1, int enable);

int func_00137A10(void *handle, int arg1, int enable)
{
    if (handle == 0) {
        return 37;
    }
    return func_00145D18(handle, arg1, enable != 0);
}

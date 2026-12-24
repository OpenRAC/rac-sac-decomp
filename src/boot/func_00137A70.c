/* func_00137A70 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137A70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00145E08 with the
 * same arguments and returns its result.
 */

extern int func_00145E08(void *handle, int arg1);

int func_00137A70(void *handle, int arg1)
{
    if (handle == 0) {
        return 37;
    }
    return func_00145E08(handle, arg1);
}

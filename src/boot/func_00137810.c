/* func_00137810 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137810; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00145960 with the
 * same arguments, the last one reduced to 0 or 1, and returns its result.
 */

extern int func_00145960(void *handle, int enable);

int func_00137810(void *handle, int enable)
{
    if (handle == 0) {
        return 37;
    }
    return func_00145960(handle, enable != 0);
}

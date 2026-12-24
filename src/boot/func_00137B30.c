/* func_00137B30 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137B30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00145F98 with the
 * same arguments and returns its result.
 */

extern int func_00145F98(void *handle, int *out);

int func_00137B30(void *handle, int *out)
{
    if (handle == 0) {
        return 37;
    }
    return func_00145F98(handle, out);
}

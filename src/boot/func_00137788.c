/* func_00137788 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137788; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_001458A8 with the
 * same arguments, the last one reduced to 0 or 1, and returns its result.
 */

extern int func_001458A8(void *handle, int enable);

int func_00137788(void *handle, int enable)
{
    if (handle == 0) {
        return 37;
    }
    return func_001458A8(handle, enable != 0);
}

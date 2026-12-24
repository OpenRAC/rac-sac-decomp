/* func_00137920 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137920; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00145AF8 with the
 * same arguments and returns its result.
 */

extern int func_00145AF8(void *handle);

int func_00137920(void *handle)
{
    if (handle == 0) {
        return 37;
    }
    return func_00145AF8(handle);
}

/* func_00137950 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137950; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00145B38 with the
 * same arguments and returns its result.
 */

extern int func_00145B38(void *handle, int arg1, float arg2);

int func_00137950(void *handle, int arg1, float arg2)
{
    if (handle == 0) {
        return 37;
    }
    return func_00145B38(handle, arg1, arg2);
}

/* func_00137980 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137980; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00145B98 with the
 * same arguments and returns its result.
 */

extern int func_00145B98(void *handle, int arg1, int arg2, int arg3, int arg4);

int func_00137980(void *handle, int arg1, int arg2, int arg3, int arg4)
{
    if (handle == 0) {
        return 37;
    }
    return func_00145B98(handle, arg1, arg2, arg3, arg4);
}

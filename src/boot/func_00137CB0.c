/* func_00137CB0 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137CB0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00148F28 with the
 * same arguments and returns its result.
 */

extern int func_00148F28(void *handle, int arg1);

int func_00137CB0(void *handle, int arg1)
{
    if (handle == 0) {
        return 37;
    }
    return func_00148F28(handle, arg1);
}

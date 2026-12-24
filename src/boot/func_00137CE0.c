/* func_00137CE0 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137CE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00148F68 with the
 * same arguments and returns its result.
 */

extern int func_00148F68(void *handle, int arg1);

int func_00137CE0(void *handle, int arg1)
{
    if (handle == 0) {
        return 37;
    }
    return func_00148F68(handle, arg1);
}

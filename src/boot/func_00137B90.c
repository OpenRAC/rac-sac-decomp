/* func_00137B90 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137B90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00148D68 with the
 * same arguments and returns its result.
 */

extern int func_00148D68(void *handle, int arg1);

int func_00137B90(void *handle, int arg1)
{
    if (handle == 0) {
        return 37;
    }
    return func_00148D68(handle, arg1);
}

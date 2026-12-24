/* func_001379B0 -- 44 bytes.
 *
 * A function of the boot executable at 0x001379B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 37 when the handle is null. Otherwise calls func_00145C18 with the
 * same arguments and returns its result.
 */

extern int func_00145C18(void *handle, int arg1);

int func_001379B0(void *handle, int arg1)
{
    if (handle == 0) {
        return 37;
    }
    return func_00145C18(handle, arg1);
}

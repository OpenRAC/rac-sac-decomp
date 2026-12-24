/* func_00136958 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136958; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its arguments on to func_0013C258 and returns the result of that
 * call. Returns the error code 37 for the handle 0.
 */

extern int func_0013C258(unsigned int handle, void **object);

int func_00136958(unsigned int handle, void **object)
{
    if (!handle) return 37;
    return func_0013C258(handle, object);
}

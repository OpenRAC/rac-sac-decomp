/* func_00135EE8 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135EE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Without a handle, returns error 37. Otherwise passes the handle to
 * func_0013B148 and returns its result.
 */

extern int func_0013B148(unsigned int handle);

int func_00135EE8(unsigned int handle)
{
    if (handle == 0) {
        return 37;
    }
    return func_0013B148(handle);
}

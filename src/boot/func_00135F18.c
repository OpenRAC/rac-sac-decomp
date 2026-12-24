/* func_00135F18 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135F18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Without a handle, returns error 37. Otherwise passes the handle and the
 * flag, reduced to 0 or 1, to func_0013B178 and returns its result.
 */

extern int func_0013B178(unsigned int handle, int enable);

int func_00135F18(unsigned int handle, int enable)
{
    if (handle == 0) {
        return 37;
    }
    return func_0013B178(handle, enable != 0);
}

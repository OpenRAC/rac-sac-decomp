/* func_00135F98 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135F98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Without a handle, returns error 37. Otherwise passes the handle and the
 * other argument to func_0013B200 and returns its result.
 */

extern int func_0013B200(unsigned int handle, float value);

int func_00135F98(unsigned int handle, float value)
{
    if (handle == 0) {
        return 37;
    }
    return func_0013B200(handle, value);
}

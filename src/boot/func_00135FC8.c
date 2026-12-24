/* func_00135FC8 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135FC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Without a handle, returns error 37. Otherwise passes the handle and the
 * place for a float to func_0013B240 and returns its result.
 */

extern int func_0013B240(unsigned int handle, float *out);

int func_00135FC8(unsigned int handle, float *out)
{
    if (handle == 0) {
        return 37;
    }
    return func_0013B240(handle, out);
}

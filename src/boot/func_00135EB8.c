/* func_00135EB8 -- 44 bytes.
 *
 * A function of the boot executable at 0x00135EB8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Without a handle, returns error 37. Otherwise passes the handle and the
 * place for a pointer to func_0013B100 and returns its result.
 */

extern int func_0013B100(unsigned int handle, void **out);

int func_00135EB8(unsigned int handle, void **out)
{
    if (handle == 0) {
        return 37;
    }
    return func_0013B100(handle, out);
}

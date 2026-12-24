/* func_0014A468 -- 44 bytes.
 *
 * A function of the boot executable at 0x0014A468; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the first word of the object to func_00190DA0 and returns 0.
 * Returns 37 without an object.
 */

extern int func_00190DA0(int id);

int func_0014A468(int *self)
{
    if (!self) return 37;
    func_00190DA0(*self);
    return 0;
}

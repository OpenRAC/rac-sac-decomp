/* func_00115CB8 -- 28 bytes.
 *
 * A function of the boot executable at 0x00115CB8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards directly to func_001158D0.
 */

extern void func_001158D0(void *object, int flags);

void func_00115CB8(void *object, int flags)
{
    func_001158D0(object, flags);
}

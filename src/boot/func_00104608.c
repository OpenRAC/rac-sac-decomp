/* func_00104608 -- 44 bytes.
 *
 * A function of the boot executable at 0x00104608; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Resets the object at self: func_001035D0 sets up the part of the base class
 * and func_00104730 the rest.
 */

extern void func_001035D0(void *self);
extern void func_00104730(void *self);

void func_00104608(void *self)
{
    func_001035D0(self);
    func_00104730(self);
}

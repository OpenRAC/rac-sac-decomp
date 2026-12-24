/* func_00101260 -- 40 bytes.
 *
 * A function of the boot executable at 0x00101260; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the object at self with func_00101238 and returns self.
 */

extern void func_00101238(void *self);

void *func_00101260(void *self)
{
    func_00101238(self);
    return self;
}

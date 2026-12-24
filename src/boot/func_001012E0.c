/* func_001012E0 -- 40 bytes.
 *
 * A function of the boot executable at 0x001012E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the object at self with func_001012B0 and returns self.
 */

extern void func_001012B0(void *self);

void *func_001012E0(void *self)
{
    func_001012B0(self);
    return self;
}

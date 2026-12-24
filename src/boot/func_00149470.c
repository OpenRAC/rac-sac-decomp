/* func_00149470 -- 40 bytes.
 *
 * A function of the boot executable at 0x00149470; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the object at self with func_00149498 and returns self.
 */

extern void func_00149498(void *self);

void *func_00149470(void *self)
{
    func_00149498(self);
    return self;
}

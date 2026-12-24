/* func_00172830 -- 48 bytes.
 *
 * A function of the boot executable at 0x00172830; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets or clears flag 0x20 of the object according to the parameter.
 * Returns 0.
 */

struct Object {
    char pad_00[0x20];
    unsigned int flags; /* 0x20 */
};

int func_00172830(struct Object *self, int enable)
{
    if (enable)
        self->flags |= 0x20;
    else
        self->flags &= ~0x20;
    return 0;
}

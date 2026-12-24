/* func_00172640 -- 64 bytes.
 *
 * A function of the boot executable at 0x00172640; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 10 if flag 0x10 or 0x100 of the object is set. Otherwise sets or
 * clears flag 0x1000 according to the parameter and returns 0.
 */

struct Object {
    char pad_00[0x20];
    unsigned int flags; /* 0x20 */
};

int func_00172640(struct Object *self, int enable)
{
    if (self->flags & 0x110)
        return 10;
    if (enable)
        self->flags |= 0x1000;
    else
        self->flags &= ~0x1000;
    return 0;
}

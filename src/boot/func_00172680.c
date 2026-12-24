/* func_00172680 -- 48 bytes.
 *
 * A function of the boot executable at 0x00172680; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Clears flag 0x800 of the object if the parameter is not zero, sets it
 * otherwise. Returns 0.
 */

struct Object {
    char pad_00[0x20];
    unsigned int flags; /* 0x20 */
};

int func_00172680(struct Object *self, int enable)
{
    if (enable)
        self->flags &= ~0x800;
    else
        self->flags |= 0x800;
    return 0;
}

/* func_00172BE8 -- 48 bytes.
 *
 * A function of the boot executable at 0x00172BE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes 1 through the pointer if flag 0x10 or 0x40 of the object is set,
 * 0 otherwise, and returns 0; returns 37 if the pointer is null.
 */

struct Object {
    char pad_00[0x20];
    unsigned int flags; /* 0x20 */
};

int func_00172BE8(struct Object *self, int *playing)
{
    if (playing == 0)
        return 37;
    if (self->flags & 0x50)
        *playing = 1;
    else
        *playing = 0;
    return 0;
}

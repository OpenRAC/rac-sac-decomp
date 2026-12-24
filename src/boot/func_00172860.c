/* func_00172860 -- 36 bytes.
 *
 * A function of the boot executable at 0x00172860; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes flag 0x20 of the object, as 0 or 1, through the pointer and
 * returns 0; returns 37 if the pointer is null.
 */

struct Object {
    char pad_00[0x20];
    unsigned int flags; /* 0x20 */
};

int func_00172860(struct Object *self, int *enabled)
{
    if (enabled == 0)
        return 37;
    *enabled = (self->flags & 0x20) != 0;
    return 0;
}

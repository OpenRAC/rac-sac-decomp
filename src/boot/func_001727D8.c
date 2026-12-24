/* func_001727D8 -- 84 bytes.
 *
 * A function of the boot executable at 0x001727D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Decrements the counter of the object attached at +0x08, if there is one,
 * then clears flags 0x10, 0x40 and 0x20 and sets flag 0x80. Returns 0.
 */

struct Counter {
    char pad_00[8];
    int count;          /* 0x08 */
};

struct Object {
    char pad_00[8];
    struct Counter *counter;    /* 0x08 */
    char pad_0C[0x14];
    unsigned int flags;         /* 0x20 */
};

int func_001727D8(struct Object *self)
{
    if (self->counter)
        self->counter->count--;
    self->flags &= ~0x10;
    self->flags &= ~0x40;
    self->flags &= ~0x20;
    self->flags |= 0x80;
    return 0;
}

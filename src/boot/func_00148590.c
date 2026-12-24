/* func_00148590 -- 48 bytes.
 *
 * A function of the boot executable at 0x00148590; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets or clears the bit 0x4 of the flags at offset 0x104. Returns 0.
 */

typedef struct Object {
    char pad_00[0x104];
    unsigned int flags; /* 0x104 */
} Object;

int func_00148590(Object *self, int on)
{
    if (on) self->flags |= 4;
    else self->flags &= ~4;
    return 0;
}

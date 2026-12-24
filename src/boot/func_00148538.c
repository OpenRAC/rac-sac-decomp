/* func_00148538 -- 48 bytes.
 *
 * A function of the boot executable at 0x00148538; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets or clears the bit 0x2 of the flags at offset 0x104. Returns 0.
 */

typedef struct Object {
    char pad_00[0x104];
    unsigned int flags; /* 0x104 */
} Object;

int func_00148538(Object *self, int on)
{
    if (on) self->flags |= 2;
    else self->flags &= ~2;
    return 0;
}

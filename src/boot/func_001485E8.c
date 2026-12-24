/* func_001485E8 -- 52 bytes.
 *
 * A function of the boot executable at 0x001485E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets or clears one numbered bit of the 16-bit mask at offset 0x24. Returns
 * 0.
 */

typedef struct Object {
    char pad_00[0x24];
    unsigned short mask; /* 0x24 */
} Object;

int func_001485E8(Object *self, int bit, int on)
{
    if (on) self->mask |= 1 << bit;
    else self->mask &= ~(1 << bit);
    return 0;
}

/* func_00144A88 -- 96 bytes.
 *
 * A function of the boot executable at 0x00144A88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the float at offset 0x1A8 of a channel. Returns 36 when the channel
 * has no voice, 48 when bit 0x10 of the voice flags is clear, 37 for a value
 * outside 0 to 360, otherwise 0.
 */

typedef struct Real {
    char pad_00[0x1C];
    unsigned int flags;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x134];
    float unk_1A8;
} Channel;

int func_00144A88(Channel *self, float value)
{
    if (!self->reals[0]) return 36;
    if (!(self->reals[0]->flags & 0x10)) return 48;
    if (value < 0.0f || value > 360.0f) return 37;
    self->unk_1A8 = value;
    return 0;
}

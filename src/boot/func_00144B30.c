/* func_00144B30 -- 168 bytes.
 *
 * A function of the boot executable at 0x00144B30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the float at offset 0x1AC of a channel. Returns 36 when the channel
 * has no voice, 48 when bit 0x10 of the voice flags is clear, 50 when bit
 * 0x20 is set and 37 for a value outside 0 to 1. When bit 0x20 of the second
 * flag word of the voice is set and the value is below 1, returns the result
 * of func_00140810, otherwise 0.
 */

typedef struct Real {
    char pad_00[0x1C];
    unsigned int flags;
    unsigned int unk_20;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x138];
    float unk_1AC;
} Channel;

extern int func_00140810(Channel *self, int a, int b);

int func_00144B30(Channel *self, float value)
{
    Real *real = self->reals[0];
    if (!real) return 36;
    if (!(real->flags & 0x10)) return 48;
    if (real->flags & 0x20) return 50;
    if (value < 0.0f || value > 1.0f) return 37;
    self->unk_1AC = value;
    if ((real->unk_20 & 0x20) && value < 1.0f) return func_00140810(self, 0, 0);
    return 0;
}

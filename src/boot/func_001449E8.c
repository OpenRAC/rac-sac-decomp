/* func_001449E8 -- 80 bytes.
 *
 * A function of the boot executable at 0x001449E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the floats at 0x188 and 0x18C of a channel. Each result is optional.
 * Returns 36 for a channel without a voice, 48 when the flag 0x10 of the first
 * voice is not set, otherwise 0.
 */

typedef struct Real {
    char pad_00[0x1C];
    unsigned int flags;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x114];
    float unk_188;
    float unk_18C;
} Channel;

int func_001449E8(Channel *self, float *first, float *second)
{
    if (!self->reals[0]) return 36;
    if (!(self->reals[0]->flags & 0x10)) return 48;
    if (first) *first = self->unk_188;
    if (second) *second = self->unk_18C;
    return 0;
}

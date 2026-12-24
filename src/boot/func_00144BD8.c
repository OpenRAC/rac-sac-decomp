/* func_00144BD8 -- 68 bytes.
 *
 * A function of the boot executable at 0x00144BD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the float at offset 0x1AC of a channel. Returns 36 when the channel
 * has no voice, 48 when bit 0x10 of the voice flags is clear, 37 without a
 * place for the result, otherwise 0.
 */

typedef struct Real {
    char pad_00[0x1C];
    unsigned int flags;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x138];
    float unk_1AC;
} Channel;

int func_00144BD8(Channel *self, float *value)
{
    if (!self->reals[0]) return 36;
    if (!(self->reals[0]->flags & 0x10)) return 48;
    if (!value) return 37;
    *value = self->unk_1AC;
    return 0;
}

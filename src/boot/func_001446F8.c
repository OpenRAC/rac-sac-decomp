/* func_001446F8 -- 96 bytes.
 *
 * A function of the boot executable at 0x001446F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the floats at 0x170, 0x174 and 0x178 of a channel. Each result is
 * optional. Returns 36 for a channel without a voice, 48 when mode bit 0x10 of
 * the first voice is not set, otherwise 0.
 */

typedef struct Real {
    char pad_00[0x1C];
    unsigned int mode;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0xFC];
    float unk_170;
    float unk_174;
    float unk_178;
} Channel;

int func_001446F8(Channel *self, float *a, float *b, float *c)
{
    if (!self->reals[0]) return 36;
    if (!(self->reals[0]->mode & 0x10)) return 48;
    if (a) *a = self->unk_170;
    if (b) *b = self->unk_174;
    if (c) *c = self->unk_178;
    return 0;
}

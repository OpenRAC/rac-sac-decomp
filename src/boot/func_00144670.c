/* func_00144670 -- 132 bytes.
 *
 * A function of the boot executable at 0x00144670; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the floats at 0x170, 0x174 and 0x178 of a channel, the last one kept
 * between 0 and 1, and its flag 0x10. Returns 36 for a channel without a voice,
 * 48 when mode bit 0x10 of the first voice is not set, 37 when the first value
 * is above the second, otherwise 0.
 */

typedef struct Real {
    char pad_00[0x1C];
    unsigned int mode;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x4];
    unsigned int flags;
    char pad_7C[0xF4];
    float unk_170;
    float unk_174;
    float unk_178;
} Channel;

int func_00144670(Channel *self, float a, float b, float c)
{
    if (!self->reals[0]) return 36;
    if (!(self->reals[0]->mode & 0x10)) return 48;
    if (a > b) return 37;
    if (c > 1.0f) c = 1.0f;
    if (c < 0.0f) c = 0.0f;
    self->unk_170 = a;
    self->unk_174 = b;
    self->unk_178 = c;
    self->flags |= 0x10;
    return 0;
}

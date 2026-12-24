/* func_00144A38 -- 80 bytes.
 *
 * A function of the boot executable at 0x00144A38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the floats at 0x198 and 0x19C of a channel. Each result is optional.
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
    char pad_74[0x124];
    float unk_198;
    float unk_19C;
} Channel;

int func_00144A38(Channel *self, float *first, float *second)
{
    if (!self->reals[0]) return 36;
    if (!(self->reals[0]->flags & 0x10)) return 48;
    if (first) *first = self->unk_198;
    if (second) *second = self->unk_19C;
    return 0;
}

/* func_00143FF8 -- 44 bytes.
 *
 * A function of the boot executable at 0x00143FF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the volume of a channel. Returns 37 without a place for the
 * result, 36 for a channel without a voice, otherwise 0.
 */

typedef struct Real Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x58];
    float volume;
} Channel;

int func_00143FF8(Channel *self, float *out)
{
    if (!out) return 37;
    if (!self->reals[0]) return 36;
    *out = self->volume;
    return 0;
}

/* func_00144158 -- 44 bytes.
 *
 * A function of the boot executable at 0x00144158; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the frequency of a channel. Returns 37 without a place for the result, 36
 * for a channel without a voice, otherwise 0.
 */

typedef struct Real Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x5C];
    float frequency;
} Channel;

int func_00144158(Channel *self, float *out)
{
    if (!out) return 37;
    if (!self->reals[0]) return 36;
    *out = self->frequency;
    return 0;
}

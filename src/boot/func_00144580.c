/* func_00144580 -- 48 bytes.
 *
 * A function of the boot executable at 0x00144580; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the float at 0xC8 of a channel. Returns 36 for a channel without a voice, 37
 * without a place for the result, otherwise 0.
 */

typedef struct Real Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x54];
    float unk_C8;
} Channel;

int func_00144580(Channel *self, float *out)
{
    if (!self->reals[0]) return 36;
    if (!out) return 37;
    *out = self->unk_C8;
    return 0;
}

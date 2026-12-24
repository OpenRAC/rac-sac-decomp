/* func_00144188 -- 68 bytes.
 *
 * A function of the boot executable at 0x00144188; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the pan of a channel. Returns 36 for a channel without a
 * voice, 47 when mode bit 0x10 of the first voice is set, 37 without a place for
 * the result, otherwise 0.
 */

typedef struct Real {
    char pad_00[0x1C];
    unsigned int mode;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x60];
    float pan;
} Channel;

int func_00144188(Channel *self, float *out)
{
    if (!self->reals[0]) return 36;
    if (self->reals[0]->mode & 0x10) return 47;
    if (!out) return 37;
    *out = self->pan;
    return 0;
}

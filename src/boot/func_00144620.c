/* func_00144620 -- 80 bytes.
 *
 * A function of the boot executable at 0x00144620; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the two distances of a channel. Each result is optional.
 * Returns 36 for a channel without a voice, 48 when mode bit 0x10 of the first
 * voice is not set, otherwise 0.
 */

typedef struct Real {
    char pad_00[0x1C];
    unsigned int mode;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0xF0];
    float minDistance;
    float maxDistance;
} Channel;

int func_00144620(Channel *self, float *first, float *second)
{
    if (!self->reals[0]) return 36;
    if (!(self->reals[0]->mode & 0x10)) return 48;
    if (first) *first = self->minDistance;
    if (second) *second = self->maxDistance;
    return 0;
}

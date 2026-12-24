/* func_00144280 -- 156 bytes.
 *
 * A function of the boot executable at 0x00144280; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the eight speaker levels of a channel. Each result is optional.
 * Returns 36 for a channel without a voice, otherwise 0.
 */

typedef struct Real Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x64];
    float speakers[8];
} Channel;

int func_00144280(Channel *self, float *a, float *b, float *c, float *d,
                  float *e, float *f, float *g, float *h)
{
    if (!self->reals[0]) return 36;
    if (a) *a = self->speakers[0];
    if (b) *b = self->speakers[1];
    if (c) *c = self->speakers[2];
    if (d) *d = self->speakers[3];
    if (e) *e = self->speakers[4];
    if (f) *f = self->speakers[5];
    if (g) *g = self->speakers[6];
    if (h) *h = self->speakers[7];
    return 0;
}

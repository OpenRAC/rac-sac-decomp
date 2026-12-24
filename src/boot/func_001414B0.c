/* func_001414B0 -- 600 bytes.
 *
 * A function of the boot executable at 0x001414B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the eight speaker levels of a channel, each limited to 0 to 5, and
 * selects the speaker mode (1). With a request to apply them at once, and
 * unless the first voice has mode bit 0x10, the voices get them. Returns 36
 * when the channel has no voice, otherwise the first error of a voice or 0.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, float a, float b, float c, float d, float e, float f, float g, float h);
} Method;
typedef struct Real {
    char pad_00[0x1C];
    int mode;
    char pad_20[0x2C];
    Method *methods;
} Real;
typedef struct Channel {
    char pad_00[0x30];
    int realCount;
    Real *reals[16];
    unsigned int handle;
    unsigned int flags;
    int mode;
    char pad_80[0x58];
    float speakers[8];
} Channel;

int func_001414B0(Channel *self, float a, float b, float c, float d, float e, float f, float g, float h, int update)
{
    int i;
    int result = 0;
    if (!self->reals[0]) return 36;
    self->speakers[0] = a < 0.0f ? 0.0f : a > 5.0f ? 5.0f : a;
    self->speakers[1] = b < 0.0f ? 0.0f : b > 5.0f ? 5.0f : b;
    self->speakers[2] = c < 0.0f ? 0.0f : c > 5.0f ? 5.0f : c;
    self->speakers[3] = d < 0.0f ? 0.0f : d > 5.0f ? 5.0f : d;
    self->speakers[4] = e < 0.0f ? 0.0f : e > 5.0f ? 5.0f : e;
    self->speakers[5] = f < 0.0f ? 0.0f : f > 5.0f ? 5.0f : f;
    self->speakers[6] = g < 0.0f ? 0.0f : g > 5.0f ? 5.0f : g;
    self->speakers[7] = h < 0.0f ? 0.0f : h > 5.0f ? 5.0f : h;
    self->mode = 1;
    if (self->reals[0]->mode & 0x10) return 0;
    if (update) {
        for (i = 0; i < self->realCount; i++) {
            Real *real = self->reals[i];
            int error = real->methods[19].call((char *)real + real->methods[19].delta,
                self->speakers[0], self->speakers[1], self->speakers[2], self->speakers[3],
                self->speakers[4], self->speakers[5], self->speakers[6], self->speakers[7]);
            if (!result) result = error;
        }
    }
    return result;
}

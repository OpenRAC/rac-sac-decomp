/* func_001411D8 -- 356 bytes.
 *
 * A function of the boot executable at 0x001411D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the pan of a channel, limited to -1 to 1, and selects the pan mode (0).
 * With a request to apply it at once, and unless the first voice has mode bit
 * 0x10, the voices get it. The voices of a pair, or of a sound with 0x20000000
 * at offset 0x54, go to the left and right ends in turn. Returns 36 when the
 * channel has no voice, otherwise the first error of a voice or 0.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, float pan, float level);
} Method;
typedef struct Sound {
    char pad_00[0x54];
    int unk_54;
} Sound;
typedef struct Real {
    char pad_00[0x14];
    Sound *sound;
    char pad_18[4];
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
    char pad_80[0x54];
    float pan;
} Channel;

int func_001411D8(Channel *self, float pan, int update)
{
    int i;
    int result = 0;
    if (!self->reals[0]) return 36;
    if (pan < -1.0f) pan = -1.0f;
    if (pan > 1.0f) pan = 1.0f;
    self->pan = pan;
    self->mode = 0;
    if (self->reals[0]->mode & 0x10) return 0;
    if (update) {
        for (i = 0; i < self->realCount; i++) {
            Real *real;
            int error;
            if (self->realCount >= 2) {
                if (self->realCount == 2 || (self->reals[0]->sound && self->reals[0]->sound->unk_54 == 0x20000000)) {
                    int first = !(i & 1);
                    pan = first ? -1.0f : 1.0f;
                }
            }
            real = self->reals[i];
            error = real->methods[17].call((char *)real + real->methods[17].delta, pan, 1.0f);
            if (!result) result = error;
        }
    }
    return result;
}

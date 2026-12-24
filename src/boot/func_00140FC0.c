/* func_00140FC0 -- 536 bytes.
 *
 * A function of the boot executable at 0x00140FC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the volume of a channel, limited to 0 to 1. A muted channel (flag 8)
 * keeps the value but gives 0 to its voices. The voices get the volume through
 * method 15. With two or more voices they get it through method 21 when a
 * level table is in use, or the eight speaker levels when those are in use.
 * When the volume changed, or on request, the rest of the channel is updated
 * as well. Returns 36 when the channel has no voice, otherwise the last
 * result. The game tests the result of the update before it returns it,
 * although both ways return the same value.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)();
} Method;
typedef int (*SetVolume)(void *self, float volume);
typedef int (*SetSpeakers)(void *self, float a, float b, float c, float d, float e, float f, float g, float h);
typedef struct Real {
    char pad_00[0x4C];
    Method *methods;
} Real;
typedef struct Channel {
    char pad_000[0x30];
    int realCount;
    Real *reals[16];
    unsigned int handle;
    unsigned int flags;
    int mode;
    char pad_080[0x4C];
    float volume;
    char pad_0D0[4];
    float pan;
    float speakers[8];
    float inputs[16];
    float *levels;
} Channel;

extern int func_0013EC58(Channel *self);

int func_00140FC0(Channel *self, float volume, int update)
{
    int i;
    int result = 0;
    int changed = 0;
    if (!self->reals[0]) return 36;
    if (volume < 0.0f) volume = 0.0f;
    if (volume > 1.0f) volume = 1.0f;
    if (self->volume != volume) changed = 1;
    self->volume = volume;
    if (self->flags & 8) volume = 0.0f;
    if (self->realCount >= 2 && self->levels && self->mode == 2) {
        for (i = 0; i < self->realCount; i++) {
            Real *real = self->reals[i];
            result = ((SetVolume)real->methods[21].call)((char *)real + real->methods[21].delta, volume);
        }
    } else if (self->realCount >= 2 && self->mode == 1) {
        for (i = 0; i < self->realCount; i++) {
            Real *real = self->reals[i];
            result = ((SetSpeakers)real->methods[19].call)((char *)real + real->methods[19].delta,
                self->speakers[0], self->speakers[1], self->speakers[2], self->speakers[3],
                self->speakers[4], self->speakers[5], self->speakers[6], self->speakers[7]);
        }
    } else {
        for (i = 0; i < self->realCount; i++) {
            Real *real = self->reals[i];
            result = ((SetVolume)real->methods[15].call)((char *)real + real->methods[15].delta, volume);
        }
    }
    if (changed || update) {
        result = func_0013EC58(self);
        if (result) return result;
    }
    return result;
}

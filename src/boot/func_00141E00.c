/* func_00141E00 -- 380 bytes.
 *
 * A function of the boot executable at 0x00141E00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the two distances of a channel. Returns 36 when the channel has no
 * voice, 48 when bit 4 of the mode of the first voice is clear and 37 when a
 * distance is negative or the second is below the first. Nothing happens when
 * both are unchanged. Depending on the mode and on a setting of the system,
 * the position and the volume are applied again, or every real voice gets its
 * method 28. Returns the first error code.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self);
} Method;
typedef struct Real {
    char pad_00[0x1C];
    unsigned int mode;
    char pad_20[0x2C];
    Method *methods;
} Real;
typedef struct System {
    char pad_000[0x708];
    int unk_708;
} System;
typedef struct Channel {
    char pad_00[0x2C];
    System *system;
    int realCount;
    Real *reals[16];
    unsigned int handle;
    unsigned int flags;
    char pad_7C[0x50];
    float volume;
    char pad_D0[0x94];
    float minDistance;
    float maxDistance;
} Channel;
extern int func_00140810(Channel *self, int a, int b);
extern int func_00140FC0(Channel *self, float volume, int update);

int func_00141E00(Channel *self, float minDistance, float maxDistance)
{
    int result = 0;
    int i;
    unsigned int mode;
    if (!self->reals[0]) return 36;
    mode = self->reals[0]->mode;
    if (!(mode & 0x10)) return 48;
    if (minDistance < 0.0f || maxDistance < 0.0f || maxDistance < minDistance) return 37;
    if (self->minDistance != minDistance || self->maxDistance != maxDistance) {
        self->minDistance = minDistance;
        self->maxDistance = maxDistance;
        if ((mode & 0x04300000) || self->system->unk_708) {
            self->flags |= 0x10;
            result = func_00140810(self, 0, 0);
            if (result) return result;
            result = func_00140FC0(self, self->volume, 0);
            if (result) return result;
        } else {
            for (i = 0; i < self->realCount; i++) {
                Real *real = self->reals[i];
                int error = real->methods[28].call((char *)real + real->methods[28].delta);
                if (!result) result = error;
            }
            self->flags |= 0x10;
        }
    }
    return result;
}

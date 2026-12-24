/* func_00142DE0 -- 1136 bytes.
 *
 * A function of the boot executable at 0x00142DE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes new mode flags to the voices of a channel and applies again whatever
 * the change affects. When the first voice has flag 0x40, newly set flag 0x08
 * restores the volume and the speaker levels, and newly set flag 0x10 the
 * position, from a copy taken before 1 is added to the stored x. Without flag
 * 0x40, flag 0x10 applies the position and the volume again, if one of the
 * flags 0x04300000 or a setting of the system asks for it. A newly set flag
 * 0x40000000 applies the two stored factors at offset 0x198 again, limited to
 * 0..1; a newly cleared one marks the channel. Returns 0 or an error code, 36
 * for a channel without a voice. The game takes the number of outputs as the
 * length of a row of the level table.
 */

typedef struct Vector3 {
    float x, y, z;
} Vector3;
typedef struct Method {
    short delta;
    short index;
    int (*call)();
} Method;
typedef struct FloatMethod {
    short delta;
    short index;
    int (*call)(void *self, float a, float b);
} FloatMethod;
typedef struct Sound {
    char pad_00[0x40];
    int channels;
    char pad_44[0x10];
    unsigned int speakerMask;
} Sound;
typedef struct RealMethods {
    Method unk_00[29];
    FloatMethod setFactors;
    Method unk_F0[7];
    Method setMode;
} RealMethods;
typedef struct Real {
    char pad_00[0x14];
    Sound *sound;
    char pad_18[4];
    unsigned int mode;
    char pad_20[0x2C];
    RealMethods *methods;
} Real;
typedef struct System {
    char pad_00[0x504];
    int inputCount;
    int outputCount;
    char pad_50C[0x1FC];
    int unk_708;
} System;
typedef struct Channel {
    char pad_00[0x2C];
    System *system;
    int realCount;
    Real *reals[16];
    unsigned int handle;
    unsigned int flags;
    int levelMode;
    char pad_80[0x4C];
    float volume;
    char pad_D0[4];
    float pan;
    float speakers[8];
    char pad_F8[0x40];
    float *levels;
    char pad_13C[0x0C];
    Vector3 position;
    Vector3 velocity;
    char pad_160[0x28];
    float unk_188;
    float unk_18C;
    float unk_190;
    float unk_194;
    float factorA;
    float factorB;
} Channel;
extern void *func_001848AC(void *to, int value, unsigned int size);
extern int func_0013EC58(Channel *self);
extern int func_00140810(Channel *self, int a, int b);
extern int func_00140FC0(Channel *self, float volume, int update);
extern int func_001411D8(Channel *self, float pan, int update);
extern int func_001414B0(Channel *self, float a, float b, float c, float d,
                         float e, float f, float g, float h, int update);
extern int func_00141708(Channel *self, int row, float *levels, int count, int update);
extern int func_00141C68(Channel *self, const Vector3 *position, const Vector3 *velocity);

static __inline__ int SetFactors(Channel *self, float a, float b)
{
    int i;
    if (!self->reals[0]) return 36;
    if (!(self->reals[0]->mode & 0x10)) return 0;
    if (a < 0.0f) a = 0.0f;
    if (b < 0.0f) b = 0.0f;
    if (a > 1.0f) a = 1.0f;
    if (b > 1.0f) b = 1.0f;
    self->unk_188 = a;
    self->unk_18C = b;
    self->unk_190 = a;
    self->unk_194 = b;
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        real->methods->setFactors.call((char *)real + real->methods->setFactors.delta, a, b);
    }
    func_0013EC58(self);
    return 0;
}

int func_00142DE0(Channel *self, unsigned int mode)
{
    int result;
    int i;
    unsigned int oldMode;
    if (!self->reals[0]) return 36;
    oldMode = self->reals[0]->mode;
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        result = real->methods->setMode.call((char *)real + real->methods->setMode.delta, mode);
        if (result) return result;
    }
    if (self->reals[0]->mode & 0x40) {
        if (!(oldMode & 0x08) && (mode & 0x08)) {
            unsigned int mask = 0;
            int channels = 0;
            result = func_00140FC0(self, self->volume, 0);
            if (result) return result;
            if (self->reals[0]->sound) {
                mask = self->reals[0]->sound->speakerMask;
                channels = self->reals[0]->sound->channels;
            }
            if (mask & 0xFFFFF) {
                unsigned int bit = 1;
                int count = 0;
                int i;
                for (i = 0; i < self->system->outputCount; i++) {
                    if (mask & bit) {
                        float levels[16];
                        func_001848AC(levels, 0, sizeof(levels));
                        levels[count] = 1.0f;
                        count++;
                        func_00141708(self, i, levels, channels, 1);
                        if (count >= channels) break;
                    }
                    bit <<= 1;
                }
            } else if (self->levelMode == 0) {
                func_001411D8(self, self->pan, 1);
            } else if (self->levelMode == 1) {
                func_001414B0(self, self->speakers[0], self->speakers[1], self->speakers[2],
                              self->speakers[3], self->speakers[4], self->speakers[5],
                              self->speakers[6], self->speakers[7], 1);
            } else if (self->levelMode == 2) {
                if (self->levels) {
                    for (i = 0; i < self->system->outputCount; i++) {
                        func_00141708(self, i, self->levels + i * self->system->outputCount,
                                      self->system->inputCount, 1);
                    }
                }
            }
        } else if (!(oldMode & 0x10) && (mode & 0x10)) {
            Vector3 position = self->position;
            self->position.x += 1.0f;
            result = func_00141C68(self, &position, &self->velocity);
            if (result) return result;
        }
    } else if (mode & 0x10) {
        if ((mode & 0x04300000) || self->system->unk_708) {
            result = func_00141C68(self, &self->position, &self->velocity);
            if (result) return result;
            self->flags |= 0x10;
            result = func_00140810(self, 0, 0);
            if (result) return result;
            result = func_00140FC0(self, self->volume, 0);
            if (result) return result;
        }
    }
    if ((mode & 0x40000000) != (oldMode & 0x40000000)) {
        if (mode & 0x40000000) {
            SetFactors(self, self->factorA, self->factorB);
        } else {
            self->flags |= 0x10;
        }
    }
    return 0;
}

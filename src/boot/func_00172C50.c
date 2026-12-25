/* func_00172C50 -- 5324 bytes.
 *
 * Computes the volume of a 3D sound on every speaker. Finds the direction of
 * the sound relative to the listener, turns the direction of each channel by
 * its share of the spread, and divides its volume between the two speakers
 * that enclose the direction. Mixes the result with the 2D volumes (a pan
 * position, a volume for each speaker or a table) as far as the 3D level of
 * the channel is below 1, and hands the volumes and the frequency on to the
 * voice. Returns 0 or an error number. The retail code also tests for channels
 * 2 and 3 of a four-channel sound, which keep the position 0.
 */

typedef struct Vector {
    float x, y, z;
} Vector;

typedef struct VirtualEntry {
    short delta;                /* 0x0 */
    short index;                /* 0x2 */
    int (*function)();          /* 0x4 */
} VirtualEntry;

typedef struct Speaker {
    int index;                  /* 0x00 */
    char pad_04[0xC];
    int angle;                  /* 0x10 */
    int unk_14;
    int active;                 /* 0x18 */
} Speaker;

typedef struct System {
    char pad_000[0x1C];
    unsigned int flags;         /* 0x01C */
    char pad_020[0x4E4];
    int inputCount;             /* 0x504 */
    char pad_508[0x20];
    Vector listener;            /* 0x528 */
    char pad_534[0x3C];
    Vector forward;             /* 0x570 */
    char pad_57C[0xC];
    Vector right;               /* 0x588 */
    char pad_594[0x164];
    int listenerCount;          /* 0x6F8 */
    char pad_6FC[0x288];
    int speakerMode;            /* 0x984 */
    Speaker speakers[8];        /* 0x988 */
    Speaker *order[8];          /* 0xA68 */
} System;

typedef struct Channel {
    char pad_000[0x78];
    unsigned int flags;         /* 0x078 */
    int volumeMode;             /* 0x07C */
    char pad_080[0x4C];
    float frequency;            /* 0x0CC */
    float volume;               /* 0x0D0 */
    float pan;                  /* 0x0D4 */
    float frontLeft;            /* 0x0D8 */
    float frontRight;           /* 0x0DC */
    float center;               /* 0x0E0 */
    float bass;                 /* 0x0E4 */
    float backLeft;             /* 0x0E8 */
    float backRight;            /* 0x0EC */
    float sideLeft;             /* 0x0F0 */
    float sideRight;            /* 0x0F4 */
    char pad_0F8[0x40];
    float *levels;              /* 0x138 */
    char pad_13C[0xC];
    Vector position;            /* 0x148 */
    char pad_154[0x54];
    float spread;               /* 0x1A8 */
    float level3D;              /* 0x1AC */
} Channel;

typedef struct Sound {
    char pad_000[0x18];
    unsigned int mode;          /* 0x018 */
    char pad_01C[0x24];
    int channels;               /* 0x040 */
    char pad_044[0x10];
    unsigned int mode2;         /* 0x054 */
    char pad_058[0x48];
    struct Sound *parent;       /* 0x0A0 */
} Sound;

typedef struct Unit {
    char pad_00[0x80];
    int channels;               /* 0x80 */
} Unit;

typedef struct Voice {
    System *system;             /* 0x00 */
    char pad_04[0x8];
    Channel *channel;           /* 0x0C */
    int unk_10;
    Sound *sound;               /* 0x14 */
    Unit *unit;                 /* 0x18 */
    unsigned int flags;         /* 0x1C */
    char pad_20[0x2C];
    VirtualEntry *methods;      /* 0x4C */
} Voice;

typedef int (*FloatFunction)(void *self, float value);
typedef int (*LevelsFunction)(void *self, int speaker, float *levels, int count);
typedef int (*SpeakersFunction)(void *self, float a, float b, float c, float d, float e, float f, float g, float h);

#define SELF(number) (char *)self + self->methods[number].delta
#define FUNCTION(type, number) (*(type)self->methods[number].function)

extern float sqrtf(float value);
extern float func_0017A9B8(float angle);
extern float func_0017AAA0(float angle);
extern int func_00146198(int mode, float frontLeft, float frontRight, float center, float bass, float backLeft,
                         float backRight, float sideLeft, float sideRight, int channels, int sourceMode,
                         float *levels, int *columns);
extern void *func_001848AC(void *destination, int value, unsigned int size);

/* The angle of a direction in whole degrees, from 0 to 359, worked out with an
 * integer approximation of the arc tangent in units of 1/1024. */
static __inline__ int Degrees(int y, int x)
{
    int size;
    int quarter;
    int threeQuarters;
    int ratio;
    int angle;
    int result;

    if (!x && !y) return 0;
    y <<= 10;
    x <<= 10;
    size = (y < 0 ? -y : y) + 1;
    quarter = 804;
    threeQuarters = 2412;
    if (x >= 0) {
        ratio = (x - size) / ((x + size) >> 10);
        angle = quarter - (ratio * quarter >> 10);
    } else {
        ratio = (x + size) / ((size - x) >> 10);
        angle = threeQuarters - (ratio * quarter >> 10);
    }
    if (y < 0) angle = -angle;
    angle *= 180;
    angle /= 3216;
    result = angle + 360;
    if (angle >= 0) {
        if (angle >= 360) angle -= 360;
        result = angle;
    }
    return result;
}

int func_00172C50(Voice *self)
{
    float sides[16];
    float fronts[16];
    float side;
    float front;
    float angle;
    int count;
    int i;
    int channel;

    func_001848AC(sides, 0, sizeof(sides));
    front = 0.0f;
    side = 0.0f;
    angle = 0.0f;
    func_001848AC(fronts, 0, sizeof(fronts));

    if (!(self->flags & 0x10)) return 0;
    if (self->sound) {
        if (self->sound->parent)
            count = self->sound->parent->channels;
        else
            count = self->sound->channels;
    } else if (self->unit) {
        count = self->unit->channels;
    } else {
        return 36;
    }

    if (self->system->listenerCount == 1) {
        Vector direction;
        Vector forward;
        Vector right;
        Vector position;
        float length;
        float spread;

        position = self->channel->position;
        if (self->flags & 0x40000) {
            forward.x = 0.0f;
            forward.y = 0.0f;
            forward.z = 1.0f;
            right.x = 1.0f;
            right.y = 0.0f;
            right.z = 0.0f;
            direction = position;
        } else {
            forward = self->system->forward;
            right = self->system->right;
            direction.x = position.x - self->system->listener.x;
            direction.y = position.y - self->system->listener.y;
            direction.z = position.z - self->system->listener.z;
        }
        if (self->system->flags & 2) {
            forward.z = -forward.z;
            direction.z = -direction.z;
        }
        length = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
        if (length <= 0.0f) {
            direction.x = 0.0f;
            direction.y = 0.0f;
            direction.z = 0.0f;
        } else {
            direction.x /= length;
            direction.y /= length;
            direction.z /= length;
        }
        side = direction.x * right.x + direction.y * right.y + direction.z * right.z;
        front = direction.x * forward.x + direction.y * forward.y + direction.z * forward.z;
        if (side > 1.01f || side < -1.01f || front > 1.01f || front < -1.01f) return 40;
        side = side > 1.0f ? 1.0f : side;
        side = side < -1.0f ? -1.0f : side;
        front = front > 1.0f ? 1.0f : front;
        front = front < -1.0f ? -1.0f : front;

        angle = Degrees((int)(side * 256.0f), (int)(front * 256.0f));
        spread = self->channel->spread * 3.14159274f / 180.0f;
        for (channel = 0; channel < count; channel++) {
            if (self->channel->spread == 0.0f || count == 1) {
                sides[channel] = side;
                fronts[channel] = front;
            } else {
                float place = 0.0f;
                float turn;
                float cosine;
                float sine;

                switch (count) {
                case 4:
                    switch (channel) {
                    case 0: place = -1.0f; break;
                    case 1: place = 1.0f; break;
                    case 2:
                    case 3: break;
                    }
                    break;
                case 6:
                    switch (channel) {
                    case 0: place = -0.5f; break;
                    case 1: place = 0.5f; break;
                    case 2:
                    case 3: place = 0.0f; break;
                    case 4: place = -1.0f; break;
                    case 5: place = 1.0f; break;
                    }
                    break;
                case 8:
                    switch (channel) {
                    case 0: place = -0.333f; break;
                    case 1: place = 0.333f; break;
                    case 2:
                    case 3: place = 0.0f; break;
                    case 4: place = -1.0f; break;
                    case 5: place = 1.0f; break;
                    case 6: place = -0.667f; break;
                    case 7: place = 0.667f; break;
                    }
                    break;
                default:
                    place = (float)channel * 2.0f / (float)(count - 1) + -1.0f;
                    break;
                }
                turn = place * -0.5f * spread;
                cosine = func_0017A9B8(turn);
                sine = func_0017AAA0(turn);
                sides[channel] = cosine * side - sine * front;
                fronts[channel] = cosine * front + sine * side;
            }
        }
    }

    FUNCTION(FloatFunction, 16)(SELF(16), self->channel->volume);

    if (self->system->speakerMode != 0 && self->system->speakerMode != 1) {
        float levels[8][16];
        int speakers = 0;
        int outputs = 0;
        int single = count < 2;

        func_001848AC(levels, 0, sizeof(levels));
        for (i = 0; i < count; i++) levels[3][i] = self->system->speakers[3].active ? self->channel->bass : 0.0f;

        if (self->system->speakerMode == 2) {
            speakers = 2;
            outputs = 2;
        } else if (self->system->speakerMode == 7) {
            speakers = 5;
            outputs = 6;
        } else if (self->system->speakerMode == 3) {
            speakers = 4;
            outputs = 4;
        } else if (self->system->speakerMode == 4) {
            speakers = 5;
            outputs = 5;
        } else if (self->system->speakerMode == 5) {
            speakers = 5;
            outputs = 6;
        } else if (self->system->speakerMode == 6) {
            speakers = 7;
            outputs = 8;
        }

        if (self->channel->level3D > 0.0f) {
            for (i = 0; i < count; i++) {
                if (fronts[i] == 0.0f && sides[i] == 0.0f) {
                    float level = 1.41421354f / (float)speakers;

                    levels[0][i] = self->system->speakers[0].active ? level : 0.0f;
                    levels[1][i] = self->system->speakers[1].active ? level : 0.0f;
                    levels[2][i] = self->system->speakers[2].active ? level : 0.0f;
                    levels[4][i] = self->system->speakers[4].active ? level : 0.0f;
                    levels[5][i] = self->system->speakers[5].active ? level : 0.0f;
                    levels[6][i] = self->system->speakers[6].active ? level : 0.0f;
                    levels[7][i] = self->system->speakers[7].active ? level : 0.0f;
                } else {
                    int degrees;

                    if (sides[i] == side && fronts[i] == front)
                        degrees = (int)angle;
                    else
                        degrees = Degrees((int)(sides[i] * 256.0f), (int)(fronts[i] * 256.0f));

                    if (self->system->order[0]) {
                        if (!self->system->order[1]) {
                            levels[self->system->order[0]->index][i] = 1.0f;
                        } else {
                            int j;

                            for (j = 1; j < speakers + 1; j++) {
                                int angle1 = self->system->order[j - 1]->angle;
                                int angle2 = self->system->order[j] ? self->system->order[j]->angle
                                                                    : self->system->order[0]->angle + 360;
                                int index1 = self->system->order[j - 1]->index;
                                int index2 = self->system->order[j] ? self->system->order[j]->index
                                                                    : self->system->order[0]->index;

                                if (angle1 != angle2 && ((degrees >= angle1 && degrees < angle2) ||
                                                         (degrees + 360 >= angle1 && degrees + 360 < angle2))) {
                                    float share;

                                    if (degrees < angle1) {
                                        int start = angle1 - 360;

                                        share = (float)(degrees - start) / (float)(angle2 - angle1);
                                    }
                                    else
                                        share = (float)(degrees - angle1) / (float)(angle2 - angle1);
                                    levels[index1][i] = sqrtf(1.0f - share);
                                    levels[index2][i] = sqrtf(share);
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }

        if (!single) {
            float flat[32];
            int stride;
            int output;
            float level3D;
            float level2D;

            func_001848AC(flat, 0, sizeof(flat));
            level3D = self->channel->level3D;
            if (level3D < 1.0f) {
                level2D = 1.0f - level3D;
                if (self->channel->volumeMode == 0 || self->channel->volumeMode == 1) {
                    float frontLeft = 0.0f;
                    float frontRight = 0.0f;
                    float center = 0.0f;
                    float bass = 0.0f;
                    float backLeft = 0.0f;
                    float backRight = 0.0f;
                    float sideLeft = 0.0f;
                    float sideRight = 0.0f;
                    int arrangement;

                    if (self->channel->volumeMode == 0) {
                        float pan = (self->channel->pan + 1.0f) * 0.5f;

                        if (pan <= 0.5f) {
                            frontLeft = 1.0f;
                            frontRight = pan * 2.0f;
                        } else {
                            frontLeft = (1.0f - pan) * 2.0f;
                            frontRight = 1.0f;
                        }
                        if (count == 2 && !(self->sound->mode2 & 0x10000000)) {
                            center = bass = 0.0f;
                            backLeft = backRight = 0.0f;
                            sideLeft = sideRight = 0.0f;
                        } else {
                            center = bass = 1.0f;
                            backLeft = frontLeft;
                            backRight = frontRight;
                            sideLeft = backLeft;
                            sideRight = backRight;
                        }
                    } else if (self->channel->volumeMode == 1) {
                        frontLeft = self->channel->frontLeft;
                        frontRight = self->channel->frontRight;
                        center = self->channel->center;
                        bass = self->channel->bass;
                        backLeft = self->channel->backLeft;
                        backRight = self->channel->backRight;
                        sideLeft = self->channel->sideLeft;
                        sideRight = self->channel->sideRight;
                    }

                    arrangement = 0;
                    if (self->sound) {
                        if (self->sound->mode2 & 0x10000000)
                            arrangement = 1;
                        else if (self->sound->mode2 & 0x20000000)
                            arrangement = 2;
                        else if (self->sound->mode2 & 0x40000000)
                            arrangement = 3;
                    }
                    func_00146198(self->system->speakerMode, frontLeft, frontRight, center, bass, backLeft,
                                  backRight, sideLeft, sideRight, count, arrangement, flat, &stride);
                    for (i = 0; i < count; i++) {
                        levels[0][i] = levels[0][i] * level3D + flat[i] * level2D;
                        levels[1][i] = levels[1][i] * level3D + flat[stride + i] * level2D;
                        levels[2][i] = levels[2][i] * level3D + flat[stride * 2 + i] * level2D;
                        levels[4][i] = levels[4][i] * level3D + flat[stride * 4 + i] * level2D;
                        levels[5][i] = levels[5][i] * level3D + flat[stride * 5 + i] * level2D;
                        levels[6][i] = levels[6][i] * level3D + flat[stride * 6 + i] * level2D;
                        levels[7][i] = levels[7][i] * level3D + flat[stride * 7 + i] * level2D;
                    }
                } else if (self->channel->volumeMode == 2 && self->channel->levels) {
                    stride = self->system->inputCount;
                    for (i = 0; i < count; i++) {
                        levels[0][i] = levels[0][i] * level3D + self->channel->levels[i] * level2D;
                        levels[1][i] = levels[1][i] * level3D + self->channel->levels[stride + i] * level2D;
                        levels[2][i] = levels[2][i] * level3D + self->channel->levels[stride * 2 + i] * level2D;
                        levels[4][i] = levels[4][i] * level3D + self->channel->levels[stride * 4 + i] * level2D;
                        levels[5][i] = levels[5][i] * level3D + self->channel->levels[stride * 5 + i] * level2D;
                        levels[6][i] = levels[6][i] * level3D + self->channel->levels[stride * 6 + i] * level2D;
                        levels[7][i] = levels[7][i] * level3D + self->channel->levels[stride * 7 + i] * level2D;
                    }
                }
            }

            if (self->system->speakerMode == 7 && (self->sound->mode & 0x40)) {
                for (i = 0; i < count; i++) {
                    func_00146198(self->system->speakerMode, levels[0][i], levels[1][i], levels[2][i],
                                  levels[3][i], levels[4][i], levels[5][i], levels[6][i], levels[7][i], 1, 0,
                                  flat, &stride);
                    levels[0][i] = flat[0];
                    levels[1][i] = flat[1];
                    levels[2][i] = 0.0f;
                    levels[4][i] = 0.0f;
                    levels[5][i] = 0.0f;
                    levels[6][i] = 0.0f;
                    levels[7][i] = 0.0f;
                }
            }
            for (output = 0; output < outputs; output++)
                FUNCTION(LevelsFunction, 20)(SELF(20), output, levels[output], count);
        } else {
            float level3D = self->channel->level3D;

            if (level3D < 1.0f) {
                float level2D = 1.0f - level3D;

                if (self->channel->volumeMode == 0) {
                    float pan = (self->channel->pan + 1.0f) * 0.5f;
                    float left = sqrtf(1.0f - pan);
                    float right = sqrtf(pan);

                    levels[0][0] = levels[0][0] * level3D + left * level2D;
                    levels[1][0] = levels[1][0] * level3D + right * level2D;
                    levels[2][0] = levels[2][0] * level3D;
                    levels[4][0] = levels[4][0] * level3D;
                    levels[5][0] = levels[5][0] * level3D;
                    levels[6][0] = levels[6][0] * level3D;
                    levels[7][0] = levels[7][0] * level3D;
                } else if (self->channel->volumeMode == 1) {
                    levels[0][0] = levels[0][0] * level3D + self->channel->frontLeft * level2D;
                    levels[1][0] = levels[1][0] * level3D + self->channel->frontRight * level2D;
                    levels[2][0] = levels[2][0] * level3D + self->channel->center * level2D;
                    levels[4][0] = levels[4][0] * level3D + self->channel->backLeft * level2D;
                    levels[5][0] = levels[5][0] * level3D + self->channel->backRight * level2D;
                    levels[6][0] = levels[6][0] * level3D + self->channel->sideLeft * level2D;
                    levels[7][0] = levels[7][0] * level3D + self->channel->sideRight * level2D;
                } else if (self->channel->volumeMode == 2 && self->channel->levels) {
                    levels[0][0] = levels[0][0] * level3D + self->channel->levels[0] * level2D;
                    levels[1][0] =
                        levels[1][0] * level3D + self->channel->levels[self->system->inputCount] * level2D;
                    levels[2][0] =
                        levels[2][0] * level3D + self->channel->levels[self->system->inputCount * 2] * level2D;
                    levels[4][0] =
                        levels[4][0] * level3D + self->channel->levels[self->system->inputCount * 4] * level2D;
                    levels[5][0] =
                        levels[5][0] * level3D + self->channel->levels[self->system->inputCount * 5] * level2D;
                    levels[6][0] =
                        levels[6][0] * level3D + self->channel->levels[self->system->inputCount * 6] * level2D;
                    levels[7][0] =
                        levels[7][0] * level3D + self->channel->levels[self->system->inputCount * 7] * level2D;
                }
            }
            FUNCTION(SpeakersFunction, 19)(SELF(19), levels[0][0], levels[1][0], levels[2][0], self->channel->bass,
                                           levels[4][0], levels[5][0], levels[6][0], levels[7][0]);
        }
    }

    if (self->channel->flags & 8)
        FUNCTION(FloatFunction, 15)(SELF(15), 0.0f);
    else
        FUNCTION(FloatFunction, 15)(SELF(15), self->channel->frequency);
    return 0;
}

/* HighStakesCard_Update__FP4Mobyf -- 1312 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a card's animation: spinning in, flipping between its back and its face,
 * resting on either side, changing into another card and fading into place.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct HighStakesCardState {
    float idleTime;                 /* 0x00 */
    char pad_04;
    unsigned char linesActive;      /* 0x05 */
    char pad_06[2];
    int type;                       /* 0x08 */
    char pad_0C[0xC];
    int field_18;                   /* 0x18 */
    char pad_1C[8];
    Line_Group lines;               /* 0x24 */
    MATRIX3 basis;                  /* 0x84 */
    float angle;                    /* 0xA8 */
    unsigned int sound;             /* 0xAC */
} HighStakesCardState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    HighStakesCardState *state;     /* 0x58 */
    char pad_5C[0x14];
    float progress;                 /* 0x70 */
} Moby;

#define PI 3.14159274f

extern const VEC3 G_UpVector;
extern int rand(void);
extern void Line_Stop__FP10Line_Group(Line_Group *lines);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern void VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(MATRIX4 *dst, const MATRIX3 *src);
extern void VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(MATRIX4 *m, float x, float y, float z, float angle);
extern void HighStakesCard_DrawPartial__FP4Moby19HighStakesCardTypesfb(Moby *self, int type, float amount, int front);
extern void HighStakesCard_DrawPop__FP4Moby(Moby *self);
extern void HighStakesCard_DrawOn__FP4Moby19HighStakesCardTypes(Moby *self, int type);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

/* Brings a value that left a cyclic range back in at the other end; returns the new value. */
static __inline__ float WrapRange(float *value, float low, float high)
{
    float x = *value;

    if (x < low)
        x = *value = high - (low - x);
    else if (x > high)
        x = *value = x - high + low;
    return x;
}

/* Spins the card about the vertical from its resting orientation. */
static __inline__ void Spin(Moby *self, HighStakesCardState *state)
{
    VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&self->matrix, &state->basis);
    state->angle += 0.16639608f;
    WrapRange(&state->angle, -PI, PI);
    VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(&self->matrix, G_UpVector.x, G_UpVector.y, G_UpVector.z, state->angle);
}

void HighStakesCard_Update__FP4Mobyf(Moby *self, float dt)
{
    HighStakesCardState *state = self->state;

    if (state->linesActive && self->mode != 7 && self->mode != 8 && self->mode != 9) {
        Line_Stop__FP10Line_Group(&state->lines);
        state->linesActive = 0;
    }
    self->progress += 0.026482759f;
    switch (self->mode) {
    case 0:
        break;
    case 1:
        Spin(self, state);
        HighStakesCard_DrawPartial__FP4Moby19HighStakesCardTypesfb(self, 0, self->progress, 1);
        if (self->progress > 1.0f) {
            self->mode = 5;
            state->idleTime = RandomFloat(0.0f, 1.0f);
            VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&self->matrix, &state->basis);
            SOUND_StopPositionalSound__FUib(state->sound, 1);
        }
        break;
    case 2:
        Spin(self, state);
        HighStakesCard_DrawPartial__FP4Moby19HighStakesCardTypesfb(self, state->type, self->progress + 1.0f, 1);
        if (self->progress > 1.0f) {
            self->mode = 0;
            HighStakesCard_DrawPop__FP4Moby(self);
            VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&self->matrix, &state->basis);
        }
        break;
    case 3:
        VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&self->matrix, &state->basis);
        HighStakesCard_DrawPartial__FP4Moby19HighStakesCardTypesfb(self, state->type, self->progress, 1);
        HighStakesCard_DrawPartial__FP4Moby19HighStakesCardTypesfb(self, 0, self->progress + 1.0f, 0);
        if (self->progress > 1.0f) {
            self->mode = 6;
            state->idleTime = RandomFloat(0.0f, 1.0f);
            VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&self->matrix, &state->basis);
        }
        break;
    case 4:
        VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&self->matrix, &state->basis);
        HighStakesCard_DrawPartial__FP4Moby19HighStakesCardTypesfb(self, 0, self->progress, 0);
        HighStakesCard_DrawPartial__FP4Moby19HighStakesCardTypesfb(self, state->type, self->progress + 1.0f, 1);
        if (self->progress > 1.0f) {
            self->mode = 5;
            state->idleTime = RandomFloat(0.0f, 1.0f);
            VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&self->matrix, &state->basis);
        }
        break;
    case 5:
        HighStakesCard_DrawOn__FP4Moby19HighStakesCardTypes(self, 0);
        break;
    case 6:
        HighStakesCard_DrawOn__FP4Moby19HighStakesCardTypes(self, state->type);
        break;
    case 7:
        HighStakesCard_DrawPartial__FP4Moby19HighStakesCardTypesfb(self, state->type, self->progress + 1.0f, 1);
        if (self->progress > 1.0f) {
            state->type = self->phase & 0x7F;
            self->mode = 8;
            self->phase = self->phase >> 7;
            HighStakesCard_DrawPop__FP4Moby(self);
            VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&self->matrix, &state->basis);
        }
        break;
    case 8:
        if (self->progress > 1.25f) {
            if (self->phase)
                self->mode = 1;
            else
                self->mode = 9;
            self->progress = 0.0f;
        }
        break;
    case 9:
        HighStakesCard_DrawPartial__FP4Moby19HighStakesCardTypesfb(self, state->type, self->progress, 1);
        if (self->progress > 1.0f) {
            if (state->linesActive)
                Line_Stop__FP10Line_Group(&state->lines);
            state->linesActive = 0;
            self->mode = 6;
            state->idleTime = RandomFloat(0.0f, 1.0f);
            self->progress = 0.0f;
            VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&self->matrix, &state->basis);
            state->field_18 = 0;
            SOUND_StopPositionalSound__FUib(state->sound, 1);
        }
        break;
    }
}

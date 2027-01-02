/* GCSPOPPLER_AppearStateUpdate__FPv -- 908 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Plays the arrival of a poppler on the mission screen: it slides in from an
 * offset with an eased progress, unwinds its spin and then changes state.
 */

typedef unsigned char u8;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

struct MATRIX43;
struct MotorData;
typedef void (*MotorUpdate)(struct MATRIX43 *matrix, struct MotorData *data, float dt);

typedef struct Motor {
    int words[68];
} Motor;

typedef struct Self {
    int f00;                                /* 0x00 */
    int state;                              /* 0x04 */
    float progress;                         /* 0x08 */
    float speed;                            /* 0x0C */
    float slowDownAt;                       /* 0x10 */
    float slowDownScale;                    /* 0x14 */
    float slideScale;                       /* 0x18 */
    VEC3 offset;                            /* 0x1C */
    MATRIX3 startMatrix;                    /* 0x28 */
    u8 motorStarted;                        /* 0x4C */
    float spinDelay;                        /* 0x50 */
    float spinSpeed;                        /* 0x54 */
    VEC3 axis;                              /* 0x58 */
    float spinAngle;                        /* 0x64 */
    char pad_68[0x14];
    MATRIX3 matrix;
    VEC3 position;
    char pad_ac[0x64];
    Motor motor;
    VEC3 home;
    char pad_22C[0xA0];
    float fade;                             /* 0x2CC */
} Self;

typedef struct StateInfo {
    int f00;                                /* 0x00 */
    int f04;                                /* 0x04 */
    void (*enter)(Self *self);              /* 0x08 */
    void (*leave)(Self *self);              /* 0x0C */
    int rest[3];                            /* 0x10 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;
} StateTable;

extern StateTable D_L24_0025C188;
extern float cosf(float x);
extern float sqrtf(float x);
extern float floorf(float x);

extern void GCSENEMY_IdentityMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(
    struct MATRIX43 *matrix, struct MotorData *data, float dt);

extern void GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(
    Motor *motor, MotorUpdate update, float blendTime);

extern void LeftMulRotateAxisZInternal__FP4VEC3T0PC4VEC3T2ff(VEC3 *out0, VEC3 *out1,
    const VEC3 *row0, const VEC3 *row1, float s, float c);

extern void MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(MATRIX3 *out,
    const MATRIX3 *m, int op, float x, float y, float z, float s, float c);

extern void VEC_CopyMat__FP7MATRIX3PC7MATRIX3(MATRIX3 *out, const MATRIX3 *m);

static __inline__ void VEC_Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SinCos(float angle, float *s, float *c)
{
    *c = cosf(angle);
    *s = sqrtf(1.0f - *c * *c);
    if (angle < 0.0f) {
        *s = -*s;
    }
}

/* Fast then slow: linear at first, then quadratic. */
static __inline__ float SlideAmount(float t, float scale, float slowDownAt, float slowDownScale)
{
    float left = scale - t * scale;

    if (slowDownAt * scale <= left) {
        return 2.0f * (t * scale);
    }
    return 1.0f - (1.0f - t) * slowDownScale * left;
}

static __inline__ float EaseInOut(float t)
{
    if (t < 0.5f) {
        return 2.0f * t * t;
    }
    return 1.0f - 2.0f * (1.0f - t) * (1.0f - t);
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.15915494f + 0.5f) * 6.2831855f;
}

/* Turns a matrix about its Z axis. */
static __inline__ void RotateZ(MATRIX3 *out, const MATRIX3 *m, float angle)
{
    float s;
    float c;

    SinCos(angle, &s, &c);
    LeftMulRotateAxisZInternal__FP4VEC3T0PC4VEC3T2ff(&out->row[0], &out->row[1],
        &m->row[0], &m->row[1], s, c);
    VEC_Copy(&out->row[2], &m->row[2]);
}

static __inline__ void RotateAxis(MATRIX3 *out, const MATRIX3 *m, const VEC3 *axis, float angle)
{
    float s;
    float c;

    SinCos(angle, &s, &c);
    MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(out, m, 0,
        axis->x, axis->y, axis->z, s, c);
}

static __inline__ void ChangeState(Self *self, int state)
{
    const StateInfo *info = &D_L24_0025C188.states[self->state];

    if (info->leave != 0) {
        info->leave(self);
    }
    self->state = state;
    info = &D_L24_0025C188.states[state];
    if (info->enter != 0) {
        info->enter(self);
    }
}

void GCSPOPPLER_AppearStateUpdate__FPv(Self *self)
{
    float t = self->progress + self->speed;
    float spin;

    if (t >= 1.0f) {
        VEC_Add(&self->position, &self->home, &self->offset);
        ChangeState(self, 3);
        return;
    }
    self->progress = t;
    VEC_AddScaled(&self->position, &self->home, &self->offset,
        SlideAmount(t, self->slideScale, self->slowDownAt, self->slowDownScale));

    spin = t * self->spinSpeed + self->spinDelay;
    if (spin >= 0.0f) {
        MATRIX3 matrix;
        float amount;
        float swing;
        float angle;

        if (!self->motorStarted) {
            self->motorStarted = 1;
            GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(
                &self->motor,
                GCSENEMY_IdentityMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf,
                1.0f / (0.35f * 25.0f));
        }
        amount = EaseInOut(spin);
        angle = WrapAngle(self->spinAngle * amount);
        swing = amount * 3.1415927f;
        RotateZ(&matrix, &self->startMatrix, angle);
        RotateAxis(&matrix, &matrix, &self->axis, swing);
        VEC_CopyMat__FP7MATRIX3PC7MATRIX3(&self->matrix, &matrix);
        self->fade = 1.0f - amount;
    }
}

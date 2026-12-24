/* GCSLANCER_AppearStateEnter__FPv -- 684 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the glide of a lancer from its start point to its end point: the
 * timing of the ease, the pose facing the way of the glide, and the wiggle
 * motor.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10B650.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 row[3];
} MATRIX3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} QUAT;

typedef struct {
    char pad_00[0xC];
    float speed;         /* 0x0C */
    float accel;         /* 0x10 */
    char pad_14[0xB4];
    char wiggleMotor[4]; /* 0xC8 */
} GCSLANCER_Config;

typedef struct {
    char pad_00[8];
    float time;               /* 0x008 */
    float rate;               /* 0x00C */
    float cruise;             /* 0x010 */
    float cruiseInv;          /* 0x014 */
    float restInv;            /* 0x018 */
    VEC3 delta;               /* 0x01C */
    unsigned char unk_28;     /* 0x028 */
    char pad_29[3];
    float fadeBase;           /* 0x02C */
    float fadeRate;           /* 0x030 */
    char pad_34[0x74];
    QUAT rotation;            /* 0x0A8 */
    VEC3 pos;                 /* 0x0B8 */
    char pad_C4[4];
    char motor[0x110];        /* 0x0C8 */
    VEC3 start;               /* 0x1D8 */
    char pad_1E4[0xC];
    VEC3 end;                 /* 0x1F0 */
    QUAT targetRotation;      /* 0x1FC */
    char pad_20C[0x18];
    GCSLANCER_Config *config; /* 0x224 */
    char pad_228[0x74];
    float unk_29C;            /* 0x29C */
} GCSLANCER_Actor;

extern MATRIX3 D_L24_003A3078;

extern float sqrtf(float x);
extern void MU_FitSCurveTail__FPfN20fff(float *ramp, float *total, float *cruise, float distance, float speed, float accel);
extern void GCSLANCER_GetFacingMatrix__FP7MATRIX3PC4VEC3(MATRIX3 *m, VEC3 *direction);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(QUAT *q, MATRIX3 *m);
extern char *GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(char *motor, void (*update)(void *m, void *data, float weight));
extern void GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(char *data, char *config);
extern void GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(void *m, void *data, float weight);

static __inline__ void Sub(VEC3 *out, VEC3 *a, VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(VEC3 *out, VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float LengthSq(VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Length(VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void NormalizeOr(VEC3 *out, VEC3 *v, VEC3 *fallback)
{
    float lengthSq;
    float inv;

    lengthSq = LengthSq(v);
    if (lengthSq < 9.53674316e-07f) {
        Copy(out, fallback);
    } else {
        inv = 1.0f / sqrtf(lengthSq);
        out->x = inv * v->x;
        out->y = inv * v->y;
        out->z = inv * v->z;
    }
}

void GCSLANCER_AppearStateEnter__FPv(GCSLANCER_Actor *self)
{
    VEC3 delta;
    VEC3 direction;
    MATRIX3 facing;
    float ramp;
    float total;
    float cruise;
    float rate;
    float fade;
    float fadeRate;
    float fadeBase;
    float speed;
    float accel;
    float distance;
    MATRIX3 *camera = &D_L24_003A3078;
    GCSLANCER_Config *config = self->config;

    Sub(&delta, &self->end, &self->start);
    NormalizeOr(&direction, &delta, &camera->row[2]);
    speed = config->speed;
    accel = config->accel;
    distance = Length(&delta);
    MU_FitSCurveTail__FPfN20fff(&ramp, &total, &cruise, distance, speed, accel);
    rate = 1.0f / total;
    fade = ramp * rate;
    fadeRate = 1.0f / (1.0f - fade);
    fadeBase = -fade * fadeRate;
    GCSLANCER_GetFacingMatrix__FP7MATRIX3PC4VEC3(&facing, &direction);
    self->time = 0.0f;
    self->rate = rate;
    self->cruise = cruise;
    self->cruiseInv = 1.0f / cruise;
    self->restInv = 1.0f / (2.0f - cruise);
    self->delta = delta;
    self->fadeBase = fadeBase;
    self->fadeRate = fadeRate;
    self->unk_28 = 0;
    Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&self->rotation, &facing);
    self->pos = self->start;
    self->targetRotation = self->rotation;
    GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(
        GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(
            self->motor, GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf),
        config->wiggleMotor);
    self->unk_29C = 1.0f;
}

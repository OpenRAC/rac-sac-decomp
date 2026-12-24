/* GCSLETTER_AppearStateEnter__FPv -- 1080 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the flight of a letter from its start point to its goal: the
 * timing of the ease, a basis along the way with a random roll axis and the
 * roll angle, the first pose, and the wiggle motor.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_111E38.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 side;
    VEC3 up;
    VEC3 forward;
} MATRIX3;

typedef struct {
    char pad_00[0xC];
    float speed;         /* 0x0C */
    float accel;         /* 0x10 */
    float turn;          /* 0x14 */
    char pad_18[0x7C];
    char wiggleMotor[4]; /* 0x94 */
} GCSLETTER_Config;

typedef struct {
    char pad_00[8];
    float time;               /* 0x008 */
    float rate;               /* 0x00C */
    float cruise;             /* 0x010 */
    float cruiseInv;          /* 0x014 */
    float restInv;            /* 0x018 */
    VEC3 delta;               /* 0x01C */
    MATRIX3 basis;            /* 0x028 */
    unsigned char unk_4C;     /* 0x04C */
    float fadeBase;           /* 0x050 */
    float fadeRate;           /* 0x054 */
    VEC3 axis;                /* 0x058 */
    float roll;               /* 0x064 */
    int unk_68;               /* 0x068 */
    MATRIX3 rotation;         /* 0x06C */
    VEC3 pos;                 /* 0x090 */
    char pad_9C[0x64];
    char motor[0x110];        /* 0x100 */
    VEC3 start;               /* 0x210 */
    VEC3 goal;                /* 0x21C */
    char pad_228[0x1C];
    GCSLETTER_Config *config; /* 0x244 */
} GCSLETTER_Actor;

extern MATRIX3 D_L24_003A3078;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern void MU_FitSCurveTail__FPfN20fff(float *ramp, float *total, float *cruise, float distance, float speed, float accel);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *side, VEC3 *up, VEC3 *forward, VEC3 *reference, VEC3 *alternate);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(VEC3 *out, VEC3 *v, const VEC3 *axis, float sine, float cosine);
extern void VEC_CopyMat__FP7MATRIX3PC7MATRIX3(MATRIX3 *out, const MATRIX3 *m);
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

static __inline__ float Dot(VEC3 *a, VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void BuildBasis(MATRIX3 *out, VEC3 *forward, MATRIX3 *world)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&out->side, &out->up, forward, &world->up, &world->side);
    Copy(&out->forward, forward);
}

static __inline__ float Sign(float x)
{
    float sign;

    sign = 1.0f;
    if (x < 0.0f) {
        sign = -1.0f;
    }
    return sign;
}

static __inline__ void NormalizeOr(VEC3 *out, VEC3 *v, VEC3 *fallback)
{
    float lengthSq;
    float inv;

    lengthSq = Dot(v, v);
    if (lengthSq < 9.53674316e-07f) {
        Copy(out, fallback);
    } else {
        inv = 1.0f / sqrtf(lengthSq);
        out->x = inv * v->x;
        out->y = inv * v->y;
        out->z = inv * v->z;
    }
}

static __inline__ float RandRange(float lo, float hi)
{
    float span;

    span = hi - lo;
    return lo + span * ((float)rand() * 4.65661287e-10f);
}

static __inline__ float SinFromCos(float cosine, float angle)
{
    float sineSq;
    float sine;

    sineSq = 1.0f - cosine * cosine;
    sine = sqrtf(sineSq);
    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

void GCSLETTER_AppearStateEnter__FPv(GCSLETTER_Actor *self)
{
    VEC3 delta;
    VEC3 direction;
    MATRIX3 basis;
    VEC3 axis;
    float ramp;
    float total;
    float cruise;
    GCSLETTER_Config *config;
    MATRIX3 *camera;
    float speed;
    float accel;
    float distance;
    float rate;
    float fade;
    float fadeBase;
    float fadeRate;
    float angle;
    float cosine;
    float sine;
    float roll;

    config = self->config;
    camera = &D_L24_003A3078;
    Sub(&delta, &self->goal, &self->start);
    NormalizeOr(&direction, &delta, &camera->forward);
    speed = config->speed;
    accel = config->accel;
    distance = Length(&delta);
    MU_FitSCurveTail__FPfN20fff(&ramp, &total, &cruise, distance, speed, accel);
    rate = 1.0f / total;
    fade = ramp * rate;
    fadeRate = 1.0f / (1.0f - fade);
    fadeBase = -fade * fadeRate;
    BuildBasis(&basis, &direction, camera);
    angle = RandRange(-3.14159274f, 3.14159274f);
    cosine = cosf(angle);
    sine = SinFromCos(cosine, angle);
    RotateVec3__FP4VEC3PC4VEC3T1ff(&axis, &basis.up, &basis.forward, sine, cosine);
    roll = -atan2f(2.0f * cosine * Dot(&basis.side, &axis), 2.0f * cosine * cosine - 1.0f);
    self->time = 0.0f;
    self->rate = rate;
    self->cruise = cruise;
    self->cruiseInv = 1.0f / cruise;
    self->restInv = 1.0f / (2.0f - cruise);
    self->delta = delta;
    self->basis = basis;
    self->fadeBase = fadeBase;
    self->fadeRate = fadeRate;
    self->unk_4C = 0;
    self->axis = axis;
    self->roll = roll + config->turn * Sign(roll);
    VEC_CopyMat__FP7MATRIX3PC7MATRIX3(&self->rotation, &basis);
    Copy(&self->pos, &self->start);
    GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(
        GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(
            self->motor, GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf),
        config->wiggleMotor);
}

/* GCSPOPPLER_LaunchStateUpdate__FPv -- 2016 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies a launched poppler towards its home point: steers and limits the velocity, turns
 * the body along the flight and, once it is near enough or has been off course for too
 * long, blends into the idle pose and changes to the next state.
 * Adapted from rac-sac-decomp src/levels/shared/GCSPOPPLER_AppearStateUpdate__FPv.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

struct MotorData;

typedef void (*MotorUpdate)(MATRIX43 *matrix, struct MotorData *data, float dt);

typedef struct Motor {
    char data[0x11C];
} Motor;

typedef struct GCSPOPPLER_Config {
    char pad_00[0x18];
    float steerSpeed;                       /* 0x18 */
    float maxSpeed;                         /* 0x1C */
    char pad_20[0x18];
    float blendDistance;                    /* 0x38 */
    float blendTimeMin;                     /* 0x3C */
    float blendTimeMax;                     /* 0x40 */
    float drag;                             /* 0x44 */
    float launchDecay;                      /* 0x48 */
    float inverseSpeed;                     /* 0x4C */
} GCSPOPPLER_Config;

typedef struct GCSPOPPLER_Actor {
    int f00;                                /* 0x00 */
    int state;                              /* 0x04 */
    VEC3 flightPos;                         /* 0x08 */
    VEC3 velocity;                          /* 0x14 */
    VEC3 launchForce;                       /* 0x20 */
    float launchWeight;                     /* 0x2C */
    float blend;                            /* 0x30 */
    float blendRate;                        /* 0x34 */
    float offCourseTimer;                   /* 0x38 */
    unsigned char blending;                 /* 0x3C */
    char pad_3D[0x3F];
    MATRIX3 matrix;                         /* 0x7C */
    VEC3 position;                          /* 0xA0 */
    MATRIX43 motorMatrix;                   /* 0xAC */
    MATRIX43 drawMatrix;                    /* 0xDC */
    char pad_10C[4];
    Motor motor;                            /* 0x110 */
    VEC3 home;                              /* 0x22C */
    VEC3 aimDir;                            /* 0x238 */
    float scale;                            /* 0x244 */
    char pad_248[0xC];
    GCSPOPPLER_Config *config;              /* 0x254 */
    char pad_258[0x74];
    float fade;                             /* 0x2CC */
} GCSPOPPLER_Actor;

typedef struct StateInfo {
    int f00;                                /* 0x00 */
    int f04;                                /* 0x04 */
    void (*enter)(GCSPOPPLER_Actor *self);  /* 0x08 */
    void (*leave)(GCSPOPPLER_Actor *self);  /* 0x0C */
    int rest[3];                            /* 0x10 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;
} StateTable;

extern StateTable D_L24_0025C188;
extern VEC3 D_L24_003A2EC8;
extern MATRIX43 D_L24_003A3078;
extern VEC3 G_ZeroVector;
extern float sqrtf(float x);
extern float fabsf(float x);
extern void GCSPOPPLER_AimAtTarget__FP16GCSPOPPLER_ActorPC4VEC3(GCSPOPPLER_Actor *self, const VEC3 *target);
extern void SlerpVec3__FP4VEC3PC4VEC3T1f(VEC3 *out, const VEC3 *a, const VEC3 *b, float t);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up,
    const VEC3 *forward, const VEC3 *worldUp, const VEC3 *worldLeft);
extern void GCSENEMY_IdentityMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(
    MATRIX43 *matrix, struct MotorData *data, float dt);
extern void GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(
    Motor *motor, MotorUpdate update, float rate);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int op, MATRIX43 *m, float x, float y, float z);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void VEC_Scale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static __inline__ void VEC_ScaleBy(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void VEC_AddTo(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void VEC_Neg(VEC3 *out, const VEC3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ float VEC_Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float VEC_Length(const VEC3 *a)
{
    return sqrtf(VEC_Dot(a, a));
}

static __inline__ void VEC_Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    float s = 1.0f - t;

    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

/* Returns the length; a vector that is too short gives the fallback direction. */
static __inline__ float VEC_NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float len2 = VEC_Dot(v, v);
    float len;
    float inv;

    if (len2 < 9.5367431640625e-7f) {
        VEC_Copy(out, fallback);
        return 0.0f;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    VEC_Scale(out, v, inv);
    return len;
}

static __inline__ float EaseInOut(float t)
{
    if (t < 0.5f) {
        return 2.0f * t * t;
    }
    return 1.0f - 2.0f * (1.0f - t) * (1.0f - t);
}

/* Completes a matrix whose third row points along forward. */
static __inline__ void MAT_LookAlong(MATRIX3 *out, const VEC3 *forward, const VEC3 *up)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&out->row[0], &out->row[1], forward, up, &out->row[0]);
    VEC_Copy(&out->row[2], forward);
}

/* Larger of a value and zero, without a branch. */
static __inline__ float ClampPositive(float x)
{
    return (x + fabsf(x)) * 0.5f;
}

/* Keeps a value between two limits, without a branch. */
static __inline__ float ClampRange(float x, float lo, float hi)
{
    float low = x + lo + fabsf(lo - x);
    float high = hi + hi;

    return (low + high - fabsf(high - low)) * 0.25f;
}

static __inline__ void ChangeState(GCSPOPPLER_Actor *self, int state)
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

void GCSPOPPLER_LaunchStateUpdate__FPv(GCSPOPPLER_Actor *self)
{
    GCSPOPPLER_Config *config = self->config;
    const MATRIX43 *world = &D_L24_003A3078;
    unsigned char blending = self->blending;
    float blend = 0.0f;
    float launchWeight;
    float distance;
    float speed;
    VEC3 toHome;
    VEC3 homeDir;
    VEC3 steer;
    VEC3 force;
    VEC3 flightDir;
    VEC3 forward;
    VEC3 up;

    if (blending) {
        blend = self->blend + self->blendRate;
        if (blend > 1.0f) {
            VEC_Copy(&self->position, &self->home);
            ChangeState(self, 3);
            return;
        }
        self->blend = blend;
    }

    launchWeight = ClampPositive(self->launchWeight - config->launchDecay);
    self->launchWeight = launchWeight;
    VEC_Sub(&toHome, &self->home, &self->flightPos);
    distance = VEC_Length(&toHome);
    if (distance > 0.0009765625f) {
        VEC_Scale(&homeDir, &toHome, 1.0f / distance);
        VEC_Scale(&steer, &homeDir, config->steerSpeed);
    } else {
        VEC_Copy(&homeDir, &self->matrix.row[2]);
        VEC_Copy(&steer, &G_ZeroVector);
    }
    VEC_Lerp(&force, &steer, &self->launchForce, launchWeight);

    VEC_ScaleBy(&self->velocity, config->drag);
    VEC_AddTo(&self->velocity, &force);
    speed = VEC_NormalizeOr(&flightDir, &self->velocity, &self->matrix.row[2]);
    if (speed > config->maxSpeed) {
        VEC_Scale(&self->velocity, &flightDir, config->maxSpeed);
        self->fade = 1.0f;
    } else {
        self->fade = speed * config->inverseSpeed;
    }
    VEC_AddTo(&self->flightPos, &self->velocity);

    VEC_NormalizeOr(&forward, &force, &self->matrix.row[2]);
    VEC_Neg(&up, &flightDir);

    if (blending) {
        VEC3 blendForward;
        VEC3 blendUp;

        blend = EaseInOut(blend);
        VEC_Lerp(&self->position, &self->flightPos, &self->home, blend);
        GCSPOPPLER_AimAtTarget__FP16GCSPOPPLER_ActorPC4VEC3(self, &D_L24_003A2EC8);
        SlerpVec3__FP4VEC3PC4VEC3T1f(&blendForward, &forward, &self->aimDir, blend);
        SlerpVec3__FP4VEC3PC4VEC3T1f(&blendUp, &up, &world->row[1], blend);
        MAT_LookAlong(&self->matrix, &blendForward, &blendUp);
        self->fade = (1.0f - blend) * 0.0f + 1.0f;
    } else {
        float timer;

        VEC_Copy(&self->position, &self->flightPos);
        MAT_LookAlong(&self->matrix, &forward, &up);
        if (fabsf(VEC_Dot(&homeDir, &flightDir)) < 0.17f) {
            timer = self->offCourseTimer - 1.0f;
        } else {
            timer = 25.0f;
        }
        self->offCourseTimer = timer;
        if (distance <= config->blendDistance || timer < 0.0f) {
            self->blending = 1;
            self->blendRate = 1.0f / ClampRange(distance * config->inverseSpeed,
                config->blendTimeMin, config->blendTimeMax);
            self->blend = 0.0f;
            GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(
                &self->motor,
                GCSENEMY_IdentityMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf,
                self->blendRate);
        }
    }
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&self->drawMatrix, &self->motorMatrix, (MATRIX43 *)&self->matrix);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &self->drawMatrix, self->scale, self->scale, self->scale);
}

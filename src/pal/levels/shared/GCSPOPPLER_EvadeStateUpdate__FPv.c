/* GCSPOPPLER_EvadeStateUpdate__FPv -- 564 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves an evading poppler along its evade path: keeps it aimed at the target, eases
 * the progress in and out, places and rolls the actor, and switches to the next
 * state once the path is done.
 * Adapted from rac-sac-decomp src/levels/shared/GCSPOPPLER_AppearStateUpdate__FPv.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct GCSPOPPLER_Config {
    char pad_00[0xB8];
    float evadeSpeed;                       /* 0xB8 */
    float evadeRamp;                        /* 0xBC */
    float evadeRoll;                        /* 0xC0 */
} GCSPOPPLER_Config;

typedef struct GCSPOPPLER_Actor {
    int f00;                                /* 0x00 */
    int state;                              /* 0x04 */
    float progress;                         /* 0x08 */
    float shootDelay;                       /* 0x0C */
    float *rollAngle;                       /* 0x10 */
    char pad_14[0x58];
    VEC3 evadeDir;                          /* 0x6C */
    float evadeDistance;                    /* 0x78 */
    MATRIX3 matrix;                         /* 0x7C */
    VEC3 position;                          /* 0xA0 */
    char pad_AC[0x180];
    VEC3 home;                              /* 0x22C */
    VEC3 aimDir;                            /* 0x238 */
    char pad_244[0xC];
    float aimSpeed;                         /* 0x250 */
    GCSPOPPLER_Config *config;              /* 0x254 */
} GCSPOPPLER_Actor;

typedef struct StateInfo {
    int f00;                                /* 0x00 */
    int f04;                                /* 0x04 */
    void (*enter)(GCSPOPPLER_Actor *self);     /* 0x08 */
    void (*leave)(GCSPOPPLER_Actor *self);     /* 0x0C */
    int rest[3];                            /* 0x10 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;
} StateTable;

extern StateTable D_L24_0025C188;
extern VEC3 D_L24_003A2EC8;
extern MATRIX3 D_L24_003A30A8;
extern float floorf(float x);
extern void GCSPOPPLER_AimAtTarget__FP16GCSPOPPLER_ActorPC4VEC3(GCSPOPPLER_Actor *self, const VEC3 *target);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(VEC3 *current, float *speed,
    const VEC3 *target, float dt, float damping);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up,
    const VEC3 *forward, const VEC3 *worldUp, const VEC3 *worldLeft);

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Speeds up during the first part, slows down during the last one, linear between. */
static __inline__ float EaseRamp(float t, float ramp)
{
    float rampEnd = 1.0f - ramp;

    if (t < ramp) {
        return t * 0.5f * t / (ramp * rampEnd);
    }
    if (t > rampEnd) {
        return 1.0f - (1.0f - t) * 0.5f * (1.0f - t) / (ramp * rampEnd);
    }
    return (t - ramp * 0.5f) / rampEnd;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.15915494f + 0.5f) * 6.2831855f;
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Completes a matrix whose third row points along forward. */
static __inline__ void MAT_LookAlong(MATRIX3 *out, const VEC3 *forward, const MATRIX3 *world)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&out->row[0], &out->row[1], forward,
        &world->row[1], &out->row[0]);
    VEC_Copy(&out->row[2], forward);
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

void GCSPOPPLER_EvadeStateUpdate__FPv(GCSPOPPLER_Actor *self)
{
    GCSPOPPLER_Config *config = self->config;
    const MATRIX3 *world = &D_L24_003A30A8;
    float t;
    float ease;
    float distance;

    GCSPOPPLER_AimAtTarget__FP16GCSPOPPLER_ActorPC4VEC3(self, &D_L24_003A2EC8);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&self->matrix.row[2], &self->aimSpeed,
        &self->aimDir, 5.0f * (1.0f / 25.0f), 0.8464817f);
    MAT_LookAlong(&self->matrix, &self->matrix.row[2], world);
    t = self->progress + config->evadeSpeed;
    if (t >= 1.0f) {
        ChangeState(self, 3);
        return;
    }
    self->progress = t;
    self->shootDelay -= 1.0f;
    ease = EaseRamp(t, config->evadeRamp);
    distance = self->evadeDistance * ease;
    VEC_AddScaled(&self->position, &self->home, &self->evadeDir, distance);
    *self->rollAngle = WrapAngle(distance * config->evadeRoll);
}

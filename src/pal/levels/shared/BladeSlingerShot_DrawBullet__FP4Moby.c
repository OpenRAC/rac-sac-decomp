/* BladeSlingerShot_DrawBullet__FP4Moby -- 768 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the two dust trails of the shot, both in a cone that opens against its up axis.
 * The second trail is emitted from the first emitter as well.
 * Adapted from rac-sac-decomp src/levels/24_giantclank/GCLASER_DoChargeEffect__FP4Moby_L24.c.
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

typedef struct ShotState {
    char pad_00[0x14];
    float emitTime[2];              /* 0x14 */
} ShotState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    ShotState *state;               /* 0x58 */
} Moby;

struct DUST_Config;

typedef struct DUST_ConeEmitter {
    VEC3 right;                     /* 0x00 */
    VEC3 forward;                   /* 0x0C */
    VEC3 up;                        /* 0x18 */
    VEC3 pos;                       /* 0x24 */
    float cosAngle;                 /* 0x30 */
    float innerRadius;              /* 0x34 */
    float outerRadius;              /* 0x38 */
    const struct DUST_Config *config; /* 0x3C */
    VEC3 velocity;                  /* 0x40 */
    Moby *parent;                   /* 0x4C */
} DUST_ConeEmitter;

extern int D_L16_00275D10;
extern int D_L16_00275D14;
extern const struct DUST_Config D_L16_002B7540;
extern const struct DUST_Config D_L16_002B7578;

extern float floorf(float x);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count,
                                                     float first, float step);

static __inline__ void VEC_Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Negate(VEC3 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void VEC_Scale(VEC3 *out, const VEC4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

/* Emits as many particles as fit in the time gathered so far, and keeps the rest. */
static __inline__ void EmitOverTime(int system, const DUST_ConeEmitter *emitter, float *time, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *time;
    float total = start + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)count, (1.0f - start) * step, step);
        *time = total - count;
    } else {
        *time = total;
    }
}

void BladeSlingerShot_DrawBullet__FP4Moby(Moby *self)
{
    ShotState *state = self->state;
    DUST_ConeEmitter core;
    DUST_ConeEmitter smoke;

    VEC_Scale(&core.velocity, &self->up, MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * 0.4f);
    VEC_Copy(&core.pos, &self->pos);
    VEC_Negate(&core.up, &self->up);
    VEC_Copy(&core.right, &self->right);
    VEC_Copy(&core.forward, &self->forward);
    core.cosAngle = 0.9238795f;
    core.innerRadius = 0.0f;
    core.outerRadius = 0.0f;
    core.config = &D_L16_002B7540;
    core.parent = 0;
    EmitOverTime(D_L16_00275D10, &core, &state->emitTime[0], 30.0f * (1.0f / 25.0f));

    VEC_Scale(&smoke.velocity, &self->up, MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * 0.4f);
    VEC_Copy(&smoke.pos, &self->pos);
    VEC_Negate(&smoke.up, &self->up);
    VEC_Copy(&smoke.right, &self->right);
    VEC_Copy(&smoke.forward, &self->forward);
    smoke.cosAngle = 0.9063078f;
    smoke.innerRadius = 0.0f;
    smoke.outerRadius = 0.0f;
    smoke.config = &D_L16_002B7578;
    smoke.parent = 0;
    EmitOverTime(D_L16_00275D14, &core, &state->emitTime[1], 30.0f * (1.0f / 25.0f));
}

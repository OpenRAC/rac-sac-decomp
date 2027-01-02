/* Arena3SentryGunMissle_DrawTail__FP4Moby -- 444 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the dust trail of the missile from a cone behind it.
 * Adapted from rac-sac-decomp src/levels/shared/BladeSlingerShot_DrawBullet__FP4Moby.c.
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

typedef struct MissileState {
    char pad_00[8];
    float emitTime;                 /* 0x08 */
} MissileState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    MissileState *state;               /* 0x58 */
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

extern int D_L14_00294A04;
extern const struct DUST_Config D_L14_002D3F60;

extern float floorf(float x);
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

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC4 *base, const VEC4 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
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

void Arena3SentryGunMissle_DrawTail__FP4Moby(Moby *self)
{
    MissileState *state = self->state;
    DUST_ConeEmitter tail;

    VEC_Scale(&tail.velocity, &self->up, 40.0f * (1.0f / 50.0f));
    tail.cosAngle = 0.9238795f;
    VEC_AddScaled(&tail.pos, &self->pos, &self->up, -0.8f);
    VEC_Negate(&tail.up, &self->up);
    VEC_Copy(&tail.right, &self->right);
    VEC_Copy(&tail.forward, &self->forward);
    tail.innerRadius = 0.0f;
    tail.outerRadius = 0.0f;
    tail.config = &D_L14_002D3F60;
    tail.parent = 0;
    EmitOverTime(D_L14_00294A04, &tail, &state->emitTime, 200.0f * (1.0f / 50.0f));
}

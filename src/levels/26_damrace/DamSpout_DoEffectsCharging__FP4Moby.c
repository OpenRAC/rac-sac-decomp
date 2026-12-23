/* DamSpout_DoEffectsCharging__FP4Moby -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits dust around a charging water spout, at a rate that falls as the charge rises.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 forward;                   /* 0x10 */
    float pad_1C;
    VEC3 up;                        /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
    char pad_40[0x18];
    struct DamSpoutState *state;    /* 0x58 */
} Moby;

typedef struct DamSpoutState {
    float dustCount;                /* 0x00 */
} DamSpoutState;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                       /* 0x00 */
    float minCount;                 /* 0x0C */
    float radius;                   /* 0x10 */
    float speed;                    /* 0x14 */
    float scale;                    /* 0x18 */
    const void *config;             /* 0x1C */
} DUST_SphereEmitter;

extern int D_L26_00203884;
extern char D_L26_00237210[];

extern float floorf(float x);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count,
                                                       float time, float timeStep);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Emits the whole particles of an accumulated count and keeps the fraction. */
static __inline__ void EmitDust(int system, const DUST_SphereEmitter *emitter, float *count, float rate)
{
    float minimum = emitter->minCount;
    float start = *count;
    float total = start + rate;
    float whole = floorf(total);

    if (whole > minimum) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)whole, (1.0f - start) * 2.0f, 2.0f);
        *count = total - whole;
    } else {
        *count = total;
    }
}

void DamSpout_DoEffectsCharging__FP4Moby(Moby *self)
{
    DamSpoutState *state = self->state;
    VEC3 pos;
    DUST_SphereEmitter emitter;

    CopyVector(&pos, &self->pos);
    CopyVector(&emitter.pos, &pos);
    emitter.minCount = 0.0f;
    emitter.radius = 1.75f;
    emitter.speed = 0.7f;
    emitter.scale = 1.0f;
    emitter.config = D_L26_00237210;
    EmitDust(D_L26_00203884, &emitter, &state->dustCount, 0.5f);
}

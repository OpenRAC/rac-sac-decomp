/* Arena4Sudzers_DoEffects__FP4Moby -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the foam of a sudzer brush at a steady rate from a sphere beside it;
 * the fraction of a particle left over is kept for the next frame.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct DUST_Config DUST_Config;

typedef struct DUST_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float unk_0C;                   /* 0x0C */
    float unk_10;                   /* 0x10 */
    float unk_14;                   /* 0x14 */
    float scale;                    /* 0x18 */
    const DUST_Config *config;      /* 0x1C */
} DUST_SphereEmitter;

typedef struct SudzerState {
    char pad_00[0x50];
    float emitted;                  /* 0x50 */
} SudzerState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    SudzerState *state;             /* 0x58 */
} Moby;

#define PARTICLES_PER_FRAME 0.0625f

extern VEC3 D_L21_002CC540;         /* offset of the foam from the brush */
extern int D_L21_0028D2E4;          /* particle system */
extern DUST_Config D_L21_0028D2E8;

extern float floorf(float x);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count,
                                                       float time, float timeStep);

static __inline__ void CopyPosition(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

/* Emits the whole particles that are due and keeps the fraction. */
static __inline__ void EmitSteadily(int system, const DUST_SphereEmitter *emitter, float *emitted, float rate)
{
    float timeStep = rate != 0.0f ? 1.0f / rate : 0.0f;
    float before = *emitted;
    float due = before + rate;
    float whole = floorf(due);

    if (whole > 0.0f) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)whole, (1.0f - before) * timeStep, timeStep);
        *emitted = due - whole;
    } else {
        *emitted = due;
    }
}

void Arena4Sudzers_DoEffects__FP4Moby(Moby *self)
{
    SudzerState *state = self->state;
    DUST_SphereEmitter emitter;
    VEC3 pos;

    CopyPosition(&pos, &self->pos);
    AddTo(&pos, &D_L21_002CC540);
    CopyPosition(&emitter.center, &pos);
    emitter.unk_10 = 0.0f;
    emitter.unk_0C = 0.0f;
    emitter.scale = 1.0f;
    emitter.unk_14 = 0.0f;
    emitter.config = &D_L21_0028D2E8;
    EmitSteadily(D_L21_0028D2E4, &emitter, &state->emitted, PARTICLES_PER_FRAME);
}

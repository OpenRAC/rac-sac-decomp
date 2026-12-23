/* ArenaMolotovCocktail_UpdateExplosionMushroom__FP4Moby -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the smoke mushroom of the explosion just above the object. The fraction
 * of a particle left over by a frame is kept for the next one.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GENPAR_PointVolume {
    VEC3 center;                    /* 0x00 */
} GENPAR_PointVolume;

typedef struct GENPAR_CrateSmokeOuterConfig GENPAR_CrateSmokeOuterConfig;

typedef struct ExplosionState {
    char pad_00[0x30];
    float smokeCount;               /* 0x30 */
} ExplosionState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    ExplosionState *state;          /* 0x58 */
} Moby;

/* What the smoke is made of and where it starts. */
typedef struct SmokeEmitter {
    const GENPAR_CrateSmokeOuterConfig *config; /* 0x00 */
    const GENPAR_PointVolume *volume;           /* 0x04 */
    const VEC3 *velocity;                       /* 0x08 */
} SmokeEmitter;

extern const GENPAR_CrateSmokeOuterConfig D_L03_00294F18;
extern const VEC3 D_L03_002D5498;
extern int D_L03_003DC7D4;

extern float floorf(float x);
extern void GENPAR_CrateSmokeOuterEmit__FiPC28GENPAR_CrateSmokeOuterConfigPC18GENPAR_PointVolumePC4VEC3iff(int system, const GENPAR_CrateSmokeOuterConfig *config, const GENPAR_PointVolume *volume, const VEC3 *velocity, int count, float time, float timeStep);

/* Particles emitted in each frame. */
#define SMOKE_RATE 3.0f

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void EmitSmoke(int system, const SmokeEmitter *emitter, float *count, float rate)
{
    float interval = 1.0f / rate;
    float start = *count;
    float total = start + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        GENPAR_CrateSmokeOuterEmit__FiPC28GENPAR_CrateSmokeOuterConfigPC18GENPAR_PointVolumePC4VEC3iff(system, emitter->config, emitter->volume, emitter->velocity, (int)whole, (1.0f - start) * interval, interval);
        *count = total - whole;
    } else {
        *count = total;
    }
}

void ArenaMolotovCocktail_UpdateExplosionMushroom__FP4Moby(Moby *self)
{
    ExplosionState *state = self->state;
    SmokeEmitter emitter;
    GENPAR_PointVolume volume;
    VEC3 offset;

    SetVec3(&offset, 0.0f, 0.2f, 0.0f);
    AddVec3(&volume.center, &self->pos, &offset);
    emitter.velocity = &D_L03_002D5498;
    emitter.volume = &volume;
    emitter.config = &D_L03_00294F18;
    EmitSmoke(D_L03_003DC7D4, &emitter, &state->smokeCount, SMOKE_RATE);
}

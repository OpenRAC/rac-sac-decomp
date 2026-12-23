/* Level08Turret_UpdateExplosionFlame__FP4Moby -- 588 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the two fire layers of a burning turret just above its base, then
 * draws the burnt splotch underneath.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaMolotovCocktail_UpdateExplosionFlame__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct GENPAR_FireConfig GENPAR_FireConfig;

typedef struct GENPAR_CircleXZUniformVolume {
    VEC3 center;                    /* 0x00 */
    float minRadiusSquared;         /* 0x0C */
    float maxRadiusSquared;         /* 0x10 */
    float radiusScale;              /* 0x14 */
} GENPAR_CircleXZUniformVolume;

typedef struct FireEmitter {
    const GENPAR_FireConfig *config;                /* 0x00 */
    const GENPAR_CircleXZUniformVolume *volume;     /* 0x04 */
    const VEC3 *velocity;                           /* 0x08 */
} FireEmitter;

typedef struct TurretState {
    char pad_00[0x9C];
    float innerEmission;            /* 0x9C */
    float outerEmission;            /* 0xA0 */
} TurretState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    TurretState *state;             /* 0x58 */
} Moby;

extern const GENPAR_FireConfig D_L22_0027D098;
extern const GENPAR_FireConfig D_L22_0027D0D8;
extern const VEC3 D_L22_002BB220;
extern const VEC3 D_L22_002BB230;
extern int D_L22_003C404C;
extern int D_L22_003C4050;

extern float floorf(float x);
extern void GENPAR_FireEmit__FiPC17GENPAR_FireConfigPC28GENPAR_CircleXZUniformVolumePC4VEC3iff(int system, const GENPAR_FireConfig *config, const GENPAR_CircleXZUniformVolume *volume, const VEC3 *velocity, int count, float time, float timeStep);
extern void Level08Turret_DrawSplotch__FP4Moby(Moby *self);

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void EmitFire(int system, const FireEmitter *emitter, float *emission, float amount)
{
    float timeStep = amount != 0.0f ? 1.0f / amount : 0.0f;
    float previous = *emission;
    float total = previous + amount;
    float whole = floorf(total);

    if (whole > 0.0f) {
        GENPAR_FireEmit__FiPC17GENPAR_FireConfigPC28GENPAR_CircleXZUniformVolumePC4VEC3iff(system, emitter->config, emitter->volume, emitter->velocity, (int)whole, (1.0f - previous) * timeStep, timeStep);
        *emission = total - whole;
    } else {
        *emission = total;
    }
}

void Level08Turret_UpdateExplosionFlame__FP4Moby(Moby *self)
{
    TurretState *state = self->state;
    FireEmitter inner;
    FireEmitter outer;
    GENPAR_CircleXZUniformVolume innerVolume;
    GENPAR_CircleXZUniformVolume outerVolume;
    VEC3 offset;

    SetVec3(&offset, 0.0f, 0.2f, 0.0f);
    AddVec3(&innerVolume.center, &self->pos, &offset);
    CopyVec3(&outerVolume.center, &innerVolume.center);
    innerVolume.minRadiusSquared = 0.5f;
    innerVolume.maxRadiusSquared = 1.0f;
    outerVolume.minRadiusSquared = 0.7f;
    outerVolume.maxRadiusSquared = 1.3f;
    inner.velocity = &D_L22_002BB220;
    outer.velocity = &D_L22_002BB230;
    inner.volume = &innerVolume;
    outer.volume = &outerVolume;
    inner.config = &D_L22_0027D098;
    outer.config = &D_L22_0027D0D8;
    innerVolume.radiusScale = (1.0f - 0.5f) / 2147483648.0f;
    outerVolume.radiusScale = (1.3f - 0.7f) / 2147483648.0f;
    EmitFire(D_L22_003C404C, &inner, &state->innerEmission, 0.35f);
    EmitFire(D_L22_003C4050, &outer, &state->outerEmission, 3.0f);
    Level08Turret_DrawSplotch__FP4Moby(self);
}

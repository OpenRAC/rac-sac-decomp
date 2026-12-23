/* ArenaMolotovCocktail_UpdateBottleFlame__FP4Moby -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the flame of the thrown bottle along the path its neck moved since the
 * last frame.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct GENPAR_FireConfig GENPAR_FireConfig;

typedef struct GENPAR_SweptSphereVolume {
    VEC3 center;                            /* 0x00 */
    VEC3 previousCenter;                    /* 0x0C */
    float minRadius;                        /* 0x18 */
    float maxRadius;                        /* 0x1C */
    float radiusScale;                      /* 0x20 */
} GENPAR_SweptSphereVolume;

typedef struct CocktailState {
    char pad_00[0x2C];
    float flameTime;                        /* 0x2C */
    char pad_30[8];
    VEC3 flamePos;                          /* 0x38 */
} CocktailState;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    CocktailState *state;                   /* 0x58 */
} Moby;

/* What the emitter passes on for every batch of particles. */
typedef struct FireEmitter {
    const GENPAR_FireConfig *config;        /* 0x00 */
    const GENPAR_SweptSphereVolume *volume; /* 0x04 */
    const VEC3 *velocity;                   /* 0x08 */
} FireEmitter;

extern const GENPAR_FireConfig D_L03_00294DD8;
extern const VEC3 D_L03_002D5448;
typedef struct ParticleSystem { int id; } ParticleSystem;

extern ParticleSystem D_L03_003DC7C0;
extern float floorf(float x);
extern void GENPAR_FireEmit__FiPC17GENPAR_FireConfigPC24GENPAR_SweptSphereVolumePC4VEC3iff(int system, const GENPAR_FireConfig *config, const GENPAR_SweptSphereVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Emits the whole particles that are due and keeps the fraction. */
static __inline__ void EmitAtRate(float *time, int system, const FireEmitter *emitter)
{
    float start = *time;
    float total = start + 0.5f;
    float whole = floorf(total);

    if (whole > 0.0f) {
        GENPAR_FireEmit__FiPC17GENPAR_FireConfigPC24GENPAR_SweptSphereVolumePC4VEC3iff(system, emitter->config, emitter->volume, emitter->velocity, (int)whole, (1.0f - start) * 2.0f, 2.0f);
        *time = total - whole;
    } else {
        *time = total;
    }
}

void ArenaMolotovCocktail_UpdateBottleFlame__FP4Moby(Moby *self)
{
    CocktailState *state = self->state;
    float radius = 0.0f;
    FireEmitter emitter;
    GENPAR_SweptSphereVolume volume;

    AddScaled(&volume.center, &self->pos, &self->forward, 0.5f);
    Copy(&volume.previousCenter, &state->flamePos);
    Copy(&state->flamePos, &volume.center);
    emitter.velocity = &D_L03_002D5448;
    emitter.volume = &volume;
    emitter.config = &D_L03_00294DD8;
    volume.maxRadius = radius;
    volume.minRadius = radius;
    volume.radiusScale = radius;
    EmitAtRate(&state->flameTime, D_L03_003DC7C0.id, &emitter);
}

/* VehicleObstacleWhirlpool_EmitEffects__FP4Moby -- 356 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the splash and the mist of the whirlpool: each has a count that grows
 * every frame, and its whole part is the number of particles emitted now.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GENPAR_ConeVolume {
    VEC3 axisX;                             /* 0x00 */
    VEC3 axisY;                             /* 0x0C */
    VEC3 axisZ;                             /* 0x18 */
    VEC3 center;                            /* 0x24 */
    float opening;                          /* 0x30 */
    float minRadius;                        /* 0x34 */
    float maxRadius;                        /* 0x38 */
    float minAngle;                         /* 0x3C */
    float maxAngle;                         /* 0x40 */
    float radiusStep;                       /* 0x44 */
    float openingStep;                      /* 0x48 */
    float angleStep;                        /* 0x4C */
} GENPAR_ConeVolume;

typedef struct GENPAR_WhirlpoolSplashConeEmitter {
    const void *config;                     /* 0x00 */
    const GENPAR_ConeVolume *volume;        /* 0x04 */
    const VEC3 *velocity;                   /* 0x08 */
} GENPAR_WhirlpoolSplashConeEmitter;

typedef struct WhirlpoolState {
    int unk_00;
    float mistCount;                        /* 0x04 */
    float splashCount;                      /* 0x08 */
} WhirlpoolState;

typedef struct Moby {
    char pad_00[0x58];
    WhirlpoolState *state;                  /* 0x58 */
} Moby;

typedef struct SystemVar {
    int id;
} SystemVar;

extern VEC3 G_ZeroVector;
extern SystemVar D_L17_001FAA68;
extern SystemVar D_L17_001FAA6C;
extern char D_L17_001FAA70[];
extern char D_L17_001FAAB8[];
extern void VehicleObstacleWhirlpool_Emit__FP4MobyiP33GENPAR_WhirlpoolSplashConeEmitterP17GENPAR_ConeVolumei(Moby *self, int system,
    GENPAR_WhirlpoolSplashConeEmitter *emitter, GENPAR_ConeVolume *volume, int count);

/* The steps turn a random number below 2^31 into a value of the range. */
static __inline__ void SetRanges(GENPAR_ConeVolume *volume, float opening, float minRadius, float maxRadius, float minAngle, float maxAngle)
{
    volume->opening = opening;
    volume->minRadius = minRadius;
    volume->maxRadius = maxRadius;
    volume->minAngle = minAngle;
    volume->maxAngle = maxAngle;
    volume->radiusStep = (maxRadius - minRadius) * (1.0f / 2147483648.0f);
    volume->openingStep = opening * (1.0f / 2147483648.0f);
    volume->angleStep = (maxAngle - minAngle) * (1.0f / 2147483648.0f);
}

void VehicleObstacleWhirlpool_EmitEffects__FP4Moby(Moby *self)
{
    WhirlpoolState *state = self->state;
    GENPAR_ConeVolume volume;
    GENPAR_WhirlpoolSplashConeEmitter emitter;
    int count;

    emitter.volume = &volume;
    emitter.velocity = &G_ZeroVector;
    SetRanges(&volume, 3.14159265f / 6.0f, 0.0f, 0.5f, 0.0f, 3.14159265f);
    emitter.config = D_L17_001FAA70;
    state->splashCount += 96.0f;
    count = (int)state->splashCount;
    VehicleObstacleWhirlpool_Emit__FP4MobyiP33GENPAR_WhirlpoolSplashConeEmitterP17GENPAR_ConeVolumei(self, D_L17_001FAA68.id, &emitter, &volume, count);
    state->splashCount -= count;
    emitter.config = D_L17_001FAAB8;
    state->mistCount += 24.0f;
    count = (int)state->mistCount;
    VehicleObstacleWhirlpool_Emit__FP4MobyiP33GENPAR_WhirlpoolSplashConeEmitterP17GENPAR_ConeVolumei(self, D_L17_001FAA6C.id, &emitter, &volume, count);
    state->mistCount -= count;
}

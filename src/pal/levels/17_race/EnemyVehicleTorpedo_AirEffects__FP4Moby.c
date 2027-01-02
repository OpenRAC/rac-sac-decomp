/* EnemyVehicleTorpedo_AirEffects__FP4Moby -- 440 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Leaves a trail of air bubbles in a narrow cone behind the torpedo.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

typedef struct GENPAR_ConeVolume {
    VEC3 axisX;                             /* 0x00 */
    VEC3 axisY;                             /* 0x0C */
    VEC3 axisZ;                             /* 0x18 */
    VEC3 center;                            /* 0x24 */
    float opening;                          /* 0x30 */
    float minDistance;                      /* 0x34 */
    float maxDistance;                      /* 0x38 */
    float minTurn;                          /* 0x3C */
    float maxTurn;                          /* 0x40 */
    float distanceStep;                     /* 0x44 */
    float openingStep;                      /* 0x48 */
    float turnStep;                         /* 0x4C */
} GENPAR_ConeVolume;

typedef struct GENPAR_TorpedoAirConfig GENPAR_TorpedoAirConfig;

/* What every batch of bubbles of one emitter has in common. */
typedef struct TorpedoAirSource {
    const GENPAR_TorpedoAirConfig *config;  /* 0x00 */
    const GENPAR_ConeVolume *cone;          /* 0x04 */
    const VEC3 *velocity;                   /* 0x08 */
    const MATRIX4 *matrix;                  /* 0x0C */
} TorpedoAirSource;

typedef struct EnemyVehicleTorpedoContent {
    char pad_00[0x48];
    float airTime;                          /* 0x48 */
} EnemyVehicleTorpedoContent;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x18];
    EnemyVehicleTorpedoContent *state;      /* 0x58 */
} Moby;

extern const MATRIX4 g_identityMatrix;
extern const VEC3 G_ZeroVector;
extern const VEC3 D_L17_0022F858;
extern const char D_L17_001FA488[];
extern int D_L17_001FA418;
extern float floorf(float x);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(void *dst, const void *src);
extern void GENPAR_TorpedoAirEmit__FiPC23GENPAR_TorpedoAirConfigPC17GENPAR_ConeVolumePC4VEC3PC7MATRIX4iff(
    int system, const GENPAR_TorpedoAirConfig *config, const GENPAR_ConeVolume *cone,
    const VEC3 *velocity, const MATRIX4 *matrix, int count, float start, float step);

#define PI 3.14159265f
#define RAND_SCALE (1.0f / 2147483648.0f)

static __inline__ void Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void SetCone(GENPAR_ConeVolume *cone, const VEC3 *center, float opening,
    float minDistance, float maxDistance, float minTurn, float maxTurn)
{
    cone->center.x = center->x;
    cone->center.y = center->y;
    cone->center.z = center->z;
    cone->opening = opening;
    cone->minDistance = minDistance;
    cone->maxDistance = maxDistance;
    cone->minTurn = minTurn;
    cone->maxTurn = maxTurn;
    cone->distanceStep = (maxDistance - minDistance) * RAND_SCALE;
    cone->openingStep = opening * RAND_SCALE;
    cone->turnStep = (maxTurn - minTurn) * RAND_SCALE;
}

/* Emits the bubbles due this frame and keeps the part of one left over. */
static __inline__ void EmitAir(int system, const TorpedoAirSource *source, float *time, float rate)
{
    float start = *time;
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float total = start + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        GENPAR_TorpedoAirEmit__FiPC23GENPAR_TorpedoAirConfigPC17GENPAR_ConeVolumePC4VEC3PC7MATRIX4iff(
            system, source->config, source->cone, source->velocity, source->matrix, (int)count,
            (1.0f - start) * step, step);
        *time = total - count;
    } else {
        *time = total;
    }
}

void EnemyVehicleTorpedo_AirEffects__FP4Moby(Moby *self)
{
    EnemyVehicleTorpedoContent *state = self->state;
    GENPAR_ConeVolume cone;
    TorpedoAirSource source;

    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&cone, &g_identityMatrix);
    Negate(&cone.axisZ);
    SetCone(&cone, &D_L17_0022F858, PI / 12.0f, 0.0f, 0.25f, -PI, PI);
    source.config = (const GENPAR_TorpedoAirConfig *)D_L17_001FA488;
    source.cone = &cone;
    source.velocity = &G_ZeroVector;
    source.matrix = &self->matrix;
    EmitAir(D_L17_001FA418, &source, &state->airTime, 600.0f * (1.0f / 50.0f));
}

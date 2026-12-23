/* VehicleObstacleWhirlpool_Emit__FP4MobyiP33GENPAR_WhirlpoolSplashConeEmitterP17GENPAR_ConeVolumei -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits splashes around the whirlpool: each one leaves from a random spot of
 * the funnel, in a cone turned to face outwards.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GENPAR_WhirlpoolSplashConfig GENPAR_WhirlpoolSplashConfig;

typedef struct GENPAR_ConeVolume {
    VEC3 axisX;  /* 0x00 */
    VEC3 axisY;  /* 0x0C */
    VEC3 axisZ;  /* 0x18 */
    VEC3 center; /* 0x24 */
} GENPAR_ConeVolume;

typedef struct GENPAR_WhirlpoolSplashConeEmitter {
    const GENPAR_WhirlpoolSplashConfig *config; /* 0x00 */
    const GENPAR_ConeVolume *cone;              /* 0x04 */
    const VEC3 *velocity;                       /* 0x08 */
} GENPAR_WhirlpoolSplashConeEmitter;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} Moby;

extern const VEC3 G_UpVector;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void GENPAR_WhirlpoolSplashEmit__FiPC28GENPAR_WhirlpoolSplashConfigPC17GENPAR_ConeVolumePC4VEC3iff(
    int group, const GENPAR_WhirlpoolSplashConfig *config, const GENPAR_ConeVolume *cone,
    const VEC3 *velocity, int count, float a, float b);

#define PI 3.14159274f

static __inline__ float RandomUnit(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float Lerp(const float *from, const float *to, float t)
{
    return (*to - *from) * t + *from;
}

static __inline__ void CosSin(VEC2 *dir, float angle)
{
    dir->x = cosf(angle);
    dir->y = sinf(angle);
}

static __inline__ void AddScaledXZ(VEC3 *out, const VEC3 *base, const VEC2 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->z = base->z + dir->y * scale;
}

static __inline__ void Copy(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Puts the centre of the cone at a random spot of the funnel wall. */
static __inline__ void PlaceCone(GENPAR_ConeVolume *cone, const Moby *whirlpool, const VEC2 *dir)
{
    float minRadius = 0.0f;
    float maxRadius = 6.0f;
    float minHeight = -1.2f;
    float maxHeight = 0.0f;
    float t = RandomUnit();
    float radius = Lerp(&minRadius, &maxRadius, t);
    float height = Lerp(&minHeight, &maxHeight, t);

    AddScaledXZ(&cone->center, &whirlpool->pos, dir, radius);
    cone->center.y = whirlpool->pos.y + height;
}

static __inline__ void EmitSplash(int group, const GENPAR_WhirlpoolSplashConeEmitter *emitter)
{
    GENPAR_WhirlpoolSplashEmit__FiPC28GENPAR_WhirlpoolSplashConfigPC17GENPAR_ConeVolumePC4VEC3iff(
        group, emitter->config, emitter->cone, emitter->velocity, 1, 0.0f, 0.0f);
}

void VehicleObstacleWhirlpool_Emit__FP4MobyiP33GENPAR_WhirlpoolSplashConeEmitterP17GENPAR_ConeVolumei(
    Moby *self, int group, GENPAR_WhirlpoolSplashConeEmitter *emitter, GENPAR_ConeVolume *cone, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        VEC2 dir;

        CosSin(&dir, RandomUnit() * 2.0f * PI);
        cone->axisZ.x = -dir.y;
        cone->axisZ.y = 0.0f;
        cone->axisZ.z = dir.x;
        cone->axisX.x = dir.x;
        cone->axisX.y = 0.0f;
        cone->axisX.z = dir.y;
        Copy(&cone->axisY, &G_UpVector);

        PlaceCone(cone, self, &dir);

        EmitSplash(group, emitter);
    }
}

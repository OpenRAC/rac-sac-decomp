/* NightWatchmanShared_Search__FP4MobyPC15SpotlightParamsPC25NightWatchmanSearchParams -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sweeps the spotlight between two angles and tells whether it finds the player.
 * The direction is stored after its forward part and again after its upward part.
 * The search phase is stored after the step and again after it is wrapped.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00 */
} MATRIX4;

typedef struct WatchmanVars {
    char pad_00[0x08];
    VEC3 spotPos;                           /* 0x08 */
    VEC3 spotDir;                           /* 0x14 */
    VEC3 lampPos;                           /* 0x20 */
    char pad_2C[4];
    float searchPhase;                      /* 0x30 */
} WatchmanVars;

typedef struct NightWatchmanSearchParams {
    float maxAngle;                         /* 0x00 */
    float minAngle;                         /* 0x04 */
    float phaseStep;                        /* 0x08 */
} NightWatchmanSearchParams;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x18];
    WatchmanVars *vars;                     /* 0x58 */
} Moby;

struct SpotlightParams;

extern float cosf(float x);
extern float sqrtf(float x);
extern void NightWatchmanShared_UpdateSpotlightTarget__FP4MobyPC4VEC3(Moby *moby, const VEC3 *dir);
extern void NightWatchmanShared_UpdateSpotlightEffect__FP4MobyPC15SpotlightParams(Moby *moby, const struct SpotlightParams *params);
extern int NightWatchmanShared_CanSeePlayer__FP4MobyPC15SpotlightParams(Moby *moby, const struct SpotlightParams *params);

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.14159274f)
        angle -= 6.28318548f;
    else if (angle < -3.14159274f)
        angle += 6.28318548f;
    return angle;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void Scale(VEC3 *out, float s, const VEC4 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}

int NightWatchmanShared_Search__FP4MobyPC15SpotlightParamsPC25NightWatchmanSearchParams(Moby *moby, const struct SpotlightParams *params, const NightWatchmanSearchParams *search)
{
    VEC3 dir;
    WatchmanVars *vars = moby->vars;
    float angle;
    float c;
    float s;

    vars->searchPhase += search->phaseStep;
    vars->searchPhase = WrapAngle(vars->searchPhase);
    angle = Lerp(search->minAngle, search->maxAngle, (cosf(vars->searchPhase) + 1.0f) * 0.5f);
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    Scale(&dir, c, &moby->matrix.row[2]);
    AddScaled(&dir, &moby->matrix.row[1], s);
    NightWatchmanShared_UpdateSpotlightTarget__FP4MobyPC4VEC3(moby, &dir);
    NightWatchmanShared_UpdateSpotlightEffect__FP4MobyPC15SpotlightParams(moby, params);
    return NightWatchmanShared_CanSeePlayer__FP4MobyPC15SpotlightParams(moby, params);
}
